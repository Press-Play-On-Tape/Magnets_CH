#pragma once

#include <stdint.h>
#include "../utils/Constants.h"
#include "../utils/Enums.h"

// The puzzle. The cells are [1 .. height][1 .. width]; round them, in row and
// column 0 the numbers of +, and in the last row and column the numbers of -.

struct Game {

    public:

        static constexpr uint8_t Rows = 11;
        static constexpr uint8_t Cols = 12;
        typedef uint8_t Grid[Rows][Cols];

        Grid puzzle;                    // the player's
        Grid solution;
        Grid reset;                     // all blank, to start again

    private:

        uint8_t x = 1;
        uint8_t y = 1;

        GameSize gameSize = GameSize::Small;
        GameLevel gameLevel = GameLevel::Easy;

    public:

        uint8_t getWidth() const                        { return 6 + (static_cast<uint8_t>(this->gameSize) * 2); }
        uint8_t getHeight() const                       { return 5 + (static_cast<uint8_t>(this->gameSize) * 2); }
        uint8_t getX() const                            { return this->x; }
        uint8_t getY() const                            { return this->y; }
        GameSize getGameSize() const                    { return this->gameSize; }
        GameLevel getGameLevel() const                  { return this->gameLevel; }

        void setX(uint8_t val)                          { this->x = val; }
        void setY(uint8_t val)                          { this->y = val; }
        void setGameSize(GameSize val)                  { this->gameSize = val; }
        void setGameLevel(GameLevel val)                { this->gameLevel = val; }

        void setup();
        void loadPuzzle();
        void clearPuzzle();
        void copy_SolutionToPuzzle();
        void updateNumbers_Puzzle()                     { this->updateNumbers(this->puzzle); }

        bool isGameComplete() const;
        Hint getHint();

        // The tile under the cursor: what it is, and changing it.
        TileKind getTile() const;
        ValidMove setTile(TileKind kind);

        static bool isPlus(uint8_t tile);
        static bool isMinus(uint8_t tile);
        static bool isStart(uint8_t tile);              // the left or top half of a tile
        static bool isAcross(uint8_t tile);             // lying across, not standing up
        static TileKind kindOf(uint8_t tile);

    private:

        void flipHorizontal();
        void flipVertical();
        void fillPuzzle();
        void updateNumbers(Grid &grid);
        void hideNumbers();

        void startOf(uint8_t &x, uint8_t &y) const;     // from either half of a tile to its start
        static void place(Grid &grid, uint8_t x, uint8_t y, TileKind kind);
        bool touches(const Grid &grid, uint8_t x, uint8_t y, bool plus) const;
        bool isValidTile(const Grid &grid, uint8_t x, uint8_t y) const;

};
