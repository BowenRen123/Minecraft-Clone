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
};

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
};

const int INDEX_GRASS_DIG0 = 12;
const int INDEX_GRASS_DIG1 = 13;
const int INDEX_GRASS_DIG2 = 14;
const int INDEX_GRASS_DIG3 = 15;

const int INDEX_GRAVEL_DIG0 = 16;
const int INDEX_GRAVEL_DIG1 = 17;
const int INDEX_GRAVEL_DIG2 = 18;
const int INDEX_GRAVEL_DIG3 = 19;

const int INDEX_STONE_DIG0 = 20;
const int INDEX_STONE_DIG1 = 21;
const int INDEX_STONE_DIG2 = 22;
const int INDEX_STONE_DIG3 = 23;