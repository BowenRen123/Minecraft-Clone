#pragma once

#include "glad/glad.h"

struct TextureLibrary {
    unsigned int terrain = 0;

    // gui
    unsigned int icons = 0;
    unsigned int items = 0;
    unsigned int inventory = 0;
    unsigned int container = 0;
    unsigned int crafting = 0;
    unsigned int gui = 0;

    // font
    unsigned int font = 0;
};

TextureLibrary initTextureLibrary();
void cleanupTextureLibrary(TextureLibrary& textureLibrary);