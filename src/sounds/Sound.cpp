#include "Sound.h"
#include "Sounds.h"

namespace Sound {

    static_assert(sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]) == static_cast<uint8_t>(Effect::COUNT), "one for each Effect");

    void begin(bool on)         { audio::begin(Sounds::EFFECTS, static_cast<uint8_t>(Effect::COUNT), on); }
    void setOn(bool on)         { audio::setOn(on); }
    void play(Effect effect)    { audio::sfx(static_cast<uint8_t>(effect)); }
    void win()                  { audio::melody(Sounds::WIN, false); }

}
