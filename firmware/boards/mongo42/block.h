#pragma once

#include <stdint.h>

/* block.c: ask for the picture to be drawn again. Any thread. */
void block_refresh(void);

/* screen.c: draw 128 x 64 pixels, eight rows to a byte, lowest bit on top. */
void screen_draw(uint8_t frame[8][128]);
