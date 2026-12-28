/*
 * MONGO-42 middle block: switches its power on when it is snapped to this half,
 * and keeps the SH1106 screen in it up to date. The touchpad looks after itself.
 */
#include <string.h>

#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/init.h>
#include <zephyr/kernel.h>

#include <zmk/activity.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/workqueue.h>

#include "block.h"

#define NODE DT_NODELABEL(block)
#define SETTLE K_MSEC(100)     /* contacts bouncing, and the old charge draining */
#define WARM_UP K_MSEC(150)    /* from power to a screen that listens */
#define TRY_AGAIN K_SECONDS(5) /* no screen answered */

static const struct i2c_dt_spec oled = I2C_DT_SPEC_GET(NODE);
static const struct gpio_dt_spec power = GPIO_DT_SPEC_GET(NODE, power_gpios);
static const struct gpio_dt_spec detect = GPIO_DT_SPEC_GET(NODE, detect_gpios);

/* Only the low priority queue touches these. */
static bool powered, ready;
static uint8_t frame[8][128], shown[8][128];

static atomic_t moved; /* the block came or went since we last looked */

static void attach_cb(struct k_work *work);
static void draw_cb(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(attach_work, attach_cb);
static K_WORK_DEFINE(draw_work, draw_cb);

static void attach_in(k_timeout_t delay) {
    k_work_reschedule_for_queue(zmk_workqueue_lowprio_work_q(), &attach_work, delay);
}

/* Does not push back a look that is already due. */
static void retry(void) {
    ready = false;
    k_work_schedule_for_queue(zmk_workqueue_lowprio_work_q(), &attach_work, TRY_AGAIN);
}

void block_refresh(void) { k_work_submit_to_queue(zmk_workqueue_lowprio_work_q(), &draw_work); }

/* The first byte says what follows: 0x00 commands, 0x40 pixels. */
static int oled_on(bool on) {
    uint8_t cmd[] = {0x00, on ? 0xaf : 0xae};
    return i2c_write_dt(&oled, cmd, sizeof(cmd));
}

static int oled_page(int page) {
    uint8_t at[] = {0x00, 0xb0 | page, 0x02, 0x10}; /* 128 pixels in the middle of 132 */
    static uint8_t row[129] = {0x40};

    memcpy(row + 1, frame[page], 128);
    int err = i2c_write_dt(&oled, at, sizeof(at));
    return err ? err : i2c_write_dt(&oled, row, sizeof(row));
}

static int oled_start(void) {
    static uint8_t setup[] = {
        0x00, 0xae,       /* off */
        0xd5, 0x80,       /* clock */
        0xa8, 0x3f,       /* 64 rows */
        0xd3, 0x00, 0x40, /* no offset */
        0xad, 0x8b, 0x32, /* its own 8 V supply */
        0xa1, 0xc8,       /* pins at the top */
        0xda, 0x12, 0xd9, 0x22, 0xdb, 0x35, 0x81, 0x80, 0xa4, 0xa6,
    };
    int err = i2c_write_dt(&oled, setup, sizeof(setup));

    memset(frame, 0, sizeof(frame));
    screen_draw(frame);
    for (int page = 0; !err && page < 8; page++) {
        err = oled_page(page);
    }
    memcpy(shown, frame, sizeof(shown));
    return err ? err : oled_on(zmk_activity_get_state() == ZMK_ACTIVITY_ACTIVE);
}

static void draw_cb(struct k_work *work) {
    if (!ready || atomic_get(&moved) || zmk_activity_get_state() != ZMK_ACTIVITY_ACTIVE) {
        return;
    }
    memset(frame, 0, sizeof(frame));
    screen_draw(frame);
    for (int page = 0; page < 8; page++) {
        if (memcmp(frame[page], shown[page], 128) == 0) {
            continue;
        }
        if (oled_page(page)) {
            retry();
            return;
        }
        memcpy(shown[page], frame[page], 128);
    }
}

static void attach_cb(struct k_work *work) {
    if (atomic_clear(&moved)) {
        gpio_pin_set_dt(&power, 0);
        powered = ready = false;
        attach_in(SETTLE);
    } else if (gpio_pin_get_dt(&detect) <= 0 || zmk_activity_get_state() == ZMK_ACTIVITY_SLEEP) {
        return;
    } else if (!powered) {
        gpio_pin_set_dt(&power, 1);
        powered = true;
        attach_in(WARM_UP);
    } else if (!ready) {
        ready = oled_start() == 0;
        if (!ready) {
            retry();
        }
    }
}

static void detect_isr(const struct device *port, struct gpio_callback *cb, gpio_port_pins_t pins) {
    atomic_set(&moved, 1);
    attach_in(K_NO_WAIT);
}

static void awake_cb(struct k_work *work) {
    bool awake = zmk_activity_get_state() == ZMK_ACTIVITY_ACTIVE;

    if (ready && !atomic_get(&moved) && oled_on(awake)) {
        retry();
    }
    if (awake) {
        draw_cb(NULL);
    }
}
static K_WORK_DEFINE(awake_work, awake_cb);

static int activity_listener(const zmk_event_t *eh) {
    if (zmk_activity_get_state() == ZMK_ACTIVITY_SLEEP) {
        /* The chip stops right after this, so do not leave it to the queue. */
        gpio_pin_set_dt(&power, 0);
        atomic_set(&moved, 1);
        return ZMK_EV_EVENT_BUBBLE;
    }
    if (atomic_get(&moved)) {
        attach_in(K_NO_WAIT);
    }
    k_work_submit_to_queue(zmk_workqueue_lowprio_work_q(), &awake_work);
    return ZMK_EV_EVENT_BUBBLE;
}
ZMK_LISTENER(block, activity_listener);
ZMK_SUBSCRIPTION(block, zmk_activity_state_changed);

static int block_init(void) {
    static struct gpio_callback cb;

    if (!gpio_is_ready_dt(&power) || !gpio_is_ready_dt(&detect) || !i2c_is_ready_dt(&oled)) {
        return -ENODEV;
    }
    gpio_pin_configure_dt(&power, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&detect, GPIO_INPUT);
    gpio_init_callback(&cb, detect_isr, BIT(detect.pin));
    gpio_add_callback(detect.port, &cb);
    gpio_pin_interrupt_configure_dt(&detect, GPIO_INT_EDGE_BOTH);
    attach_in(SETTLE);
    return 0;
}
SYS_INIT(block_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
