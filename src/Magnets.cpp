#include "Magnets.h"

#include "sounds/Sound.h"

bool Cookie::dirty = false;


void Magnets::setup(Cookie *cookie) {

    this->cookie = cookie;
    this->game.setup();
    this->game.setGameSize(cookie->gameSize);
    this->game.setGameLevel(cookie->gameLevel);
    Sound::begin(cookie->sound);

}

void Magnets::loop() {

    switch (this->gameState) {

        case GameState::SplashScreen:
            this->splashScreen();
            break;

        case GameState::Title_Init:
            this->title_Init();
            [[fallthrough]];

        case GameState::Title_Play ... GameState::Title_SelectHardness:
            this->title();
            break;

        case GameState::Play_Init:
            this->play_Init();
            [[fallthrough]];

        case GameState::Play ... GameState::Play_Hint:
            this->play();
            break;

    }

}
