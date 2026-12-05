
#include "menu.h"
#include "player.h"
#include "shared_constants.h"

// initailise all game menus (inventory, crafting system, start menu and loading screen)
void initAllMenus(Menus& menus,bool init,float uvRatio) {
    initInventory(menus.inventory,init,uvRatio);
    initCraftingTable(menus.craftingTable,init,uvRatio);
}

void updateAllMenus(Menus& menus,float uvRatio) {
    initAllMenus(menus,false,uvRatio);
}

void drawCurrentMenu(Menus& menus,Player& player,int& guiShader,unsigned int& inventoryTexture,
int& modelShader,unsigned int& terrainAtlas,unsigned int& itemAtlas,Font& font,int& fontShader,
unsigned int& craftingMenuTex) {
    
    Inventory& inventory = menus.inventory;
    CraftingTable& table = menus.craftingTable;
    int& activeMenu = menus.activeMenu;

    if (activeMenu == INVENTORY_MENU) {
        showInventory(inventory,inventoryTexture,terrainAtlas,itemAtlas,guiShader,modelShader,font,fontShader);
    } else if (activeMenu == CRAFTING_MENU) {
        showCraftingTable(table,inventory,craftingMenuTex,terrainAtlas,itemAtlas,guiShader,modelShader,
        font,fontShader);   
    }
}

void cleanupAllMenus(Menus& menus) {
    destroyInventory(menus.inventory);
    destroyCraftingTable(menus.craftingTable);
}

void clearContainer(Player& player,Inventory* inventory,CraftingTable* craftingTable,
TextureLibrary& textureLibrary,Camera& camera) {

    unsigned int& itemAtlas = textureLibrary.items;
    unsigned int& terrainAtlas = textureLibrary.terrain;

    if (inventory != NULL) {
        
        
        for (const auto& slot:inventory->crafting) {
            
            int& itemID = (int&) slot.itemID;
            Block& block = (Block&) slot.block;
            Item& item = (Item&) slot.item;

            bool& isBlock = (bool&) slot.isBlock;
            int& quantity = (int&) slot.quantity;

            if (!pickupItem(player,itemID,block,item,isBlock,terrainAtlas,itemAtlas,camera,quantity)) {
                spawnDroppedItem(player.position,itemID,terrainAtlas,itemAtlas,false);
            }             
        }

        clearInventory(*inventory,true);
    }

    if (craftingTable != NULL) {


        for (const auto& slot:craftingTable->crafting) {
            
            int& itemID = (int&) slot.itemID;
            Block& block = (Block&) slot.block;
            Item& item = (Item&) slot.item;

            bool& isBlock = (bool&) slot.isBlock;
            int& quantity = (int&) slot.quantity;

            if (!pickupItem(player,itemID,block,item,isBlock,terrainAtlas,itemAtlas,camera,quantity)) {
                spawnDroppedItem(player.position,itemID,terrainAtlas,itemAtlas,false);
            }             
        }

        clearCraftingTable(*craftingTable);
    }
}

void toggleInventory(Menus& menus,GLFWwindow* window,bool& firstMouse,Player& player,
TextureLibrary& textureLibrary,Camera& camera) {
    if (window == NULL) return;

    int& activeMenu = menus.activeMenu;

    if (activeMenu == NO_MENU) {
        glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_NORMAL);
        activeMenu = INVENTORY_MENU;
    } else if (activeMenu == INVENTORY_MENU) {
        clearContainer(player,player.inventory,NULL,textureLibrary,camera);
        glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);
        activeMenu = NO_MENU;
        firstMouse = true;
    }

}   

void toggleCraftingTable(Menus& menus,GLFWwindow* window,bool& firstMouse,
Player& player,TextureLibrary& textureLibrary,Camera& camera) {
    if (window == NULL) return;

    int& activeMenu = menus.activeMenu;
    
    if (activeMenu == NO_MENU) {
        glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_NORMAL);
        activeMenu = CRAFTING_MENU;
    } else if (activeMenu == CRAFTING_MENU) {
        clearContainer(player,NULL,&menus.craftingTable,textureLibrary,camera);
        glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);
        activeMenu = NO_MENU;
        firstMouse = true;
    }

}   

