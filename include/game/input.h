#pragma once 

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include "GLFW/glfw3.h"

#include "texture_library.h"
#include "player.h"
#include "menu.h"
#include "player.h"
#include "camera.h"
#include "crafting.h"
#include "crafting_table.h"
#include "shared_constants.h"

struct Rect {
    float x;
    float y;
    float width;
    float height;
};

bool isCursorInRect(float& cursorX,float& cursorY,Rect& rect);
void getCursorPosNDC(GLFWwindow* window,float& ndcX,float& ndcY);

void processInventoryInput(bool& leftPressed,bool& rightPressed,bool& wasLeftPressed,bool& wasRightPressed,
Inventory& inventory,TextureLibrary& textureLibrary,GLFWwindow* window,bool& doRender,
Menus& menuSystem,Player& player,Camera& camera,bool& dragging);


void processCraftingTableInput(bool& leftPressed,bool& rightPressed,bool& wasLeftPressed,bool& wasRightPressed,
Inventory& inventory,CraftingTable& craftingTable,TextureLibrary& textureLibrary,GLFWwindow* window,bool& doRender,
Menus& menuSystem,Player& player,Camera& camera,bool& dragging);


// get the selected cursor slot when taking inventory or inside the crafting the menu
Slot *getSelectedInventorySlotCursor(Inventory &inventory, float &cursorX, float &cursorY);
Slot *getSelectedCraftingSlotCursor(CraftingTable &crafting, Inventory& inventory,float &cursorX, float &cursorY);