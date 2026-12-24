#pragma once

#include <stdint.h>
#include "../images/Sprites.h"

namespace Constants {

    constexpr uint8_t FrameRate = 52;               // the original's: the game counts frames

    constexpr uint8_t NoNumber = 255;               // a number not shown (hard)

    // Making a puzzle: how many tiles in 100 are left neutral by chance alone,
    // by GameSize (others are because no magnet would fit). These give the
    // original's mix: 22, 20 and 32 cells in 100 neutral.
    constexpr uint8_t Fill_Neutral[] = { 16, 14, 28, };

    constexpr uint16_t Title_Start_Action = 40;     // the title waits, then rises with the menu
    constexpr uint16_t Title_Action_Length = 150;
    constexpr uint16_t Title_Done = 300;

    constexpr uint8_t Hint_Frames = 85;

    // HOORAY!'s letters: the height of each, as it falls and bounces.
    constexpr int8_t Bounce[] = {
        -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
        -50, -43, -36, -30, -24, -16, -12, -6, 0, 4, 8, 12, 16, 20, 24, 28, 32, 28, 25, 22, 21, 21,
        22, 25, 28, 32, 29, 27, 26, 26, 27, 28, 32, 30, 29, 30, 32, 31, 32,
    };
    constexpr uint8_t Bounce_Last = sizeof(Bounce) - 1;
    constexpr uint8_t Hooray_Letters = 7;

}

// Where things go on the 128 x 128 screen. The pictures' sizes are in
// src/images/Sprites.h (Images::Name_Width, Name_Height), from art/.
namespace Layout {

    constexpr int16_t Screen = 128;

    // --- the title

    constexpr int16_t WaveTopY = -3;
    constexpr int16_t WaveBotY = 107;
    constexpr int16_t WaveWidth = Images::Wave_Top_Width;       // they go round
    constexpr int16_t TitleX = (Screen - Images::Title_Magnets_Width) / 2;
    constexpr int16_t TitleStartY = 48;
    constexpr int16_t TitleY = 22;

    constexpr int16_t MenuX = 47;                   // the words
    constexpr int16_t MenuArrowX = MenuX - 7;
    constexpr int16_t MenuSpacing = 11;
    constexpr int16_t MenuTitleY = 73;              // NEW GAME, OPTIONS
    constexpr int16_t MenuHeadingY = 61;            // SIZE, MODE, SOUND ..
    constexpr int16_t MenuListY = 73;               // .. and the words under them
    constexpr int16_t RadioWordX = MenuX + 11;

    // --- the puzzle: the board and the numbers round it, above the menu

    constexpr int16_t PanelY = Screen - Images::Game_Panel_Height;
    constexpr int16_t Margin = 10;                  // round the board, for the numbers
    constexpr uint8_t CellSize[] = { 18, 13, 10, }; // by GameSize: from one cell to the next

    // From the board's corner (its numbers' margin included).
    constexpr int16_t NumberTop = 0;
    constexpr int16_t NumberLeft = 1;
    constexpr int16_t CursorNear = 8;               // the bar between the numbers and the board
    // From the far edge of the cells.
    constexpr int16_t CursorFar = 0;
    constexpr int16_t NumberFar = 2;
    constexpr int16_t CornerFar = 1;

    constexpr int16_t WordsY = PanelY + 4;
    constexpr uint8_t WordX[] = { 7, 41, 67, 102, };            // CLEAR HINT SOLVE EXIT
    constexpr int16_t WordArrow = -6;                           // the arrow, from its word

    constexpr uint8_t HoorayX[Constants::Hooray_Letters] = { 3, 21, 44, 68, 84, 101, 118, };
    constexpr int16_t HoorayY = 16;                             // added to Bounce

}
