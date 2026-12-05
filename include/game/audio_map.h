#pragma once

// for stepping 
struct StepAudio {
    unsigned int grass1 = 0;
    unsigned int grass2 = 0;
    unsigned int grass3 = 0;
    unsigned int grass4 = 0;
    unsigned int grass5 = 0;
    unsigned int grass6 = 0;

    unsigned int stone1 = 0;
    unsigned int stone2 = 0;
    unsigned int stone3 = 0;
    unsigned int stone4 = 0;
    unsigned int stone5 = 0;
    unsigned int stone6 = 0;   
    
    unsigned int wood1 = 0;
    unsigned int wood2 = 0;
    unsigned int wood3 = 0;
    unsigned int wood4 = 0;
    unsigned int wood5 = 0;
    unsigned int wood6 = 0;   
};

const int INDEX_SILENCE = -1;

const int INDEX_GRASS_STEP0 = 0;
const int INDEX_GRASS_STEP1 = 1;
const int INDEX_GRASS_STEP2 = 2;
const int INDEX_GRASS_STEP3 = 3;
const int INDEX_GRASS_STEP4 = 4;
const int INDEX_GRASS_STEP5 = 5;

const int INDEX_STONE_STEP0 = 6;
const int INDEX_STONE_STEP1 = 7;
const int INDEX_STONE_STEP2 = 8;
const int INDEX_STONE_STEP3 = 9;
const int INDEX_STONE_STEP4 = 10;
const int INDEX_STONE_STEP5 = 11;


const int INDEX_WOOD_STEP0 = 12;
const int INDEX_WOOD_STEP1 = 13;
const int INDEX_WOOD_STEP2 = 14;
const int INDEX_WOOD_STEP3 = 15;
const int INDEX_WOOD_STEP4 = 16;
const int INDEX_WOOD_STEP5 = 17;


// audio for digging
struct DigAudio {
    
    unsigned int grass1 = 0;
    unsigned int grass2 = 0;
    unsigned int grass3 = 0;
    unsigned int grass4 = 0;

    unsigned int gravel1 = 0;
    unsigned int gravel2 = 0;
    unsigned int gravel3 = 0;
    unsigned int gravel4 = 0;

    unsigned int stone1 = 0;
    unsigned int stone2 = 0;
    unsigned int stone3 = 0;
    unsigned int stone4 = 0;  

    unsigned int wood1 = 0;
    unsigned int wood2 = 0;
    unsigned int wood3 = 0;
    unsigned int wood4 = 0;
};

const int INDEX_GRASS_DIG0 = 18;
const int INDEX_GRASS_DIG1 = 19;
const int INDEX_GRASS_DIG2 = 20;
const int INDEX_GRASS_DIG3 = 21;

const int INDEX_GRAVEL_DIG0 = 22;
const int INDEX_GRAVEL_DIG1 = 23;
const int INDEX_GRAVEL_DIG2 = 24;
const int INDEX_GRAVEL_DIG3 = 25;

const int INDEX_STONE_DIG0 = 26;
const int INDEX_STONE_DIG1 = 27;
const int INDEX_STONE_DIG2 = 28;
const int INDEX_STONE_DIG3 = 29;

const int INDEX_WOOD_DIG0 = 30;
const int INDEX_WOOD_DIG1 = 31;
const int INDEX_WOOD_DIG2 = 32;
const int INDEX_WOOD_DIG3 = 33;

// audio for swimming and flowing liquids (lava,water)

struct LiquidAudio {
    unsigned int splash1 = 0;
    unsigned int splash2 = 0;
    unsigned int heavySplash = 0;
};

const int INDEX_SPLASH0 = 34;
const int INDEX_SPLASH1 = 35;
const int INDEX_HEAVY_SPLASH = 36;