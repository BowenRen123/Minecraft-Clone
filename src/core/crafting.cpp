#include "crafting.h"
#include "bits/stdc++.h"

#include "crafting_table.h"

std::unordered_map<std::array<int,9>,int,ArrayRecipeHash> craftingRecipes = {};
std::unordered_map<int,int> recipeOutputQuantities = {};

void addCraftingRecipe(std::array<int, 9> ingredients, int output, int quantity)
{
    craftingRecipes.insert({ingredients, output});
    recipeOutputQuantities.insert({output,quantity});
}

void loadCraftingSystem()
{
    std::array<int,9> ingredients;

    // wooden planks recipe
    for (int i = 0;i < CRAFTING_TABLE_CRAFTING_SLOTS;i++) {
        // set all slots as empty 
        std::fill(ingredients.begin(),ingredients.end(),BLOCK_AIR);

        ingredients[i] = BLOCK_OAK_LOG;

        addCraftingRecipe(ingredients,BLOCK_OAK_PLANKS,4);
    }


    // crafting table recipes
    for (int row = 0;row < 2;row++) {
        for (int column = 0;column < 2;column++) {
            int index = row * 3 + column;

            std::fill(ingredients.begin(),ingredients.end(),BLOCK_AIR);
            
            // get indices of the quadrant around the current index
            int topLeftIndex = index;
            int topRightIndex = index + 1;
            int bottomLeftIndex = index + 3;
            int bottomRightIndex = index + 4;

            ingredients[topLeftIndex] = BLOCK_OAK_PLANKS;
            ingredients[topRightIndex] = BLOCK_OAK_PLANKS;
            ingredients[bottomLeftIndex] = BLOCK_OAK_PLANKS;
            ingredients[bottomRightIndex] = BLOCK_OAK_PLANKS;

            addCraftingRecipe(ingredients,BLOCK_CRAFTING_TABLE);
        }
    }

    // printf("crafting table menus \n");
    // for (const auto& [array,output]:craftingRecipes) {
    //     printf("This row equates to %d \n",output);
    //     printWorkingGrid(array);
    // }
    // printf("end here\n\n\n");

}   

std::array<int,9> getInventoryCraftingGrid(Inventory* inventory) {
    std::array<int,9> ingredients;

    std::fill(ingredients.begin(),ingredients.end(),BLOCK_AIR);

    if (inventory == NULL) return ingredients;

    Slot* craftingSlots = inventory->crafting;

    int topLeft = craftingSlots[2].itemID;
    int topRight = craftingSlots[3].itemID;
    int bottomLeft = craftingSlots[0].itemID;
    int bottomRight = craftingSlots[1].itemID;

    ingredients[0] = topLeft;
    ingredients[1] = topRight;
    ingredients[3] = bottomLeft;
    ingredients[4] = bottomRight;

    return ingredients;
}

std::array<int,9> getCraftingTableCraftingGrid(CraftingTable* craftingTable) {
 
    Slot* craftingSlots = craftingTable->crafting;

    int topLeft = craftingSlots[6].itemID;
    int topMiddle = craftingSlots[7].itemID;
    int topRight = craftingSlots[8].itemID;

    int middleLeft = craftingSlots[3].itemID;
    int center = craftingSlots[4].itemID;
    int middleRight = craftingSlots[5].itemID;

    int bottomLeft = craftingSlots[0].itemID;
    int bottomMiddle = craftingSlots[1].itemID;
    int bottomRight = craftingSlots[2].itemID;
 
    std::array<int,9> ingredients = {topLeft,topMiddle,topRight,
                                    middleLeft,center,middleRight,
                                    bottomLeft,bottomMiddle,bottomRight};

    return ingredients;
}

void printWorkingGrid(const std::array<int,9>& craftingGrid) {

    int counter = 0;
    printf("[\n");
    for (const int& itemID:craftingGrid) {
        if (counter % 3 == 0 && counter > 0) printf("\n");

        if (counter == CRAFTING_TABLE_CRAFTING_SLOTS - 1) {
            printf("%d",itemID);
        } else {
            printf("%d,",itemID);
        }

        counter++;
    }
    printf("\n]\n\n");

}

int getFirstMatchingRecipe(std::array<int,9>& craftingGrid, bool &isBlock, int &itemsProduced, int &smallest)
{
    isBlock = false;
    itemsProduced = 0;
    smallest = 1;
 

    auto it = craftingRecipes.find(craftingGrid);

    if (it != craftingRecipes.end()) {
        int& output = it->second;
        itemsProduced = recipeOutputQuantities.at(output); 
        isBlock = isDroppedItemBlock(output);

        
        return output;
    }
    
    // no matching recipe so return block air
    return BLOCK_AIR;
}

void shutdownCraftingSystem()
{
    craftingRecipes.clear();
    recipeOutputQuantities.clear();
}

void updateCraftingTableOutputSlot(CraftingTable &craftingTable, unsigned int &terrain, unsigned int &items)
{ 

    Slot &output = craftingTable.output;

    if (output.itemID != BLOCK_AIR)
    {
        output.itemID = BLOCK_AIR;
        output.quantity = 0;
        output.block = {};
        output.item = {};
    }

    bool isBlock = false;
    int itemsProduced = 0;
    int smallest = 0;

    std::array<int,9> grid = getCraftingTableCraftingGrid(&craftingTable);

    int result = getFirstMatchingRecipe(grid, isBlock, itemsProduced, smallest);

    if (result != BLOCK_AIR)
    {
        output.itemID = result;
        output.isBlock = isBlock;

        if (isBlock)
        {
            output.block = createBlockEx(terrain, result);
        }
        else
        {
            output.item = createItemEx(items, result);
        }

        output.empty = false;
        output.quantity = itemsProduced;
        output.stackQuantity = getItemStackSize(result);
    }
}

// update crafting output slot in inventory
void updateInventoryOutputSlot(Inventory &inventory, unsigned int &terrain, unsigned int &items)
{
    Slot &output = inventory.output;

    if (output.itemID != BLOCK_AIR)
    {
        output.itemID = BLOCK_AIR;
        output.quantity = 0;
        output.block = {};
        output.item = {};
    }

    bool isBlock = false;
    int itemsProduced = 0;
    int smallest = 0;

    std::array<int,9> grid = getInventoryCraftingGrid(&inventory);

    int result = getFirstMatchingRecipe(grid, isBlock, itemsProduced, smallest);

    if (result != BLOCK_AIR)
    {
        output.itemID = result;
        output.isBlock = isBlock;

        if (isBlock)
        {
            output.block = createBlockEx(terrain, result);
        }
        else
        {
            output.item = createItemEx(items, result);
        }

        output.empty = false;
        output.quantity = itemsProduced;
        output.stackQuantity = getItemStackSize(result);
    }
}
