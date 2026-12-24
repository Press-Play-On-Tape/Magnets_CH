#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The Arduboy original was silent: it lit its LED green for a magnet that
//  fits and red for one that touches a like pole. CHGame has no coloured LED,
//  so these say it instead. OPTIONS turns them off.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    AUDIO_STEPS(SELECT)     = { AUDIO_STEP(1800, 0, 14) };
    AUDIO_STEPS(VALID)      = { AUDIO_STEP(1500, 0, 22), AUDIO_STEP(2240, 0, 36) };
    AUDIO_STEPS(NOT_VALID)  = { AUDIO_STEP(420, 300, 70), AUDIO_REST(16), AUDIO_STEP(300, 220, 90) };
    AUDIO_STEPS(NEUTRAL)    = { AUDIO_STEP(1100, 0, 16) };

    // In the order of Sound::Effect.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(SELECT, 1),
        AUDIO_EFFECT(VALID, 2),
        AUDIO_EFFECT(NOT_VALID, 2),
        AUDIO_EFFECT(NEUTRAL, 1),
    };

    // HOORAY! (MIDI note, length) pairs, 0 = a rest.
    static const uint8_t WIN_NOTES[] = {
        79,1, 84,1, 88,1, 91,3, 88,1, 91,4, 0,1,
        89,1, 91,1, 93,1, 96,6,
    };

    static const audio::Melody WIN = { WIN_NOTES, sizeof(WIN_NOTES) / 2, 95, 12 };

}
