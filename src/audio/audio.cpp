#include "audio.h"
#include "stb_vorbis.c"

AudioSystem initAudio() {
    AudioSystem system = {};

    ALCdevice* device = alcOpenDevice(nullptr);

    if (!device) {
        printf("failed to open audio device /n");
        return system;
    }

    ALCcontext* audioContext = alcCreateContext(device,nullptr);

    if (!audioContext) {
        printf("failed to create audio context /n");
        shutdownAudio(system);
        return system;
    }

    if (!alcMakeContextCurrent(audioContext)) {
        printf("failed to create audio context /n");
        shutdownAudio(system);
        return system;
    }
 
    alGenSources(MAX_SOURCES,system.sources);

    system.device = device;
    system.context = audioContext;

    loadAudioMap(system);
 
    return system;
}

void shutdownAudio(AudioSystem& audio) {

    destroyAudioMap(audio);

    if (audio.context) 
        alcMakeContextCurrent(audio.context);

    alDeleteSources(MAX_SOURCES,audio.sources);

    alcMakeContextCurrent(nullptr);

    if (audio.context) {
        alcDestroyContext(audio.context);
        audio.context = nullptr;
    }

    if (audio.device) {
        alcCloseDevice(audio.device);
        audio.device = nullptr;
    }

}


void setVolume(unsigned int& source,float volume) {
    alSourcef(source,AL_GAIN,volume);
}

void playSound(unsigned int& source) {
    alSourcePlay(source);
}

void pauseSound(unsigned int& source) {
    alSourcePause(source);
}

void stopSound(unsigned int& source) {
    alSourceStop(source);
}

int loadOgg(unsigned int& source,const char* filename) {
    int channels;
    int sampleRate;

    short* samples = nullptr;

    int sampleCount = stb_vorbis_decode_filename(filename,
        &channels,
        &sampleRate,
        &samples);
    
    if (sampleCount <= 0) {
        printf("failed to load OGG file /n");
        return 0;
    }

    ALenum format;

    if (channels == 1) {
        format = AL_FORMAT_MONO16;
    } else if (channels == 2) {
        format = AL_FORMAT_STEREO16;
    }
    else {
        printf("unsupported channel count /n");
        free(samples);
        return 0;
    }


    unsigned int buffer;
    alGenBuffers(1,&buffer);

    
    if (alGetError() != AL_NO_ERROR) {
        printf("Failed to upload audio data/n");
        alDeleteBuffers(1,&buffer);
        return 0;
    }
    
    alBufferData(buffer,format,samples,sampleCount * channels * sizeof(short),
    sampleRate);

    alSourcei(source,AL_BUFFER,buffer);

    free(samples);

    return buffer;
}

void loadAudioMap(AudioSystem& audio) {
    // step audios
    // grass
    unsigned int grass1 = loadOgg(audio.sources[INDEX_GRASS_STEP0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/grass1.ogg");
    unsigned int grass2 = loadOgg(audio.sources[INDEX_GRASS_STEP1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/grass2.ogg");
    unsigned int grass3 = loadOgg(audio.sources[INDEX_GRASS_STEP2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/grass3.ogg");
    unsigned int grass4 = loadOgg(audio.sources[INDEX_GRASS_STEP3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/grass4.ogg");
    unsigned int grass5 = loadOgg(audio.sources[INDEX_GRASS_STEP4],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/grass5.ogg");
    unsigned int grass6 = loadOgg(audio.sources[INDEX_GRASS_STEP5],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/grass6.ogg");

    unsigned int stone1 = loadOgg(audio.sources[INDEX_STONE_STEP0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/stone1.ogg");
    unsigned int stone2 = loadOgg(audio.sources[INDEX_STONE_STEP1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/stone2.ogg");
    unsigned int stone3 = loadOgg(audio.sources[INDEX_STONE_STEP2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/stone3.ogg");
    unsigned int stone4 = loadOgg(audio.sources[INDEX_STONE_STEP3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/stone4.ogg");
    unsigned int stone5 = loadOgg(audio.sources[INDEX_STONE_STEP4],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/stone5.ogg");
    unsigned int stone6 = loadOgg(audio.sources[INDEX_STONE_STEP5],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/stone6.ogg");

    unsigned int wood1 = loadOgg(audio.sources[INDEX_WOOD_STEP0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/wood1.ogg");
    unsigned int wood2 = loadOgg(audio.sources[INDEX_WOOD_STEP1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/wood2.ogg");
    unsigned int wood3 = loadOgg(audio.sources[INDEX_WOOD_STEP2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/wood3.ogg");
    unsigned int wood4 = loadOgg(audio.sources[INDEX_WOOD_STEP3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/wood4.ogg");     
    unsigned int wood5 = loadOgg(audio.sources[INDEX_WOOD_STEP4],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/wood5.ogg");     
    unsigned int wood6 = loadOgg(audio.sources[INDEX_WOOD_STEP5],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/step/wood6.ogg");     

    StepAudio steps = {.grass1=grass1,.grass2=grass2,.grass3=grass3,.grass4=grass4,.grass5=grass5,.grass6=grass6,
                      .stone1=stone1,.stone2=stone2,.stone3=stone3,.stone4=stone4,.stone5=stone5,.stone6=stone6,
                        .wood1=wood1,.wood2=wood2,.wood3=wood3,.wood4=wood4,.wood5=wood5,.wood6=wood6};

    // dig audios
    grass1 = loadOgg(audio.sources[INDEX_GRASS_DIG0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/grass1.ogg");
    grass2 = loadOgg(audio.sources[INDEX_GRASS_DIG1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/grass2.ogg");
    grass3 = loadOgg(audio.sources[INDEX_GRASS_DIG2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/grass3.ogg");
    grass4 = loadOgg(audio.sources[INDEX_GRASS_DIG3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/grass4.ogg"); 

    unsigned int gravel1 = loadOgg(audio.sources[INDEX_GRAVEL_DIG0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/gravel1.ogg");
    unsigned int gravel2 = loadOgg(audio.sources[INDEX_GRAVEL_DIG1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/gravel2.ogg");
    unsigned int gravel3 = loadOgg(audio.sources[INDEX_GRAVEL_DIG2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/gravel3.ogg");
    unsigned int gravel4 = loadOgg(audio.sources[INDEX_GRAVEL_DIG3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/gravel4.ogg");
    
    stone1 = loadOgg(audio.sources[INDEX_STONE_DIG0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/stone1.ogg");
    stone2 = loadOgg(audio.sources[INDEX_STONE_DIG1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/stone2.ogg");
    stone3 = loadOgg(audio.sources[INDEX_STONE_DIG2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/stone3.ogg");
    stone4 = loadOgg(audio.sources[INDEX_STONE_DIG3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/stone4.ogg");     
    
    wood1 = loadOgg(audio.sources[INDEX_WOOD_DIG0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/wood1.ogg");
    wood2 = loadOgg(audio.sources[INDEX_WOOD_DIG1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/wood2.ogg");
    wood3 = loadOgg(audio.sources[INDEX_WOOD_DIG2],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/wood3.ogg");
    wood4 = loadOgg(audio.sources[INDEX_WOOD_DIG3],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/dig/wood4.ogg");     
        
    DigAudio digging = {.grass1=grass1,.grass2=grass2,.grass3=grass3,.grass4=grass4,
                        .gravel1=gravel1,.gravel2=gravel2,.gravel3=gravel3,.gravel4=gravel4,
                        .stone1=stone1,.stone2=stone2,.stone3=stone3,.stone4=stone4,
                        .wood1=wood1,.wood2=wood2,.wood3=wood3,.wood4=wood4};

    unsigned int splash1 = loadOgg(audio.sources[INDEX_SPLASH0],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/liquid/splash.ogg");
    unsigned int splash2 = loadOgg(audio.sources[INDEX_SPLASH1],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/liquid/splash2.ogg");
    unsigned int heavySplash = loadOgg(audio.sources[INDEX_HEAVY_SPLASH],"C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/audio/liquid/heavy_splash.ogg");

    LiquidAudio liquid = {.splash1=splash1,.splash2=splash2,.heavySplash=heavySplash};

    audio.steps = steps;
    audio.digging = digging;
    audio.liquid = liquid;
}

void destroyAudioMap(AudioSystem& audio) {
    StepAudio& steps = audio.steps;
    DigAudio& dig = audio.digging;
    LiquidAudio& liquid = audio.liquid;

    alDeleteBuffers(1,&steps.grass1);
    alDeleteBuffers(1,&steps.grass2);
    alDeleteBuffers(1,&steps.grass3);
    alDeleteBuffers(1,&steps.grass4);
    alDeleteBuffers(1,&steps.grass5);
    alDeleteBuffers(1,&steps.grass6);

    alDeleteBuffers(1,&steps.stone1);
    alDeleteBuffers(1,&steps.stone2);
    alDeleteBuffers(1,&steps.stone3);
    alDeleteBuffers(1,&steps.stone4);
    alDeleteBuffers(1,&steps.stone5);
    alDeleteBuffers(1,&steps.stone6);
    
    alDeleteBuffers(1,&dig.grass1);
    alDeleteBuffers(1,&dig.grass2);
    alDeleteBuffers(1,&dig.grass3);
    alDeleteBuffers(1,&dig.grass4); 
    
    alDeleteBuffers(1,&dig.gravel1);
    alDeleteBuffers(1,&dig.gravel2);
    alDeleteBuffers(1,&dig.gravel3);
    alDeleteBuffers(1,&dig.gravel4); 

    alDeleteBuffers(1,&dig.stone1);
    alDeleteBuffers(1,&dig.stone2);
    alDeleteBuffers(1,&dig.stone3);
    alDeleteBuffers(1,&dig.stone4); 

    alDeleteBuffers(1,&dig.wood1);
    alDeleteBuffers(1,&dig.wood2);
    alDeleteBuffers(1,&dig.wood3);
    alDeleteBuffers(1,&dig.wood4); 

    alDeleteBuffers(1,&liquid.heavySplash);
    alDeleteBuffers(1,&liquid.splash1);
    alDeleteBuffers(1,&liquid.splash2);

}

