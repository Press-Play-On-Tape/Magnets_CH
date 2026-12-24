#include "Magnets.h"

#include "images/Images.h"
#include "sounds/Sound.h"
#include "utils/Utils.h"

using Utils::pressed;


void Magnets::title_Init() {

    this->gameState = GameState::Title_Play;
    this->frameCount = 0;
    this->titleAnimations = 0;

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Magnets::title_Update() {

    this->frameCount++;

    const GameState was = this->gameState;
    const GameSize size = this->game.getGameSize();
    const GameLevel level = this->game.getGameLevel();

    switch (this->gameState) {

        case GameState::Title_Play:

            if (pressed(DOWN_BUTTON)) {
                this->gameState = GameState::Title_Options;
            }
            else if (pressed(A_BUTTON)) {
                this->gameState = GameState::Title_SelectSize;
            }

            break;

        case GameState::Title_Options:

            if (pressed(UP_BUTTON)) {
                this->gameState = GameState::Title_Play;
            }
            else if (pressed(A_BUTTON)) {
                this->gameState = this->cookie->sound ? GameState::Title_Sound_On : GameState::Title_Sound_Off;
            }

            break;

        case GameState::Title_Sound_On:
        case GameState::Title_Sound_Off:

            if (pressed(UP_BUTTON)) this->gameState = GameState::Title_Sound_On;
            if (pressed(DOWN_BUTTON)) this->gameState = GameState::Title_Sound_Off;

            if (pressed(A_BUTTON)) {
                this->cookie->sound = this->gameState == GameState::Title_Sound_On ? 1 : 0;
                Sound::setOn(this->cookie->sound);
                Sound::play(Sound::Effect::Select);
            }
            else if (pressed(B_BUTTON)) {
                this->gameState = GameState::Title_Options;
                this->cookie->saveCookie();
            }

            break;

        case GameState::Title_SelectSize:

            if (pressed(UP_BUTTON) && size > GameSize::Small) {
                this->game.setGameSize(static_cast<GameSize>(static_cast<uint8_t>(size) - 1));
            }

            if (pressed(DOWN_BUTTON) && size < GameSize::Large) {
                this->game.setGameSize(static_cast<GameSize>(static_cast<uint8_t>(size) + 1));
            }

            if (pressed(A_BUTTON)) {
                this->gameState = GameState::Title_SelectHardness;
            }
            else if (pressed(B_BUTTON)) {
                this->gameState = GameState::Title_Play;
            }

            break;

        case GameState::Title_SelectHardness:

            if (pressed(UP_BUTTON)) this->game.setGameLevel(GameLevel::Easy);
            if (pressed(DOWN_BUTTON)) this->game.setGameLevel(GameLevel::Hard);

            if (pressed(A_BUTTON)) {

                this->gameState = GameState::Play_Init;

                if (this->cookie->gameSize != this->game.getGameSize() || this->cookie->gameLevel != this->game.getGameLevel()) {
                    this->cookie->gameSize = this->game.getGameSize();
                    this->cookie->gameLevel = this->game.getGameLevel();
                    this->cookie->saveCookie();
                }

            }
            else if (pressed(B_BUTTON)) {
                this->gameState = GameState::Title_SelectSize;
            }

            break;

        default: break;

    }

    if (this->gameState != was || this->game.getGameSize() != size || this->game.getGameLevel() != level) {
        Sound::play(Sound::Effect::Select);
        this->titleAnimations = Constants::Title_Done;      // a button skips the opening
    }

    if (this->titleAnimations < Constants::Title_Done) this->titleAnimations += 2;

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void Magnets::renderWaves() {

    // The top one goes right and the bottom one left, a little faster.

    this->waveCounter = (this->waveCounter + 1) % (Layout::WaveWidth * 20);

    const int16_t top = (this->waveCounter * 3 / 5) % Layout::WaveWidth;
    const int16_t bot = -((this->waveCounter * 3 / 4) % Layout::WaveWidth);

    Utils::sprite(Images::Wave_Top, top, Layout::WaveTopY);
    Utils::sprite(Images::Wave_Top, top - Layout::WaveWidth, Layout::WaveTopY);
    Utils::sprite(Images::Wave_Bot, bot, Layout::WaveBotY);
    Utils::sprite(Images::Wave_Bot, bot + Layout::WaveWidth, Layout::WaveBotY);

}

void Magnets::renderOption(const uint8_t * const *word, uint8_t line, bool chosen, int16_t y) {

    y += line * Layout::MenuSpacing;

    if (chosen) Utils::sprite(Images::Menu_Arrow, Layout::MenuArrowX, y);
    Utils::sprite(word[chosen], Layout::MenuX, y);

}

void Magnets::title() {

    this->title_Update();

    gfx_clear(Colour::Night);
    this->renderWaves();

    if (this->gameState == GameState::Play_Init) return;

    // The title waits in the middle, then rises as the menu comes up from below.

    int16_t gone = this->titleAnimations < Constants::Title_Start_Action ? 0 : this->titleAnimations - Constants::Title_Start_Action;
    if (gone > (int16_t)Constants::Title_Action_Length) gone = Constants::Title_Action_Length;

    const int16_t titleY = Layout::TitleStartY - (Layout::TitleStartY - Layout::TitleY) * gone / Constants::Title_Action_Length;
    const int16_t menuY = Layout::Screen - (Layout::Screen - Layout::MenuTitleY) * gone / Constants::Title_Action_Length;

    Utils::sprite(Images::Title_Magnets, Layout::TitleX, titleY);

    switch (this->gameState) {

        case GameState::Title_Sound_On:
        case GameState::Title_Sound_Off:
            {
                const bool onChosen = this->gameState == GameState::Title_Sound_On;
                const bool isOn = this->cookie->sound;
                const int16_t onY = Layout::MenuListY;
                const int16_t offY = onY + Layout::MenuSpacing;

                Utils::sprite(Images::Sound_Heading, Layout::MenuX, Layout::MenuHeadingY);
                Utils::sprite(Images::Menu_Arrow, Layout::MenuArrowX, onChosen ? onY : offY);
                Utils::sprite(Images::Menu_Radio[isOn], Layout::MenuX, onY);
                Utils::sprite(Images::Sound_On[onChosen], Layout::RadioWordX, onY);
                Utils::sprite(Images::Menu_Radio[!isOn], Layout::MenuX, offY);
                Utils::sprite(Images::Sound_Off[!onChosen], Layout::RadioWordX, offY);
            }
            break;

        case GameState::Title_SelectSize:
            Utils::sprite(Images::Size_Heading, Layout::MenuX, Layout::MenuHeadingY);
            this->renderOption(Images::Size_Small, 0, this->game.getGameSize() == GameSize::Small, Layout::MenuListY);
            this->renderOption(Images::Size_Medium, 1, this->game.getGameSize() == GameSize::Medium, Layout::MenuListY);
            this->renderOption(Images::Size_Large, 2, this->game.getGameSize() == GameSize::Large, Layout::MenuListY);
            break;

        case GameState::Title_SelectHardness:
            Utils::sprite(Images::Mode_Heading, Layout::MenuX, Layout::MenuHeadingY);
            this->renderOption(Images::Mode_Easy, 0, this->game.getGameLevel() == GameLevel::Easy, Layout::MenuListY);
            this->renderOption(Images::Mode_Hard, 1, this->game.getGameLevel() == GameLevel::Hard, Layout::MenuListY);
            break;

        default:
            this->renderOption(Images::Title_NewGame, 0, this->gameState == GameState::Title_Play, menuY);
            this->renderOption(Images::Title_Options, 1, this->gameState == GameState::Title_Options, menuY);
            break;

    }

}
