#pragma once

#include <stdint.h>

namespace Palettes {

    // The game's colours, RGB444 (0xRGB). The Arduboy original had four
    // greys: these are new. The same colours as GAME in scripts/palette.py
    // (and art/palette/Magnets.clr): change both together.
    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0x113,      //  1 night: the background
        0x225,      //  2 navy
        0x446,      //  3 slate
        0x88A,      //  4 steel
        0xBBC,      //  5 silver
        0xFFF,      //  6 white
        0x811,      //  7 dark red
        0xE23,      //  8 red
        0xF88,      //  9 pink
        0x028,      // 10 dark blue
        0x16D,      // 11 blue
        0x7CF,      // 12 sky
        0xFD3,      // 13 yellow
        0xF82,      // 14 orange
        0xF0F,      // 15 clear: never drawn
    };

    // The splash screen's own colours (Press Play On Tape's splash, as
    // Regicide has it), loaded while it shows. SPLASH in scripts/palette.py.
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}

// The game's colours by name (Palettes::Game), for what the code draws itself.
namespace Colour {

    constexpr uint8_t Black = 0;
    constexpr uint8_t Night = 1;

}
