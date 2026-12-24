#include "Game.h"

#include <string.h>
#include "../utils/Puzzles.h"
#include "../utils/Utils.h"



// ----------------------------------------------------------------------------
//  What a cell holds ..
//
bool Game::isPlus(uint8_t tile) {

    switch (tile) {

        case Tiles::Horizontal_MinusPlus_End:
        case Tiles::Horizontal_PlusMinus_Start:
        case Tiles::Vertical_MinusPlus_End:
        case Tiles::Vertical_PlusMinus_Start:
            return true;

        default:
            return false;

    }

}

bool Game::isMinus(uint8_t tile) {

    switch (tile) {

        case Tiles::Horizontal_MinusPlus_Start:
        case Tiles::Horizontal_PlusMinus_End:
        case Tiles::Vertical_MinusPlus_Start:
        case Tiles::Vertical_PlusMinus_End:
            return true;

        default:
            return false;

    }

}

bool Game::isStart(uint8_t tile) {

    switch (tile) {

        case Tiles::Horizontal_Blank_Start:
        case Tiles::Horizontal_MinusPlus_Start:
        case Tiles::Horizontal_PlusMinus_Start:
        case Tiles::Horizontal_Neutral_Start:
        case Tiles::Vertical_Blank_Start:
        case Tiles::Vertical_MinusPlus_Start:
        case Tiles::Vertical_PlusMinus_Start:
        case Tiles::Vertical_Neutral_Start:
            return true;

        default:
            return false;

    }

}

bool Game::isAcross(uint8_t tile) {

    return tile < 10 || tile / 10 == 3 || tile / 10 == 5;

}

TileKind Game::kindOf(uint8_t tile) {

    switch (tile) {

        case Tiles::Horizontal_MinusPlus_Start:
        case Tiles::Horizontal_MinusPlus_End:
        case Tiles::Vertical_MinusPlus_Start:
        case Tiles::Vertical_MinusPlus_End:
            return TileKind::MinusPlus;

        case Tiles::Horizontal_PlusMinus_Start:
        case Tiles::Horizontal_PlusMinus_End:
        case Tiles::Vertical_PlusMinus_Start:
        case Tiles::Vertical_PlusMinus_End:
            return TileKind::PlusMinus;

        case Tiles::Horizontal_Neutral_Start:
        case Tiles::Horizontal_Neutral_End:
        case Tiles::Vertical_Neutral_Start:
        case Tiles::Vertical_Neutral_End:
            return TileKind::Neutral;

        default:
            return TileKind::Blank;

    }

}

void Game::startOf(uint8_t &x, uint8_t &y) const {

    const uint8_t tile = this->puzzle[y][x];

    if (isStart(tile)) return;
    if (isAcross(tile)) x--; else y--;

}

// Changes the tile that starts at x, y; it lies as it did.

void Game::place(Grid &grid, uint8_t x, uint8_t y, TileKind kind) {

    static const uint8_t halves[2][4][2] = {
        {
            { Tiles::Horizontal_MinusPlus_Start, Tiles::Horizontal_MinusPlus_End },
            { Tiles::Horizontal_PlusMinus_Start, Tiles::Horizontal_PlusMinus_End },
            { Tiles::Horizontal_Neutral_Start, Tiles::Horizontal_Neutral_End },
            { Tiles::Horizontal_Blank_Start, Tiles::Horizontal_Blank_End },
        },
        {
            { Tiles::Vertical_MinusPlus_Start, Tiles::Vertical_MinusPlus_End },
            { Tiles::Vertical_PlusMinus_Start, Tiles::Vertical_PlusMinus_End },
            { Tiles::Vertical_Neutral_Start, Tiles::Vertical_Neutral_End },
            { Tiles::Vertical_Blank_Start, Tiles::Vertical_Blank_End },
        },
    };

    const bool across = isAcross(grid[y][x]);
    const uint8_t *half = halves[across ? 0 : 1][static_cast<uint8_t>(kind)];

    grid[y][x] = half[0];
    grid[across ? y : y + 1][across ? x + 1 : x] = half[1];

}


// ----------------------------------------------------------------------------
//  Like poles ..
//
bool Game::touches(const Grid &grid, uint8_t x, uint8_t y, bool plus) const {

    auto same = [&](uint8_t tile) { return plus ? isPlus(tile) : isMinus(tile); };

    // Not the cells round the edge: those are numbers, not tiles.

    if (x > 1 && same(grid[y][x - 1])) return true;
    if (x < this->getWidth() && same(grid[y][x + 1])) return true;
    if (y > 1 && same(grid[y - 1][x])) return true;
    if (y < this->getHeight() && same(grid[y + 1][x])) return true;

    return false;

}

// Neither half of the tile that starts at x, y touches a like pole.

bool Game::isValidTile(const Grid &grid, uint8_t x, uint8_t y) const {

    const uint8_t start = grid[y][x];

    if (!isPlus(start) && !isMinus(start)) return true;

    const bool across = isAcross(start);
    const bool plus = isPlus(start);

    return !this->touches(grid, x, y, plus) &&
           !this->touches(grid, across ? x + 1 : x, across ? y : y + 1, !plus);

}


// ----------------------------------------------------------------------------
//  Making a puzzle ..
//
void Game::setup() {

    this->x = 1;
    this->y = 1;

    memset(this->puzzle, 0, sizeof(this->puzzle));
    memset(this->solution, 0, sizeof(this->solution));
    memset(this->reset, 0, sizeof(this->reset));

}

void Game::loadPuzzle() {

    const uint8_t level = Utils::random(Puzzles::Count);

    for (uint8_t y = 0; y < this->getHeight(); y++) {

        const uint8_t *row;

        switch (this->gameSize) {
            case GameSize::Small:   row = Puzzles::Small[level][y];     break;
            case GameSize::Medium:  row = Puzzles::Medium[level][y];    break;
            default:                row = Puzzles::Large[level][y];     break;
        }

        memcpy(&this->puzzle[y + 1][1], row, this->getWidth());

    }

    if (Utils::random(2) == 0) this->flipHorizontal();
    if (Utils::random(2) == 0) this->flipVertical();

    memcpy(this->reset, this->puzzle, sizeof(this->reset));
    memcpy(this->solution, this->puzzle, sizeof(this->solution));

    this->fillPuzzle();
    this->updateNumbers(this->puzzle);
    this->updateNumbers(this->solution);

    if (this->gameLevel == GameLevel::Hard) this->hideNumbers();

}

// The board, blank, from right to left; and upside down.

void Game::flipHorizontal() {

    auto turn = [](uint8_t tile) -> uint8_t {
        return tile == Tiles::Horizontal_Blank_Start ? Tiles::Horizontal_Blank_End : tile == Tiles::Horizontal_Blank_End ? Tiles::Horizontal_Blank_Start : tile;
    };

    for (uint8_t y = 1; y <= this->getHeight(); y++) {

        for (uint8_t x = 1; x <= this->getWidth() / 2; x++) {

            const uint8_t x2 = this->getWidth() + 1 - x;
            const uint8_t left = this->puzzle[y][x];

            this->puzzle[y][x] = turn(this->puzzle[y][x2]);
            this->puzzle[y][x2] = turn(left);

        }

    }

}

void Game::flipVertical() {

    auto turn = [](uint8_t tile) -> uint8_t {
        return tile == Tiles::Vertical_Blank_Start ? Tiles::Vertical_Blank_End : tile == Tiles::Vertical_Blank_End ? Tiles::Vertical_Blank_Start : tile;
    };

    for (uint8_t x = 1; x <= this->getWidth(); x++) {

        // The middle row (the height is odd) changes places with itself.

        for (uint8_t y = 1; y <= (this->getHeight() + 1) / 2; y++) {

            const uint8_t y2 = this->getHeight() + 1 - y;
            const uint8_t top = this->puzzle[y][x];

            this->puzzle[y][x] = turn(this->puzzle[y2][x]);
            this->puzzle[y2][x] = turn(top);

        }

    }

}

// Puts magnets in the solution: one somewhere, then the rest in order, each
// the way round that touches no like pole. If neither way will do (or, now
// and then, by chance) the tile is neutral.

void Game::fillPuzzle() {

    while (true) {

        const uint8_t x = Utils::random(this->getWidth()) + 1;
        const uint8_t y = Utils::random(this->getHeight()) + 1;

        if (isStart(this->solution[y][x])) {
            place(this->solution, x, y, Utils::random(2) == 0 ? TileKind::MinusPlus : TileKind::PlusMinus);
            break;
        }

    }

    for (uint8_t y = 1; y <= this->getHeight(); y++) {

        for (uint8_t x = 1; x <= this->getWidth(); x++) {

            const uint8_t tile = this->solution[y][x];

            if (!isStart(tile) || kindOf(tile) != TileKind::Blank) continue;

            if (Utils::random(100) >= Constants::Fill_Neutral[static_cast<uint8_t>(this->gameSize)]) {

                const bool swap = Utils::random(2) == 0;

                place(this->solution, x, y, swap ? TileKind::PlusMinus : TileKind::MinusPlus);
                if (this->isValidTile(this->solution, x, y)) continue;

                place(this->solution, x, y, swap ? TileKind::MinusPlus : TileKind::PlusMinus);
                if (this->isValidTile(this->solution, x, y)) continue;

            }

            place(this->solution, x, y, TileKind::Neutral);

        }

    }

}

void Game::updateNumbers(Grid &grid) {

    const uint8_t w = this->getWidth();
    const uint8_t h = this->getHeight();

    for (uint8_t y = 1; y <= h; y++) {

        grid[y][0] = 0;
        grid[y][w + 1] = 0;

        for (uint8_t x = 1; x <= w; x++) {
            if (isPlus(grid[y][x])) grid[y][0]++;
            if (isMinus(grid[y][x])) grid[y][w + 1]++;
        }

    }

    for (uint8_t x = 1; x <= w; x++) {

        grid[0][x] = 0;
        grid[h + 1][x] = 0;

        for (uint8_t y = 1; y <= h; y++) {
            if (isPlus(grid[y][x])) grid[0][x]++;
            if (isMinus(grid[y][x])) grid[h + 1][x]++;
        }

    }

}

// Hard: half of the numbers on each side are not shown.

void Game::hideNumbers() {

    const uint8_t w = this->getWidth();
    const uint8_t h = this->getHeight();

    auto hide = [](uint8_t &number) {
        if (number == Constants::NoNumber) return false;
        number = Constants::NoNumber;
        return true;
    };

    for (uint8_t i = 0; i < w / 2; i++) {
        while (!hide(this->solution[0][Utils::random(w) + 1])) { }
        while (!hide(this->solution[h + 1][Utils::random(w) + 1])) { }
    }

    for (uint8_t i = 0; i < h / 2; i++) {
        while (!hide(this->solution[Utils::random(h) + 1][0])) { }
        while (!hide(this->solution[Utils::random(h) + 1][w + 1])) { }
    }

}


// ----------------------------------------------------------------------------
//  Playing it ..
//
TileKind Game::getTile() const {

    return kindOf(this->puzzle[this->y][this->x]);

}

ValidMove Game::setTile(TileKind kind) {

    uint8_t x = this->x;
    uint8_t y = this->y;

    this->startOf(x, y);
    place(this->puzzle, x, y, kind);
    this->updateNumbers_Puzzle();

    if (kind == TileKind::Neutral || kind == TileKind::Blank) return ValidMove::Neutral;

    return this->isValidTile(this->puzzle, x, y) ? ValidMove::Valid : ValidMove::NotValid;

}

void Game::clearPuzzle() {

    memcpy(this->puzzle, this->reset, sizeof(this->puzzle));
    this->updateNumbers_Puzzle();

}

void Game::copy_SolutionToPuzzle() {

    memcpy(this->puzzle, this->solution, sizeof(this->puzzle));
    this->updateNumbers_Puzzle();           // the solution's may be hidden

}

// Every number shown is right, no tile is blank and no like poles touch. It
// need not be the solution the numbers were made from.

bool Game::isGameComplete() const {

    const uint8_t w = this->getWidth();
    const uint8_t h = this->getHeight();

    auto wrong = [&](uint8_t y, uint8_t x) {
        return this->solution[y][x] != Constants::NoNumber && this->solution[y][x] != this->puzzle[y][x];
    };

    for (uint8_t y = 1; y <= h; y++) {
        if (wrong(y, 0) || wrong(y, w + 1)) return false;
    }

    for (uint8_t x = 1; x <= w; x++) {
        if (wrong(0, x) || wrong(h + 1, x)) return false;
    }

    for (uint8_t y = 1; y <= h; y++) {

        for (uint8_t x = 1; x <= w; x++) {

            const uint8_t tile = this->puzzle[y][x];

            if (!isStart(tile)) continue;
            if (kindOf(tile) == TileKind::Blank || !this->isValidTile(this->puzzle, x, y)) return false;

        }

    }

    return true;

}

// The first tile that is not as in the solution or, if all are, the first
// blank one filled in.

Hint Game::getHint() {

    Hint hint;

    for (uint8_t pass = 0; pass < 2; pass++) {

        for (uint8_t y = 1; y <= this->getHeight(); y++) {

            for (uint8_t x = 1; x <= this->getWidth(); x++) {

                const uint8_t tile = this->puzzle[y][x];
                const bool blank = kindOf(tile) == TileKind::Blank;

                if (!isStart(tile) || tile == this->solution[y][x] || blank != (pass == 1)) continue;

                hint.x = x;
                hint.y = y;
                hint.hintType = blank ? HintType::TileAdded : HintType::InvalidTile;

                if (blank) {
                    place(this->puzzle, x, y, kindOf(this->solution[y][x]));
                    this->updateNumbers_Puzzle();
                }

                return hint;

            }

        }

    }

    return hint;

}
