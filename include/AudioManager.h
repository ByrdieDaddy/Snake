#pragma once
#include "raylib.h"

class AudioManager {
    private:
        Sound eatFX;
    public:

        AudioManager();
        ~AudioManager();
        void playSound();
};