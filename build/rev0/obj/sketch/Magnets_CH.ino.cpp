#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/Magnets_CH/Magnets_CH.ino"
// Magnets, for CHGame.
//
// Fill the board with magnets and blanks so that the numbers of + and - in
// every row and column are right, and no two like poles touch. The original
// is Press Play On Tape's Magnets for the Arduboy FX (its files are kept in
// original/).
//
// The game is in src/, with the original's file names. The art is in
// art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Magnets.h"
#include "src/entities/Cookie.h"
#include "src/utils/Constants.h"
#include "src/utils/Palettes.h"

Magnets magnets;
Cookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("MGNT 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A / FX_B
    chgame.setFrameRate(Constants::FrameRate);

    cookie.load();
    magnets.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    magnets.loop();

    gfx_flushAsync();

}
