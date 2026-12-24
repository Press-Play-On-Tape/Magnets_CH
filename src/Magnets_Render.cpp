#include "Magnets.h"

#include "images/Images.h"
#include "utils/Utils.h"


// A number round the board: grey until the player's count matches it.

void Magnets::renderNumber(uint8_t row, uint8_t col, const uint8_t * const *right, int16_t x, int16_t y) {

    const uint8_t number = this->game.solution[row][col];

    if (number == Constants::NoNumber) return;

    Utils::sprite((this->game.puzzle[row][col] == number ? right : Images::Numbers_Wait)[number], x, y);

}

void Magnets::renderGrid(bool renderGuides) {

    const uint8_t size = static_cast<uint8_t>(this->game.getGameSize());
    const uint8_t w = this->game.getWidth();
    const uint8_t h = this->game.getHeight();
    const int16_t cell = Layout::CellSize[size];

    // The corner of the numbers, of the cells, and the cells' far edges.

    const int16_t left = (Layout::Screen - (w * cell) - (Layout::Margin * 2)) / 2;
    const int16_t top = (Layout::PanelY - (h * cell) - (Layout::Margin * 2)) / 2;
    const int16_t cellsX = left + Layout::Margin;
    const int16_t cellsY = top + Layout::Margin;
    const int16_t farX = cellsX + (w * cell);
    const int16_t farY = cellsY + (h * cell);

    // The numbers, in the middle of their cells (which are 1 smaller, for the gap).

    const int16_t numberX = cellsX + (cell - 1 - Images::Numbers_Wait_Width) / 2;
    const int16_t numberY = cellsY + (cell - 1 - Images::Numbers_Wait_Height) / 2;

    for (uint8_t i = 1; i <= w; i++) {

        const int16_t x = numberX + (i - 1) * cell;

        this->renderNumber(0, i, Images::Numbers_Plus, x, top + Layout::NumberTop);
        this->renderNumber(h + 1, i, Images::Numbers_Minus, x, farY + Layout::NumberFar);

    }

    for (uint8_t i = 1; i <= h; i++) {

        const int16_t y = numberY + (i - 1) * cell;

        this->renderNumber(i, 0, Images::Numbers_Plus, left + Layout::NumberLeft, y);
        this->renderNumber(i, w + 1, Images::Numbers_Minus, farX + Layout::NumberFar, y);

    }

    Utils::sprite(Images::Game_Plus, left, top);
    Utils::sprite(Images::Game_Minus, farX + Layout::CornerFar, farY + Layout::CornerFar);


    // The tiles. The one under the cursor flashes.

    uint8_t cursorX = this->game.getX();
    uint8_t cursorY = this->game.getY();
    const bool flash = renderGuides && (this->frameCount % 64) < 32;

    if (!Game::isStart(this->game.puzzle[cursorY][cursorX])) {
        if (Game::isAcross(this->game.puzzle[cursorY][cursorX])) cursorX--; else cursorY--;
    }

    for (uint8_t y = 1; y <= h; y++) {

        for (uint8_t x = 1; x <= w; x++) {

            const uint8_t tile = this->game.puzzle[y][x];

            if (!Game::isStart(tile)) continue;

            const uint8_t * const *frames = Images::Tiles[size][Game::isAcross(tile) ? 0 : 1][static_cast<uint8_t>(Game::kindOf(tile))];
            const bool lit = flash && x == cursorX && y == cursorY;

            Utils::sprite(frames[lit], cellsX + (x - 1) * cell, cellsY + (y - 1) * cell);

        }

    }


    // Bars at the ends of the cursor's row and column.

    if (renderGuides) {

        const int16_t x = cellsX + (this->game.getX() - 1) * cell;
        const int16_t y = cellsY + (this->game.getY() - 1) * cell;

        Utils::sprite(Images::Cursor_X[size], x, top + Layout::CursorNear);
        Utils::sprite(Images::Cursor_X[size], x, farY + Layout::CursorFar);
        Utils::sprite(Images::Cursor_Y[size], left + Layout::CursorNear, y);
        Utils::sprite(Images::Cursor_Y[size], farX + Layout::CursorFar, y);

    }

}

void Magnets::renderMenu() {

    Utils::sprite(Images::Game_Panel, 0, Layout::PanelY);

    if (this->gameState == GameState::Play_Hint) {
        Utils::spriteCentred(Images::Hints[static_cast<uint8_t>(this->hint.hintType)], Layout::WordsY);
        return;
    }

    for (uint8_t i = 0; i < 4; i++) {

        const bool chosen = static_cast<uint8_t>(this->gameState) == static_cast<uint8_t>(GameState::Play_Menu_Clear) + i;

        if (chosen) Utils::sprite(Images::Menu_Arrow, Layout::WordX[i] + Layout::WordArrow, Layout::WordsY);
        Utils::sprite(Images::Menu[i][chosen], Layout::WordX[i], Layout::WordsY);

    }

}
