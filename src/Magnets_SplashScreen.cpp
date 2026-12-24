#include "Magnets.h"

#include "images/Images.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Regicide's pictures (art/Splash_*.png),
//  animation and palette (Palettes::Splash, loaded in setup()). The game's
//  palette comes in when it is left.
//
void Magnets::splashScreen() {

    constexpr int16_t CentreY = 32;
    constexpr uint8_t Step = 21;                            // frames of each of its four steps

    gfx_clear(0);

    if (this->splashCounter < 32) this->splashCounter++;    // a moment before a button can skip it

    if (this->splashCounter == 32 && Utils::pressed(A_BUTTON | B_BUTTON | Utils::BUTTON_MENU)) {

        Utils::randomSeed(micros() ^ chgame.frameCount);
        pal::init(Palettes::Game);
        pal::setCycling(false);
        this->gameState = GameState::Title_Init;
        return;                                             // not the splash in the game's colours for a frame

    }

    Utils::sprite(Images::Splash_PPOT, 32, CentreY + 17);

    const uint8_t step = (chgame.frameCount / Step) % 4;

    if (step < 2) Utils::sprite(Images::Splash_Arrow, 91, CentreY + 25);

    // The tape's reels turn: the dot goes round, the spindle comes and goes.

    if (step > 0) gfx_pixel(52, CentreY + 29 + step, Palettes::SplashColour::White);
    if (step == 1 || step == 3) Utils::sprite(Images::Splash_Spindle, 45, CentreY + 28);

}
