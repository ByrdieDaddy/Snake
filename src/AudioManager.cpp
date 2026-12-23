#include "AudioManager.h"

AudioManager::AudioManager() 
{
    eatFX = LoadSound("assets/crunchFX.mp3");
}

AudioManager::~AudioManager()
{
    UnloadSound(eatFX);
}

void AudioManager::playSound()
{
    PlaySound(eatFX);
}