#pragma once

#include "vector"
#include "unordered_map"

#include "inventory.h"
#include "crafting_table.h"

#include "shared_constants.h"

struct ArrayRecipeHash {
    size_t operator()(const std::array<int,9>& recipe) const {
        size_t seed = 0;

        for (int ingredient:recipe) {
            seed ^= std::hash<int>{}(ingredient)
                + 0x9e3379b9 + (seed << 6) + (seed >> 2);
        }

        return seed;
    }
};

std::array<int,9> getInventoryCraftingGrid(Inventory* inventory);
std::array<int,9> getCraftingTableCraftingGrid(CraftingTable* craftingTable);

void addCraftingRecipe(std::array<int,9> ingredients
    ,int output,int quantity=1);

void loadCraftingSystem();

int getFirstMatchingRecipe(std::array<int,9>& craftingGrid, bool &isBlock, int &itemsProduced, int &smallest);

void shutdownCraftingSystem();

void updateInventoryOutputSlot(Inventory &inventory, unsigned int &terrain, unsigned int &items);
void updateCraftingTableOutputSlot(CraftingTable &craftingTable, unsigned int &terrain, unsigned int &items);

void printWorkingGrid(const std::array<int,9>& craftingGrid);