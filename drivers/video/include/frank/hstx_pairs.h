/* MURR (pico-hatari): is this HSTX pair table one the hardware can carry? Four GPIO pairs (GPIO 12-19), each a
 * TMDS lane 0..2 or the clock (3), every one used once, and P on the first pin (1) or the second (0). A table
 * that fails this would route HSTX bits to the wrong pins, so frank_video_set_hstx_pairs() refuses it. */
#pragma once
#include <stdbool.h>
#include <stdint.h>

static inline bool frank_hstx_pairs_valid(const uint8_t *lane, const uint8_t *pfirst) {
    if (!lane || !pfirst) return false;
    unsigned seen = 0;
    for (int i = 0; i < 4; i++) {
        if (lane[i] > 3 || pfirst[i] > 1) return false;
        seen |= 1u << lane[i];
    }
    return seen == 0xF;
}
