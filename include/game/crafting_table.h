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

#include "inventory.h"

const int CRAFTING_TABLE_CRAFTING_SLOTS = 9;
 
// player craftingtable menu and storage
struct CraftingTable {
    unsigned int vao = 0;
    unsigned int vboPos = 0;
    unsigned int vboTex = 0;
    unsigned int ebo = 0;

    std::vector<glm::vec2> vertices = {};
    std::vector<unsigned int> indices = {};
    std::vector<glm::vec2> texCoords = {};

    float width = 0.0f;
    float height = 0.0f;
 
    // dragged slot data
    Slot dragged; 
    // dragged slot NDC
    glm::vec3 dragPosition = glm::vec3(0.0f,0.0f,0.5f);

    // 9 crafting table slots
    Slot crafting[CRAFTING_TABLE_CRAFTING_SLOTS];
    Slot output; // output for crafting

    bool loaded = false;
};

void initCraftingTable(CraftingTable& craftingtable,bool init=true,float uiRatio = 1.0);
void showCraftingTable(CraftingTable& craftingtable,Inventory& inventory,unsigned int& craftingMenuTex,unsigned int& terrainTex,unsigned int& itemTex,int& guiShader,int& modelShader,Font& font,int& fontShader);
void destroyCraftingTable(CraftingTable& craftingtable);

// clear all craftingtable slots
void clearCraftingTable(CraftingTable &craftingtable);
void clearCraftingTableSlot(Slot& slot);

void fillSlotsBlock(CraftingTable &craftingTable, int blockID, int quantity,
int textureAtlas);
void fillSlotsItem(CraftingTable &craftingTable, int itemID, int quantity,
int itemAtlas); 
