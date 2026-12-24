#pragma once

#include <CHGame.h>
#include <CHGfx.h>
#include "Constants.h"
#include "Palettes.h"

namespace Utils {

    constexpr uint8_t BUTTON_MENU = START_BUTTON | SELECT_BUTTON;

    static inline bool pressed(uint8_t button) {            // just now
        return chgame.justPressed(button);
    }

    // Pressed, then again every few frames while held.
    static inline bool repeat(uint8_t button) {
        return chgame.repeat(button, 16, 6);
    }


    // --- random numbers (the library's rnd() is for show, from a fixed seed) ------

    extern uint32_t seed;

    static inline void randomSeed(uint32_t value) {
        seed ^= value;
        if (seed == 0) seed = 1;                            // xorshift would stick at 0
    }

    static inline uint8_t random(uint8_t max) {             // 0 ... max - 1
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return (seed >> 8) % max;
    }


    // --- drawing -----------------------------------------------------------------

    static inline void sprite(const uint8_t *image, int16_t x, int16_t y) {
        sprite4(image, x, y);
    }

    static inline void spriteCentred(const uint8_t *image, int16_t y) {
        sprite4(image, (Layout::Screen - image[0]) / 2, y);
    }

}
