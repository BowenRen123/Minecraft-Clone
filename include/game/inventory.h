#pragma once

#include "glad/glad.h"
#include "glm/glm.hpp"

#include <vector>

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include "GLFW/glfw3.h"

#include "block.h"
#include "item.h"
#include "font.h"

struct Slot {
    int itemID = BLOCK_AIR; // ID of the item
    int quantity = 0; // number of this items in the slot
    int stackQuantity = 0; // maximum quantity a stack can have

    bool isBlock = false;
    bool empty = true;

    Block block = {};
    Item item = {};

    int ID = 0; // ID of the slot 

};

const int MAIN_SLOTS = 27;
const int HOTBAR_SLOTS = 9;
const int ARMOUR_SLOTS = 4;
const int INVENTORY_CRAFTING_SLOTS = 4;

// player inventory menu and storage
struct Inventory {
    unsigned int vao = 0;
    unsigned int vboPos = 0;
    unsigned int vboTex = 0;
    unsigned int ebo = 0;

    std::vector<glm::vec2> vertices = {};
    std::vector<unsigned int> indices = {};
    std::vector<glm::vec2> texCoords = {};

    float width = 0.0f;
    float height = 0.0f;

    // inventory slots
    Slot main[MAIN_SLOTS];
    Slot hotbar[HOTBAR_SLOTS];
    Slot armor[ARMOUR_SLOTS];

    Slot crafting[INVENTORY_CRAFTING_SLOTS];
    Slot output; // output for crafting

    // dragged slot data
    Slot dragged; 
    // dragged slot NDC
    glm::vec3 dragPosition = glm::vec3(0.0f,0.0f,0.5f);

    bool loaded = false;
};

void initInventory(Inventory& inventory,bool init=true,float uiRatio = 1.0);
void showInventory(Inventory& inventory,unsigned int& inventoryTex,unsigned int& terrainTex,unsigned int& itemTex,int& guiShader,int& modelShader,Font& font,int& fontShader);

void drawInventoryItems(Inventory &inventory, unsigned int &inventoryTex,
                   unsigned int &terrainTex, unsigned int &itemTex, int &guiShader, int &modelShader,
                   Font &font, int &fontShader,bool discardTop=false); 
void destroyInventory(Inventory& inventory);

void fillSlotsBlock(Inventory &inventory, int blockID, int quantity,
int textureAtlas);
void fillSlotsItem(Inventory& inventory, int itemID, int quantity,
int itemAtlas); 

// copy data of one slot to another slot
void copyInventorySlot(Slot* destination,Slot* source);
void swapInventorySlot(Slot* a,Slot* b);

// look for existing stack of the item that has room
Slot* findExistingStack(Inventory& inventory,int& id,int n=1);
// get the nth order free slot where the first free slot is given as n = 1
Slot* getNextFreeSlot(Inventory& inventory,int n=1);

// clear all inventory slots
void clearInventory(Inventory &inventory,bool discardHotbarAndStorage=false);
void clearInventorySlot(Slot& slot);
 