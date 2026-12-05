#include "input.h"

bool isCursorInRect(float &cursorX, float &cursorY, Rect &rect)
{

    return (cursorX > rect.x && cursorX < rect.x + rect.width) &&
           (cursorY > rect.y && cursorY < rect.y + rect.height);
}

void getCursorPosNDC(GLFWwindow *window, float &ndcX, float &ndcY)
{
    if (window == NULL)
        return;

    double xPos = 0.0f;
    double yPos = 0.0f;

    glfwGetCursorPos(window, &xPos, &yPos);

    int width = 0.0f;
    int height = 0.0f;

    glfwGetWindowSize(window, &width, &height);

    // convert mouse position to ndc position
    if (width != 0 && height != 0)
    {
        ndcX = 2 * (xPos / (float)width) - 1;
        ndcY = 1 - 2 * (yPos / (float)height);
    }
}

void processInventoryInput(bool &leftPressed, bool &rightPressed, bool &wasLeftPressed, bool &wasRightPressed,
                           Inventory &inventory, TextureLibrary &textureLibrary, GLFWwindow *window, bool &doRender,
                           Menus &menuSystem, Player &player, Camera &camera, bool &dragging)
{

    float aspect = ASPECT_RATIO;

    // left mouse button -> break block

    // mouse clicked so begin dragging
    if (leftPressed && !wasLeftPressed && menuSystem.activeMenu == INVENTORY_MENU && !dragging)
    {
        // cursor ndc positions
        float ndcX = 1.0f;
        float ndcY = 1.0f;

        getCursorPosNDC(window, ndcX, ndcY);

        Slot *slot = getSelectedInventorySlotCursor(inventory, ndcX, ndcY);

        if (slot != NULL && !slot->empty && slot->quantity > 0)
        {
            Slot &clickedSlot = *slot;

            // copy selected data into dragging slot
            Slot &draggingSlot = inventory.dragged;
            copyInventorySlot(&draggingSlot, &clickedSlot);

            // output slot clicked

            if (slot->ID == MAXIMUM_INVENTORY_SLOT_ID)
            {
                bool isBlock = false;
                int itemsProduced = 0;
                int smallestDeduction = 0;
                std::array<int, 9> grid = getInventoryCraftingGrid(&inventory);
                int result = getFirstMatchingRecipe(grid, isBlock, itemsProduced, smallestDeduction);

                Slot &output = clickedSlot;

                // deduct items from crafting grid
                if (result != BLOCK_AIR)
                {

                    for (auto &craftingSlot : inventory.crafting)
                    {

                        if (craftingSlot.empty || craftingSlot.quantity == 0)
                            continue;

                        craftingSlot.quantity -= smallestDeduction;

                        if (craftingSlot.quantity <= 0)
                        {
                            craftingSlot.quantity = 0;
                            craftingSlot.empty = true;
                            craftingSlot.block = {};
                            craftingSlot.item = {};
                            craftingSlot.itemID = BLOCK_AIR;
                        }
                    }
                }

                updateInventoryOutputSlot(inventory, textureLibrary.terrain, textureLibrary.items);
            }

            if (slot != NULL && slot->ID != MAXIMUM_INVENTORY_SLOT_ID)
            {
                // make it renderable by setting its quantity and empty
                clickedSlot.quantity = 0;
                clickedSlot.empty = true;
                clickedSlot.block = {};
                clickedSlot.item = {};
                clickedSlot.isBlock = 0;
                clickedSlot.itemID = BLOCK_AIR;
            }

            // place the dragging at the cursor
            inventory.dragPosition.x = ndcX * aspect;
            inventory.dragPosition.y = ndcY;

            dragging = true;
            doRender = true;

            // compute crafting recipe
            if (slot->ID >= 36 && slot->ID <= 39)
            {

                updateInventoryOutputSlot(inventory, textureLibrary.terrain, textureLibrary.items);
                doRender = true;
            }
        }
    }

    // mouse released so cancel item dragging in inventory
    if (((!leftPressed && wasLeftPressed) || (!rightPressed && wasRightPressed)) &&
        menuSystem.activeMenu == INVENTORY_MENU && dragging)
    {

        float ndcX = 1.0f;
        float ndcY = 1.0f;

        getCursorPosNDC(window, ndcX, ndcY);

        Slot *slot = getSelectedInventorySlotCursor(inventory, ndcX, ndcY);

        // prevent items from being placed in the crafting output slot

        Slot &draggingSlot = inventory.dragged;
        Slot &output = inventory.output;

        // prevent playing from placing items in the crafting grid output
        if (slot != NULL)
        {
            bool readOnly = false;

            if (slot->ID == MAXIMUM_INVENTORY_SLOT_ID && draggingSlot.quantity > 0 && !draggingSlot.empty)
            {

                bool isBlock = false;
                int itemsProduced = 0;
                int smallestDeduction = 0;
                std::array<int, 9> grid = getInventoryCraftingGrid(&inventory);
                int result = getFirstMatchingRecipe(grid, isBlock, itemsProduced, smallestDeduction);

                int freeSpace = std::max(draggingSlot.stackQuantity - draggingSlot.quantity, 0);

                // deduct items from crafting grid
                if (result != BLOCK_AIR && freeSpace >= itemsProduced)
                {

                    for (auto &craftingSlot : inventory.crafting)
                    {

                        if (craftingSlot.empty || craftingSlot.quantity == 0)
                            continue;

                        craftingSlot.quantity -= smallestDeduction;

                        if (craftingSlot.quantity <= 0)
                        {
                            craftingSlot.quantity = 0;
                            craftingSlot.empty = true;
                            craftingSlot.block = {};
                            craftingSlot.item = {};
                            craftingSlot.itemID = BLOCK_AIR;
                        }
                    }
                }

                updateInventoryOutputSlot(inventory, textureLibrary.terrain, textureLibrary.items);

                if (freeSpace >= itemsProduced)
                {
                    draggingSlot.quantity += itemsProduced;
                }

                readOnly = true;
            }

            if (slot->quantity > 0 && slot->itemID == draggingSlot.itemID && !readOnly)
            {

                int stackLimit = getItemStackSize(slot->itemID);
                int remaining = std::max(stackLimit - slot->quantity, 0);
                int itemsRemoved = std::min(draggingSlot.quantity, remaining);

                if (itemsRemoved > 0)
                {
                    slot->quantity += itemsRemoved;
                    slot->empty = false;
                    slot->stackQuantity = stackLimit;
                    draggingSlot.quantity -= itemsRemoved;
                }

                if (draggingSlot.quantity <= 0)
                {
                    draggingSlot.empty = true;
                    draggingSlot.isBlock = 0;
                    draggingSlot.block = {};
                    draggingSlot.item = {};
                    draggingSlot.stackQuantity = 0;
                    draggingSlot.quantity = 0;
                    draggingSlot.itemID = BLOCK_AIR;
                }
            }
            else
            {
                if (!readOnly)
                {
                    swapInventorySlot(slot, &draggingSlot);
                }
            }

            // compute crafting recipe
            if (slot->ID >= 36 && slot->ID <= 39 && !readOnly)
            {
                updateInventoryOutputSlot(inventory, textureLibrary.terrain, textureLibrary.items);
                doRender = true;
            }
        }
        else
        {
            if (slot == NULL && pickupItem(player, draggingSlot.itemID, draggingSlot.block, draggingSlot.item, draggingSlot.isBlock,
                                           textureLibrary.terrain, textureLibrary.items, camera, draggingSlot.quantity))
            {

                draggingSlot.empty = true;
                draggingSlot.quantity = 0;
                draggingSlot.block = {};
                draggingSlot.item = {};
                draggingSlot.itemID = BLOCK_AIR;
            }
        }

        if (draggingSlot.quantity == 0)
        {
            dragging = false;
        }

        doRender = true;
    }

    if (dragging)
    {
        float ndcX = 1.0f;
        float ndcY = 1.0f;

        getCursorPosNDC(window, ndcX, ndcY);

        inventory.dragPosition.x = ndcX * aspect;
        inventory.dragPosition.y = ndcY;
    }

    // printf("dragging = %s \n",dragging?"true":"false");

    // right click pressed whilst dragging so split give one item to the selected slot

    if (rightPressed && !wasRightPressed && menuSystem.activeMenu == INVENTORY_MENU && dragging)
    {
        // add one item to the slot up to the stack limit

        float cursorX = 1.0f, cursorY = 1.0f;
        getCursorPosNDC(window, cursorX, cursorY);

        Slot *ptr = getSelectedInventorySlotCursor(inventory, cursorX, cursorY);

        // we've actually hit a slot
        if (ptr != NULL)
        {

            // get dragged slot and clicked slot
            Slot &dragged = inventory.dragged;
            Slot &slot = *ptr;

            int stackLimit = getItemStackSize(dragged.itemID);
            int remaining = std::max(stackLimit - slot.quantity, 0);

            // we need item stack to have atleast 1 free quantity
            // and for slots to match in terms of id when non empty
            if (dragged.quantity >= 1)
            {
                if (slot.empty || slot.quantity == 0)
                {
                    copyInventorySlot(&slot, &dragged);
                    slot.quantity = 1;
                    slot.stackQuantity = stackLimit;
                    slot.empty = false;
                    dragged.quantity--;
                    doRender = true;
                }
                else if (slot.itemID == dragged.itemID && remaining > 0)
                {
                    dragged.quantity--;
                    slot.quantity++;
                    doRender = true;
                }

                if (dragged.quantity <= 0)
                {
                    dragged.quantity = 0;
                    dragged.empty = true;
                    dragged.block = {};
                    dragged.item = {};
                    dragged.isBlock = 0;
                    dragged.stackQuantity = 0;
                    dragged.itemID = BLOCK_AIR;
                }
            }
        }
    }

    // right click pressed whilst dragging so pickup half the stack of the selected slot
    if (rightPressed && !wasRightPressed && menuSystem.activeMenu == INVENTORY_MENU && !dragging)
    {

        float cursorX = 1.0f, cursorY = 1.0f;
        getCursorPosNDC(window, cursorX, cursorY);

        Slot *ptr = getSelectedInventorySlotCursor(inventory, cursorX, cursorY);

        if (ptr != NULL)
        {
            Slot &slot = *ptr;
            Slot &dragged = inventory.dragged;
            int pickedUp = ceil(ptr->quantity / 2.0f);
            int remaining = slot.quantity - pickedUp;

            if (slot.quantity > 0 && !slot.empty)
            {
                copyInventorySlot(&dragged, &slot);

                slot.quantity = remaining;
                dragged.quantity = pickedUp;
                dragging = true;
                doRender = true;
            }
        }
    }
}

void processCraftingTableInput(bool &leftPressed, bool &rightPressed, bool &wasLeftPressed, bool &wasRightPressed,
                               Inventory &inventory, CraftingTable &craftingTable, TextureLibrary &textureLibrary, GLFWwindow *window, bool &doRender,
                               Menus &menuSystem, Player &player, Camera &camera, bool &dragging)
{

    float aspect = ASPECT_RATIO;

    // left mouse button -> break block

    // mouse clicked so begin dragging
    if (leftPressed && !wasLeftPressed && menuSystem.activeMenu == CRAFTING_MENU && !dragging)
    {

        // cursor ndc positions
        float ndcX = 1.0f;
        float ndcY = 1.0f;

        getCursorPosNDC(window, ndcX, ndcY);

        Slot *slot = getSelectedCraftingSlotCursor(craftingTable, inventory, ndcX, ndcY);

        if (slot != NULL && !slot->empty && slot->quantity > 0)
        {

            Slot &clickedSlot = *slot;

            // copy selected data into dragging slot
            Slot &draggingSlot = craftingTable.dragged;
            copyInventorySlot(&draggingSlot, &clickedSlot);

            // output slot clicked
            if (slot->ID == MAXIMUM_INVENTORY_SLOT_ID + 10)
            {

                bool isBlock = false;
                int itemsProduced = 0;
                int smallestDeduction = 0;

                std::array<int, 9> grid = getCraftingTableCraftingGrid(&craftingTable);

                int result = getFirstMatchingRecipe(grid, isBlock, itemsProduced, smallestDeduction);

                if (result != BLOCK_AIR)
                {

                    for (auto &craftingSlot : craftingTable.crafting)
                    {

                        if (craftingSlot.empty || craftingSlot.quantity == 0)
                            continue;

                        craftingSlot.quantity -= smallestDeduction;

                        if (craftingSlot.quantity <= 0)
                        {
                            craftingSlot.quantity = 0;
                            craftingSlot.empty = true;
                            craftingSlot.block = {};
                            craftingSlot.item = {};
                            craftingSlot.itemID = BLOCK_AIR;
                        }
                    }
                }

                updateCraftingTableOutputSlot(craftingTable, textureLibrary.terrain, textureLibrary.items);
            }

            // clear output slot
            if (slot != NULL && slot->ID != MAXIMUM_INVENTORY_SLOT_ID + 10)
            {
                // make it renderable by setting its quantity and empty
                clickedSlot.quantity = 0;
                clickedSlot.empty = true;
                clickedSlot.block = {};
                clickedSlot.item = {};
                clickedSlot.isBlock = 0;
                clickedSlot.itemID = BLOCK_AIR;
            }

            // place the dragging at the cursor
            craftingTable.dragPosition.x = ndcX * aspect;
            craftingTable.dragPosition.y = ndcY;

            dragging = true;
            doRender = true;

            // compute crafting recipe
            if (slot->ID >= MAXIMUM_INVENTORY_SLOT_ID + 1 && slot->ID <= MAXIMUM_INVENTORY_SLOT_ID + 9)
            {
                updateCraftingTableOutputSlot(craftingTable, textureLibrary.terrain, textureLibrary.items);
                doRender = true;
            }
        }
    }

    // mouse released so cancel item dragging in crafting table
    if (((!leftPressed && wasLeftPressed) || (!rightPressed && wasRightPressed)) &&
        menuSystem.activeMenu == CRAFTING_MENU && dragging)
    {

        float ndcX = 1.0f;
        float ndcY = 1.0f;

        getCursorPosNDC(window, ndcX, ndcY);

        Slot *slot = getSelectedCraftingSlotCursor(craftingTable, inventory, ndcX, ndcY);

        // prevent items from being placed in the crafting output slot

        Slot &draggingSlot = craftingTable.dragged;
        Slot &output = craftingTable.output;

        // prevent playing from placing items in the crafting grid output
        if (slot != NULL)
        {

            bool readOnly = false;

            if (slot->ID == MAXIMUM_INVENTORY_SLOT_ID + 10 && draggingSlot.quantity > 0 && !draggingSlot.empty)
            {

                bool isBlock = false;
                int itemsProduced = 0;
                int smallestDeduction = 0;
                std::array<int, 9> grid = getCraftingTableCraftingGrid(&craftingTable);
                int result = getFirstMatchingRecipe(grid, isBlock, itemsProduced, smallestDeduction);

                int freeSpace = std::max(draggingSlot.stackQuantity - draggingSlot.quantity, 0);

                // deduct items from crafting grid
                if (result != BLOCK_AIR && freeSpace >= itemsProduced)
                {

                    for (auto &craftingSlot : craftingTable.crafting)
                    {

                        if (craftingSlot.empty || craftingSlot.quantity == 0)
                            continue;

                        craftingSlot.quantity -= smallestDeduction;

                        if (craftingSlot.quantity <= 0)
                        {
                            craftingSlot.quantity = 0;
                            craftingSlot.empty = true;
                            craftingSlot.block = {};
                            craftingSlot.item = {};
                            craftingSlot.itemID = BLOCK_AIR;
                        }
                    }
                }

                updateCraftingTableOutputSlot(craftingTable, textureLibrary.terrain, textureLibrary.items);

                if (freeSpace >= itemsProduced)
                {
                    draggingSlot.quantity += itemsProduced;
                }

                readOnly = true;
            }

            if (slot->quantity > 0 && slot->itemID == draggingSlot.itemID && !readOnly)
            {

                int stackLimit = getItemStackSize(slot->itemID);
                int remaining = std::max(stackLimit - slot->quantity, 0);
                int itemsRemoved = std::min(draggingSlot.quantity, remaining);

                if (itemsRemoved > 0)
                {
                    slot->quantity += itemsRemoved;
                    slot->empty = false;
                    slot->stackQuantity = stackLimit;
                    draggingSlot.quantity -= itemsRemoved;
                }

                if (draggingSlot.quantity <= 0)
                {
                    draggingSlot.empty = true;
                    draggingSlot.isBlock = 0;
                    draggingSlot.block = {};
                    draggingSlot.item = {};
                    draggingSlot.stackQuantity = 0;
                    draggingSlot.quantity = 0;
                    draggingSlot.itemID = BLOCK_AIR;
                }
            }
            else
            {
                if (!readOnly) {
                    swapInventorySlot(slot, &draggingSlot);
                }
            }

            // compute crafting recipe
            if (slot->ID >= MAXIMUM_INVENTORY_SLOT_ID + 1 && slot->ID <= MAXIMUM_INVENTORY_SLOT_ID + 9
            && !readOnly)
            {
                updateCraftingTableOutputSlot(craftingTable, textureLibrary.terrain, textureLibrary.items);
                doRender = true;
            }
        }
        else
        {
            if (slot == NULL && pickupItem(player, draggingSlot.itemID, draggingSlot.block, draggingSlot.item, draggingSlot.isBlock,
                                           textureLibrary.terrain, textureLibrary.items, camera, draggingSlot.quantity))
            {

                draggingSlot.empty = true;
                draggingSlot.quantity = 0;
                draggingSlot.block = {};
                draggingSlot.item = {};
                draggingSlot.itemID = BLOCK_AIR;
            }
        }

        if (draggingSlot.quantity == 0)
        {
            dragging = false;
        }

        doRender = true;
    }

    if (dragging)
    {
        float ndcX = 1.0f;
        float ndcY = 1.0f;

        getCursorPosNDC(window, ndcX, ndcY);

        craftingTable.dragPosition.x = ndcX * aspect;
        craftingTable.dragPosition.y = ndcY;
    }

    // printf("dragging = %s \n",dragging?"true":"false");

    // right click pressed whilst dragging so split give one item to the selected slot

    if (rightPressed && !wasRightPressed && menuSystem.activeMenu == CRAFTING_MENU && dragging)
    {
        // add one item to the slot up to the stack limit

        float cursorX = 1.0f, cursorY = 1.0f;
        getCursorPosNDC(window, cursorX, cursorY);

        Slot *ptr = getSelectedCraftingSlotCursor(craftingTable, inventory, cursorX, cursorY);

        // we've actually hit a slot
        if (ptr != NULL)
        {

            // get dragged slot and clicked slot
            Slot &dragged = craftingTable.dragged;
            Slot &slot = *ptr;

            int stackLimit = getItemStackSize(dragged.itemID);
            int remaining = std::max(stackLimit - slot.quantity, 0);

            // we need item stack to have atleast 1 free quantity
            // and for slots to match in terms of id when non empty
            if (dragged.quantity >= 1)
            {
                if (slot.empty || slot.quantity == 0)
                {
                    copyInventorySlot(&slot, &dragged);
                    slot.quantity = 1;
                    slot.stackQuantity = stackLimit;
                    slot.empty = false;
                    dragged.quantity--;
                    doRender = true;
                }
                else if (slot.itemID == dragged.itemID && remaining > 0)
                {
                    dragged.quantity--;
                    slot.quantity++;
                    doRender = true;
                }

                if (dragged.quantity <= 0)
                {
                    dragged.quantity = 0;
                    dragged.empty = true;
                    dragged.block = {};
                    dragged.item = {};
                    dragged.isBlock = 0;
                    dragged.stackQuantity = 0;
                    dragged.itemID = BLOCK_AIR;
                }
            }
        }
    }

    // right click pressed whilst dragging so pickup half the stack of the selected slot
    if (rightPressed && !wasRightPressed && menuSystem.activeMenu == CRAFTING_MENU && !dragging)
    {

        float cursorX = 1.0f, cursorY = 1.0f;
        getCursorPosNDC(window, cursorX, cursorY);

        Slot *ptr = getSelectedCraftingSlotCursor(craftingTable, inventory, cursorX, cursorY);

        if (ptr != NULL)
        {
            Slot &slot = *ptr;
            Slot &dragged = craftingTable.dragged;
            int pickedUp = ceil(ptr->quantity / 2.0f);
            int remaining = slot.quantity - pickedUp;

            if (slot.quantity > 0 && !slot.empty)
            {
                copyInventorySlot(&dragged, &slot);

                slot.quantity = remaining;
                dragged.quantity = pickedUp;
                dragging = true;
                doRender = true;
            }
        }
    }
}

Slot *getSelectedInventorySlotCursor(Inventory &inventory, float &cursorX, float &cursorY)
{
    GLFWwindow *window = glfwGetCurrentContext();

    if (!window)
        return NULL;

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);

    float aspectRatio = (float)width / (float)height;

    float zero = 0.0f;

    float uniformScale = (16.0f / 160.0f);
    float rotX = 30.0f;
    float rotY = 225.0f;
    float rotZ = 0.0f;

    // hotbar slot 1's u,v coordinates

    float slotWidthNDC = 16.0f / 176.0f * inventory.width;
    float slotHeightNDC = 16.0f / 160.0f * inventory.height;

    float inventoryLeft = -(inventory.width) / 2.0f + 0.36f * slotWidthNDC;
    float inventoryBottom = -(inventory.height) / 2.0f + 0.75 * slotHeightNDC;

    float slotCenterX = 0.0f;
    float slotCenterY = 0.0f;

    float rotatedScaleX = (cos(glm::radians(rotX)) + cos(glm::radians(90 - rotX))) * uniformScale;

    float slotWidthOffset = abs(slotWidthNDC - rotatedScaleX) * 0.5f;

    // float itemScale = 1.5f * uniformScale;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // draw hotbar
    for (int i = 0; i < HOTBAR_SLOTS; i++)
    {
        Slot &slot = inventory.hotbar[i];

        slotCenterX = inventoryLeft + i * (slotWidthNDC * 1.125f + 0.00014 * i) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom;

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    inventoryBottom += 1.32 * slotHeightNDC;
    slotCenterX = 0.0f;

    int storageHeight = 0;

    // draw storage slots
    for (int i = 0; i < MAIN_SLOTS; i++)
    {

        Slot &slot = inventory.main[i];

        storageHeight = (int)((float)i / (float)9.0f);

        slotCenterX = inventoryLeft + (i % 9) * (slotWidthNDC * 1.125f + 0.00014 * (i % 9)) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    inventoryBottom += 4.6f * slotHeightNDC;

    // draw crafting grid
    for (int i = 0; i < INVENTORY_CRAFTING_SLOTS; i++)
    {
        Slot &slot = inventory.crafting[i];

        storageHeight = (int)((float)i / (float)2.0f);

        float horizontalIndex = 4.45f + i % 2;

        slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    Slot &outputSlot = inventory.output;

    // draw crafting grid output
    inventoryBottom -= 0.58f * slotHeightNDC;
    float horizontalIndex = 7.55;

    slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
    slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

    Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                 .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                 .width = slotWidthNDC * 1.125f,
                 .height = slotHeightNDC * 1.015f};

    if (isCursorInRect(cursorX, cursorY, rect))
    {
        return &outputSlot;
    }

    inventoryBottom -= 0.5 * slotHeightNDC;
    horizontalIndex = 0.0f;

    // draw armour slots

    for (int i = 0; i < ARMOUR_SLOTS; i++)
    {
        Slot &slot = inventory.armor[i];

        storageHeight = i;

        slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(std::min(storageHeight, 2), 1.15f)));

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    return NULL;
}

Slot *getSelectedCraftingSlotCursor(CraftingTable &crafting, Inventory &inventory, float &cursorX, float &cursorY)
{

    GLFWwindow *window = glfwGetCurrentContext();

    if (!window)
    {
        return NULL;
    }

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);

    float aspectRatio = (float)width / (float)height;

    float zero = 0.0f;

    float uniformScale = (16.0f / 160.0f);
    float rotX = 30.0f;
    float rotY = 225.0f;
    float rotZ = 0.0f;

    // hotbar slot 1's u,v coordinates

    float slotWidthNDC = 16.0f / 176.0f * crafting.width;
    float slotHeightNDC = 16.0f / 160.0f * crafting.height;

    float CraftingTableLeft = -(crafting.width) / 2.0f + 0.36f * slotWidthNDC;
    float CraftingTableBottom = -(crafting.height) / 2.0f + 0.75 * slotHeightNDC;

    float slotCenterX = 0.0f;
    float slotCenterY = 0.0f;

    float rotatedScaleX = (cos(glm::radians(rotX)) + cos(glm::radians(90 - rotX))) * uniformScale;

    float slotWidthOffset = abs(slotWidthNDC - rotatedScaleX) * 0.5f;

    // float itemScale = 1.5f * uniformScale;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // draw hotbar
    for (int i = 0; i < HOTBAR_SLOTS; i++)
    {
        Slot &slot = inventory.hotbar[i];

        slotCenterX = CraftingTableLeft + i * (slotWidthNDC * 1.125f + 0.00014 * i) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom;

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    CraftingTableBottom += 1.32 * slotHeightNDC;
    slotCenterX = 0.0f;

    int storageHeight = 0;

    // draw storage slots
    for (int i = 0; i < MAIN_SLOTS; i++)
    {

        Slot &slot = inventory.main[i];

        storageHeight = (int)((float)i / (float)9.0f);

        slotCenterX = CraftingTableLeft + (i % 9) * (slotWidthNDC * 1.125f + 0.00014 * (i % 9)) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    CraftingTableBottom += 4.05f * slotHeightNDC;

    // draw crafting grid
    for (int i = 0; i < CRAFTING_TABLE_CRAFTING_SLOTS; i++)
    {
        Slot &slot = crafting.crafting[i];

        storageHeight = (int)((float)i / (float)3.0f);

        float horizontalIndex = 1.24f + i % 3;

        slotCenterX = CraftingTableLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                     .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                     .width = slotWidthNDC * 1.125f,
                     .height = slotHeightNDC * 1.015f};

        if (isCursorInRect(cursorX, cursorY, rect))
        {
            return &slot;
        }
    }

    Slot &outputSlot = crafting.output;

    // draw crafting grid output
    CraftingTableBottom -= 1.10f * slotHeightNDC;
    float horizontalIndex = 6.5;

    slotCenterX = CraftingTableLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
    slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

    Rect rect = {.x = slotCenterX - (slotWidthNDC * 1.125f) / 2.0f,
                 .y = slotCenterY - (slotHeightNDC * 1.015f) / 2.0f,
                 .width = slotWidthNDC * 1.125f,
                 .height = slotHeightNDC * 1.015f};

    if (isCursorInRect(cursorX, cursorY, rect))
    {
        return &outputSlot;
    }

    return NULL;
}
