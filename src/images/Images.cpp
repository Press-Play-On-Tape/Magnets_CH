#include "Images.h"

namespace Images {

    const uint8_t * const * const Tiles[3][2][4] = {
        {
            { Tile_Small_H_MinusPlus, Tile_Small_H_PlusMinus, Tile_Small_H_Neutral, Tile_Small_H_Blank },
            { Tile_Small_V_MinusPlus, Tile_Small_V_PlusMinus, Tile_Small_V_Neutral, Tile_Small_V_Blank },
        },
        {
            { Tile_Medium_H_MinusPlus, Tile_Medium_H_PlusMinus, Tile_Medium_H_Neutral, Tile_Medium_H_Blank },
            { Tile_Medium_V_MinusPlus, Tile_Medium_V_PlusMinus, Tile_Medium_V_Neutral, Tile_Medium_V_Blank },
        },
        {
            { Tile_Large_H_MinusPlus, Tile_Large_H_PlusMinus, Tile_Large_H_Neutral, Tile_Large_H_Blank },
            { Tile_Large_V_MinusPlus, Tile_Large_V_PlusMinus, Tile_Large_V_Neutral, Tile_Large_V_Blank },
        },
    };

    const uint8_t * const Cursor_X[3] = { Cursor_Small_X, Cursor_Medium_X, Cursor_Large_X };
    const uint8_t * const Cursor_Y[3] = { Cursor_Small_Y, Cursor_Medium_Y, Cursor_Large_Y };

    const uint8_t * const * const Menu[4] = { Game_Clear, Game_Hint, Game_Solve, Game_Exit };
    const uint8_t * const Hints[3] = { Hint_Incorrect, Hint_Added, Hint_None };
    const uint8_t * const Hooray[7] = { Hooray_00, Hooray_01, Hooray_02, Hooray_03, Hooray_04, Hooray_05, Hooray_06 };

}
