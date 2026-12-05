#pragma once

#include "inventory.h"
#include "crafting_table.h"
#include "player.h"
#include "shared_constants.h"
#include "font.h"

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE

#endif

#include "GLFW/glfw3.h"

#include "texture_library.h"

struct Menus {
    Inventory inventory = {};
    CraftingTable craftingTable = {};

    int activeMenu = NO_MENU;
};

void initAllMenus(Menus& menu,bool init=true,float uvRatio=1.0);
void cleanupAllMenus(Menus& menus);
void drawCurrentMenu(Menus& menus,Player& player,int& guiShader,unsigned int& inventoryTexture,
int& modelShader,unsigned int& terrainAtlas,unsigned int& itemAtlas,Font& font,int& fontShader,
unsigned int& craftingMenuTex);

void toggleInventory(Menus& menus,GLFWwindow* window,bool& firstMouse,Player& player,TextureLibrary& textureLibrary,Camera& camera);
void toggleCraftingTable(Menus& menus,GLFWwindow* window,bool& firstMouse,Player& player,TextureLibrary& textureLibrary,Camera& camera);

void updateAllMenus(Menus& menus,float uvRatio);

void clearContainer(Player& player,Inventory* inventory,CraftingTable* craftingTable,TextureLibrary& textureLibrary,Camera& camera);
