#include "Magnets.h"

#include <CHGame.h>
#include "images/Images.h"
#include "sounds/Sound.h"
#include "utils/Utils.h"

using Utils::pressed;
using Utils::repeat;


void Magnets::play_Init() {

    this->gameState = GameState::Play;
    this->frameCount = 0;
    this->hintCount = 0;
    this->game.setup();
    this->game.loadPuzzle();

    // HOORAY! falls a letter at a time.

    for (uint8_t i = 0; i < Constants::Hooray_Letters; i++) {
        this->bounce[i] = (Constants::Hooray_Letters - 1 - i) * 2;
    }

}

bool Magnets::checkComplete() {

    if (!this->game.isGameComplete()) return false;

    this->gameState = GameState::Play_Hooray;
    this->frameCount = 0;
    Sound::win();
    return true;

}

void Magnets::changeTile(TileKind kind) {

    const ValidMove move = this->game.setTile(kind);

    this->frameCount = 0;

    if (this->checkComplete()) return;

    switch (move) {

        case ValidMove::Valid:
            Sound::play(Sound::Effect::Valid);
            break;

        case ValidMove::NotValid:
            Sound::play(Sound::Effect::NotValid);
            audio::led(audio::LED_BLINK);
            break;

        case ValidMove::Neutral:
            Sound::play(Sound::Effect::Neutral);
            break;

    }

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Magnets::play_Board() {

    const uint8_t x = this->game.getX();
    const uint8_t y = this->game.getY();

    if (repeat(RIGHT_BUTTON) && x < this->game.getWidth())  { this->game.setX(x + 1); this->frameCount = 0; }
    if (repeat(LEFT_BUTTON) && x > 1)                       { this->game.setX(x - 1); this->frameCount = 0; }
    if (repeat(UP_BUTTON) && y > 1)                         { this->game.setY(y - 1); this->frameCount = 0; }

    // Down goes on to the menu, but holding it stops at the last row.

    if (repeat(DOWN_BUTTON) && y < this->game.getHeight()) {
        this->game.setY(y + 1);
        this->frameCount = 0;
    }
    else if (pressed(DOWN_BUTTON) || pressed(Utils::BUTTON_MENU)) {
        this->gameState = GameState::Play_Menu_Clear;
        Sound::play(Sound::Effect::Select);
        return;
    }

    if (pressed(A_BUTTON)) {            // round: - +, + -, blank

        switch (this->game.getTile()) {
            case TileKind::Blank:       this->changeTile(TileKind::MinusPlus);  break;
            case TileKind::MinusPlus:   this->changeTile(TileKind::PlusMinus);  break;
            case TileKind::PlusMinus:   this->changeTile(TileKind::Blank);      break;
            case TileKind::Neutral:     this->changeTile(TileKind::PlusMinus);  break;
        }

    }
    else if (pressed(B_BUTTON)) {       // neutral, or back to blank

        this->changeTile(this->game.getTile() == TileKind::Neutral ? TileKind::Blank : TileKind::Neutral);

    }

}

void Magnets::play_Menu() {

    if (pressed(UP_BUTTON | B_BUTTON | Utils::BUTTON_MENU)) {
        this->gameState = GameState::Play;
        this->frameCount = 0;
        return;
    }

    if (pressed(LEFT_BUTTON) && this->gameState > GameState::Play_Menu_Clear) {
        this->gameState--;
        Sound::play(Sound::Effect::Select);
    }
    else if (pressed(RIGHT_BUTTON) && this->gameState < GameState::Play_Menu_Exit) {
        this->gameState++;
        Sound::play(Sound::Effect::Select);
    }

    if (!pressed(A_BUTTON)) return;

    Sound::play(Sound::Effect::Select);

    switch (this->gameState) {

        case GameState::Play_Menu_Clear:
            this->game.clearPuzzle();
            this->game.setX(1);
            this->game.setY(1);
            this->gameState = GameState::Play;
            this->frameCount = 0;
            break;

        case GameState::Play_Menu_Hint:

            this->hint = this->game.getHint();

            if (this->hint.hintType != HintType::None) {
                this->game.setX(this->hint.x);
                this->game.setY(this->hint.y);
            }

            // The hint may have been the last tile.

            if (this->checkComplete()) break;

            this->gameState = GameState::Play_Hint;
            this->hintCount = Constants::Hint_Frames;
            this->frameCount = 0;
            break;

        case GameState::Play_Menu_Solve:
            this->game.copy_SolutionToPuzzle();
            break;

        case GameState::Play_Menu_Exit:
            this->gameState = GameState::Title_Init;
            break;

        default: break;

    }

}

void Magnets::play_Update() {

    this->frameCount++;

    switch (this->gameState) {

        case GameState::Play:
            this->play_Board();
            break;

        case GameState::Play_Hooray:

            if (this->frameCount % 2 == 0) {

                for (uint8_t &letter : this->bounce) {
                    if (letter < Constants::Bounce_Last) letter++;
                }

            }

            if (this->bounce[0] == Constants::Bounce_Last && pressed(A_BUTTON | B_BUTTON)) {
                this->gameState = GameState::Title_Init;
            }

            break;

        case GameState::Play_Hint:

            // Shown for a while, or until a button is pressed.

            if (--this->hintCount == 0 || pressed(0xFF)) this->gameState = GameState::Play;
            break;

        default:
            this->play_Menu();
            break;

    }

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void Magnets::play() {

    this->play_Update();

    gfx_clear(Colour::Night);

    if (this->gameState == GameState::Title_Init) return;

    this->renderGrid(this->gameState == GameState::Play || this->gameState == GameState::Play_Hint);
    this->renderMenu();

    if (this->gameState == GameState::Play_Hooray) {

        for (uint8_t i = 0; i < Constants::Hooray_Letters; i++) {
            Utils::sprite(Images::Hooray[i], Layout::HoorayX[i], Layout::HoorayY + Constants::Bounce[this->bounce[i]]);
        }

    }

}
