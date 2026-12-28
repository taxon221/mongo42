/*
 * What the MONGO-42 screen shows, 128 x 64.
 * Typing: speed, the last few seconds of it, and a key count.
 * Stopping: a quiet landscape until the screen turns off.
 */
#include <stdio.h>
#include <string.h>

#include <zephyr/init.h>
#include <zephyr/kernel.h>

#include <zmk/activity.h>
#include <zmk/battery.h>
#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/keymap.h>
#include <zmk/workqueue.h>
#include <zmk/wpm.h>

#include "block.h"
#include "pix.h"

#define W 128
#define H 64
#define REST_AFTER_S 6 /* the screen turns off at 30 s */
#define FULL_WPM 120   /* the speed that fills a bar */
#define BARS 15
#define BAR_H 28

static atomic_t keys; /* pressed since power-on, both halves */

/* Only the low priority queue touches these. */
static uint8_t speed, history[BARS], quiet_s = REST_AFTER_S;
static uint8_t (*page)[W];

static void dot(int x, int y) {
    if (x >= 0 && x < W && y >= 0 && y < H) {
        page[y / 8][x] |= 1 << (y % 8);
    }
}

static void fill(int x, int y, int w, int h) {
    for (int j = y; j < y + h; j++) {
        for (int i = x; i < x + w; i++) {
            dot(i, j);
        }
    }
}

static void bits(int x, int y, const uint8_t *from, int w, int h) {
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            if (from[j * (w / 8) + i / 8] & (0x80 >> (i % 8))) {
                dot(x + i, y + j);
            }
        }
    }
}

static void text(int x, int y, const char *s) {
    for (; *s; s++, x += 8) {
        if (*s >= ' ' && *s <= '~') {
            bits(x, y, pix_font[*s - ' '], 8, 8);
        }
    }
}

static void digit(int x, int y, int n) {
    for (int j = 0; j < 7; j++) {
        for (int i = 0; i < 5; i++) {
            if (pix_digit[n][j] & (0x10 >> i)) {
                fill(x + i * 4, y + j * 4, 4, 4);
            }
        }
    }
}

static void draw_battery(void) {
    fill(0, 0, 18, 1);
    fill(0, 7, 18, 1);
    fill(0, 0, 1, 8);
    fill(17, 0, 1, 8);
    fill(18, 2, 1, 4);
    fill(2, 2, MAX(1, MIN(zmk_battery_state_of_charge(), 100) * 14 / 100), 4);
}

/* USB, or the Bluetooth profile: BT1 connected, BT? free to pair, BT- not in range. */
static void draw_link(void) {
    char s[] = "USB";

    if (zmk_endpoint_get_selected().transport == ZMK_TRANSPORT_BLE) {
        s[0] = 'B';
        s[1] = 'T';
        s[2] = zmk_ble_active_profile_is_open()        ? '?'
               : zmk_ble_active_profile_is_connected() ? '1' + zmk_ble_active_profile_index()
                                                       : '-';
    }
    text(W - 24, 0, s);
}

static void draw_layer(void) {
    zmk_keymap_layer_index_t index = zmk_keymap_highest_layer_active();
    const char *name = zmk_keymap_layer_name(zmk_keymap_layer_index_to_id(index));
    char s[9];

    if (name && *name) {
        snprintf(s, sizeof(s), "%.8s", name);
    } else {
        snprintf(s, sizeof(s), "Layer %u", (unsigned int)index % 100);
    }
    text(W / 2 - 4 * (int)strlen(s), 0, s);
}

static void draw_stats(void) {
    char s[12];
    int n = MIN(speed, 199), places = n > 99 ? 3 : n > 9 ? 2 : 1;

    for (int i = places - 1; i >= 0; i--, n /= 10) {
        digit(i * 22, 18, n % 10);
    }
    text(0, 56, "wpm");
    for (int i = 0; i < BARS; i++) {
        int h = MAX(1, MIN(history[i], FULL_WPM) * BAR_H / FULL_WPM);
        fill(69 + i * 4, 46 - h, 3, h);
    }
    unsigned int count = atomic_get(&keys);
    if (count < 10000) {
        snprintf(s, sizeof(s), "%u", count);
    } else {
        snprintf(s, sizeof(s), "%uk", MIN(count / 1000, 999));
    }
    text(69, 56, "keys");
    text(W - 8 * (int)strlen(s), 56, s);
}

void screen_draw(uint8_t frame[8][W]) {
    page = frame;
    draw_battery();
    draw_link();
    if (quiet_s >= REST_AFTER_S) {
        bits(0, 8, pix_scene, W, H - 8);
    } else {
        draw_layer();
        draw_stats();
    }
}

/* Once a second while awake. ZMK's own figure jumps about, so this one eases toward it. */
static void second_cb(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(second_work, second_cb);

static void second_cb(struct k_work *work) {
    if (zmk_activity_get_state() != ZMK_ACTIVITY_ACTIVE) {
        return;
    }
    k_work_reschedule_for_queue(zmk_workqueue_lowprio_work_q(), &second_work, K_SECONDS(1));
    if (quiet_s >= REST_AFTER_S) {
        return;
    }
    if (++quiet_s == REST_AFTER_S) {
        speed = 0;
        memset(history, 0, sizeof(history));
    } else {
        speed = (speed + zmk_wpm_get_state() + 1) / 2;
        memmove(history, history + 1, BARS - 1);
        history[BARS - 1] = speed;
    }
    block_refresh();
}

static void key_cb(struct k_work *work) {
    bool resting = quiet_s >= REST_AFTER_S;

    quiet_s = 0;
    if (resting) {
        block_refresh();
    }
}
static K_WORK_DEFINE(key_work, key_cb);

static int screen_listener(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *key = as_zmk_position_state_changed(eh);

    if (!key) {
        if (as_zmk_activity_state_changed(eh)) {
            k_work_schedule_for_queue(zmk_workqueue_lowprio_work_q(), &second_work, K_SECONDS(1));
        }
        block_refresh();
    } else if (key->state) {
        atomic_inc(&keys);
        k_work_submit_to_queue(zmk_workqueue_lowprio_work_q(), &key_work);
    }
    return ZMK_EV_EVENT_BUBBLE;
}
ZMK_LISTENER(screen, screen_listener);
ZMK_SUBSCRIPTION(screen, zmk_position_state_changed);
ZMK_SUBSCRIPTION(screen, zmk_activity_state_changed);
ZMK_SUBSCRIPTION(screen, zmk_battery_state_changed);
ZMK_SUBSCRIPTION(screen, zmk_ble_active_profile_changed);
ZMK_SUBSCRIPTION(screen, zmk_endpoint_changed);
ZMK_SUBSCRIPTION(screen, zmk_layer_state_changed);

static int screen_init(void) {
    k_work_schedule_for_queue(zmk_workqueue_lowprio_work_q(), &second_work, K_SECONDS(1));
    return 0;
}
SYS_INIT(screen_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
