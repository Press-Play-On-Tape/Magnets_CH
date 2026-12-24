#pragma once

#include <stdint.h>

enum class GameState : uint8_t {

    SplashScreen,

    Title_Init,
    Title_Play,
    Title_Options,
    Title_Sound_On,
    Title_Sound_Off,
    Title_SelectSize,
    Title_SelectHardness,

    Play_Init,
    Play,
    Play_Hooray,
    Play_Menu_Clear,                    // the menu's words, left to right
    Play_Menu_Hint,
    Play_Menu_Solve,
    Play_Menu_Exit,
    Play_Hint,

};

inline GameState &operator++(GameState &c) {
    c = static_cast<GameState>(static_cast<uint8_t>(c) + 1);
    return c;
}

inline GameState operator++(GameState &c, int) {
    GameState result = c;
    ++c;
    return result;
}

inline GameState &operator--(GameState &c) {
    c = static_cast<GameState>(static_cast<uint8_t>(c) - 1);
    return c;
}

inline GameState operator--(GameState &c, int) {
    GameState result = c;
    --c;
    return result;
}

enum class GameSize : uint8_t {
    Small,
    Medium,
    Large,
};

enum class GameLevel : uint8_t {
    Easy,
    Hard,
};

// What is in a cell: half of a tile. Start is the left or the top half.
enum Tiles : uint8_t {

    Horizontal_Blank_Start = 51,
    Horizontal_Blank_End = 52,
    Horizontal_MinusPlus_Start = 1,
    Horizontal_MinusPlus_End = 2,
    Horizontal_PlusMinus_Start = 4,
    Horizontal_PlusMinus_End = 3,
    Horizontal_Neutral_Start = 31,
    Horizontal_Neutral_End = 32,

    Vertical_Blank_Start = 61,
    Vertical_Blank_End = 62,
    Vertical_MinusPlus_Start = 11,
    Vertical_MinusPlus_End = 12,
    Vertical_PlusMinus_Start = 22,
    Vertical_PlusMinus_End = 21,
    Vertical_Neutral_Start = 41,
    Vertical_Neutral_End = 42,

};

// A whole tile, whichever way it lies. The order of Images::Tiles.
enum class TileKind : uint8_t {
    MinusPlus,
    PlusMinus,
    Neutral,
    Blank,
};

enum class ValidMove : uint8_t {
    Valid,
    NotValid,
    Neutral,
};

enum class HintType : uint8_t {
    InvalidTile,
    TileAdded,
    None,
};

struct Hint {

    uint8_t x = 1;
    uint8_t y = 1;
    HintType hintType = HintType::None;

};
