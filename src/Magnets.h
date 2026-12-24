#pragma once

#include "entities/Cookie.h"
#include "entities/Game.h"
#include "utils/Constants.h"
#include "utils/Enums.h"

class Magnets {

    private:

        GameState gameState = GameState::SplashScreen;
        Cookie *cookie = nullptr;
        Game game;
        Hint hint;

        uint16_t frameCount = 0;
        uint8_t hintCount = 0;

        uint8_t splashCounter = 0;
        uint16_t titleAnimations = 0;
        uint16_t waveCounter = 0;
        uint8_t bounce[Constants::Hooray_Letters] = {};

    public:

        void setup(Cookie *cookie);
        void loop();

        GameState getState() const          { return this->gameState; }
        Game &getGame()                     { return this->game; }
        const Hint &getHint() const         { return this->hint; }

    private:

        // Magnets_SplashScreen.cpp
        void splashScreen();

        // Magnets_MainMenu.cpp
        void title_Init();
        void title_Update();
        void title();
        void renderWaves();
        void renderOption(const uint8_t * const *word, uint8_t line, bool chosen, int16_t y);

        // Magnets_Play.cpp
        void play_Init();
        void play_Update();
        void play_Board();
        void play_Menu();
        void play();
        void changeTile(TileKind kind);
        bool checkComplete();

        // Magnets_Render.cpp
        void renderGrid(bool renderGuides);
        void renderMenu();
        void renderNumber(uint8_t row, uint8_t col, const uint8_t * const *right, int16_t x, int16_t y);

};
