#pragma once

#include "Sprites.h"

namespace Images {

    // The tiles, each its two frames (without the cursor, with it), by board
    // (GameSize), way (across, standing up) and kind (TileKind).
    extern const uint8_t * const * const Tiles[3][2][4];

    extern const uint8_t * const Cursor_X[3];               // by board
    extern const uint8_t * const Cursor_Y[3];

    extern const uint8_t * const * const Menu[4];           // CLEAR HINT SOLVE EXIT
    extern const uint8_t * const Hints[3];                  // by HintType
    extern const uint8_t * const Hooray[7];

}
