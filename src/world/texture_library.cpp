#include "texture_library.h"
#include "block.h"

// terrain
char *terrain_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/terrain.png";

// gui
char *icons_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/gui/icons.png"; // player hud icons (health,armour,oxygen level)
char *items_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/gui/items.png"; // (tools,weapons,armour + food)
char *inventory_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/gui/inventory.png"; 
char *container_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/gui/container.png";  // chest ui
char *crafting_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/gui/crafting.png";  // crafting table ui
char* gui_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/gui/gui.png"; // player hotbars for hud
char* font_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/font.png";

TextureLibrary initTextureLibrary() {
    TextureLibrary textureLibrary = {};

    // terrain
    int terrain = loadTexture(terrain_tex);

    // gui
    int icons = loadTexture(icons_tex);
    int items = loadTexture(items_tex);
    int inventory = loadTexture(inventory_tex);
    int container = loadTexture(container_tex);
    int crafting = loadTexture(crafting_tex);
    int gui = loadTexture(gui_tex);

    // font
    int font = loadTexture(font_tex);

    // terrain
    textureLibrary.terrain = terrain;

    // gui
    textureLibrary.icons = icons;
    textureLibrary.items = items;
    textureLibrary.inventory = inventory;
    textureLibrary.container = container;
    textureLibrary.crafting = crafting;
    textureLibrary.gui = gui;
    textureLibrary.font = font;

    return textureLibrary;
}

void cleanupTextureLibrary(TextureLibrary& textureLibrary) {
    // terrain
    glDeleteTextures(1,&textureLibrary.terrain);

    // gui
    glDeleteTextures(1,&textureLibrary.icons);
    glDeleteTextures(1,&textureLibrary.items);
    glDeleteTextures(1,&textureLibrary.inventory);
    glDeleteTextures(1,&textureLibrary.container);
    glDeleteTextures(1,&textureLibrary.crafting);
    glDeleteTextures(1,&textureLibrary.gui);

    // font
    glDeleteTextures(1,&textureLibrary.font);
}