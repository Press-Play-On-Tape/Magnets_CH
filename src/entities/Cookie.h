#pragma once

#include <CHGame.h>
#include "../utils/Enums.h"

// What is remembered: the sound setting, and the size and level last played.
// On CHGame it is a save:: record in flash. saveCookie() only marks it
// changed: flush() writes it, between gfx_wait() and the flush
// (Magnets_CH.ino).

class Cookie {

    public:

        static constexpr uint32_t Magic = save::magic("Mgnt");
        static constexpr uint8_t Version = 1;

        uint8_t sound = 1;
        GameSize gameSize = GameSize::Small;
        GameLevel gameLevel = GameLevel::Easy;

    private:

        static bool dirty;

    public:

        void load() {

            if (!save::load(Magic, Version, *this) || this->sound > 1 || this->gameSize > GameSize::Large || this->gameLevel > GameLevel::Hard) {
                this->sound = 1;
                this->gameSize = GameSize::Small;
                this->gameLevel = GameLevel::Easy;
            }

        }

        void saveCookie() {

            dirty = true;

        }

        void flush() {

            if (dirty) {
                save::store(Magic, Version, *this);
                dirty = false;
            }

        }

};
