#pragma once

#include <stdint.h>

// The game's sounds (the tables are in Sounds.h, compiled in Sound.cpp alone).
namespace Sound {

    enum class Effect : uint8_t { Select, Valid, NotValid, Neutral, COUNT };

    void begin(bool on);
    void setOn(bool on);
    void play(Effect effect);
    void win();

}
