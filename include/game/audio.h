#pragma once

#include <AL/al.h>
#include <AL/alc.h> 
#include <stdio.h>

#include "audio_map.h"

#define MAX_SOURCES 256

struct AudioSystem {
    ALCdevice* device = NULL;
    ALCcontext* context = NULL;

    unsigned int sources[MAX_SOURCES] = {};
    StepAudio steps = {};
    DigAudio digging = {};
    LiquidAudio liquid = {};
};

AudioSystem initAudio();
void shutdownAudio(AudioSystem& audio);
void setVolume(unsigned int& source,float volume);
void playSound(unsigned int& source);
void pauseSound(unsigned int& source);
void stopSound(unsigned int& source);
int loadOgg(unsigned int& source,const char* filename);
void loadAudioMap(AudioSystem& audio);
void destroyAudioMap(AudioSystem& audio);
