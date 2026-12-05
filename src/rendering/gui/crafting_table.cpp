#include "crafting_table.h"
#include <stdio.h>
#include <cmath>
#include "shared_constants.h"

glm::vec3 white = glm::vec3(1.0f);

void initCraftingTable(CraftingTable &craftingTable, bool init, float uiRatio)
{
    int slotID = MAXIMUM_INVENTORY_SLOT_ID + 1;

    if (!init)
    {
        craftingTable.vertices.clear();
        craftingTable.texCoords.clear();
        craftingTable.indices.clear();
    }

    GLFWwindow *window = glfwGetCurrentContext();
    int screenWidth = 0;
    int screenHeight = 0;
    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);

    if (screenWidth <= 0 || screenHeight <= 0)
        return;

    float scale = inventoryScale * uiRatio;

    float u = 0.0032f, v = 0.350f, w = 174.0f / 256.0f, h = 166.0f / 256.0f;

    float wNdc = (float)(w * 256.0f / (float)screenWidth) * 2.0f;
    float hNdc = (float)(h * 256.0f / (float)screenHeight) * 2.0f;

    float minX = -(wNdc * scale) / 2.0f;
    float maxX = (wNdc * scale) / 2.0f;
    float minY = (hNdc * scale) / 2.0f;
    float maxY = -(hNdc * scale) / 2.0f;

    // top-left
    craftingTable.vertices.push_back(glm::vec2(minX, minY));
    craftingTable.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    craftingTable.vertices.push_back(glm::vec2(maxX, minY));
    craftingTable.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    craftingTable.vertices.push_back(glm::vec2(minX, maxY));
    craftingTable.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    craftingTable.vertices.push_back(glm::vec2(maxX, maxY));
    craftingTable.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    craftingTable.indices.push_back(0);
    craftingTable.indices.push_back(1);
    craftingTable.indices.push_back(2);

    craftingTable.indices.push_back(2);
    craftingTable.indices.push_back(1);
    craftingTable.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(craftingTable.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, craftingTable.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, craftingTable.vertices.size() * sizeof(glm::vec2),
                 craftingTable.vertices.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(0);
    }

    if (init)
    {
        glGenBuffers(1, &vboTex);
        glBindBuffer(GL_ARRAY_BUFFER, vboTex);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, craftingTable.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, craftingTable.texCoords.size() * sizeof(glm::vec2),
                 craftingTable.texCoords.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, craftingTable.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, craftingTable.indices.size() * sizeof(unsigned int),
                 craftingTable.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        craftingTable.vao = vao;
        craftingTable.vboTex = vboTex;
        craftingTable.vboPos = vboPos;
        craftingTable.ebo = ebo;
    }

    craftingTable.width = wNdc * scale;
    craftingTable.height = hNdc * scale;

    if (init)
    {
        craftingTable.loaded = true;

        for (auto &slot : craftingTable.crafting)
        {
            slot.ID = slotID;
            slotID++;
        }

        auto &slot = craftingTable.output;
        slot.ID = slotID;
    }
}

void clearCraftingTableSlot(Slot &slot)
{
    slot.empty = true;
    slot.quantity = 0;
    slot.stackQuantity = 0;
    slot.isBlock = false;
    slot.block = {};
    slot.item = {};
    slot.itemID = BLOCK_AIR;
}

void clearCraftingTable(CraftingTable &craftingTable)
{
    for (auto &slot : craftingTable.crafting)
    {
        clearCraftingTableSlot(slot);
    }

    clearCraftingTableSlot(craftingTable.output);
}

void showCraftingTable(CraftingTable &craftingTable, Inventory &inventory,
                       unsigned int &craftingMenuTex, unsigned int &terrainTex, unsigned int &itemTex,
                       int &guiShader, int &modelShader, Font &font, int &fontShader)
{

    // fillSlotsItem(craftingTable,ITEM_STICK,1,itemTex);

    GLFWwindow *window = glfwGetCurrentContext();

    if (!window)
        return;

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);

    float aspectRatio = (float)width / (float)height;

    glUseProgram(guiShader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, craftingMenuTex);

    glBindVertexArray(craftingTable.vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    float zero = 0.0f;

    float uniformScale = (16.0f / 160.0f);
    float rotX = 30.0f;
    float rotY = 225.0f;
    float rotZ = 0.0f;

    // hotbar slot 1's u,v coordinates

    float slotWidthNDC = 16.0f / 176.0f * craftingTable.width;
    float slotHeightNDC = 16.0f / 160.0f * craftingTable.height;

    float CraftingTableLeft = -(craftingTable.width) / 2.0f + 0.36f * slotWidthNDC;
    float CraftingTableBottom = -(craftingTable.height) / 2.0f + 0.75 * slotHeightNDC;

    float slotCenterX = 0.0f;
    float slotCenterY = 0.0f;

    float rotatedScaleX = (cos(glm::radians(rotX)) + cos(glm::radians(90 - rotX))) * uniformScale;
    float rotatedScaleY = (sin(glm::radians(rotY)) + sin(glm::radians(90 - rotY))) * uniformScale;

    float slotHeightOffset = abs(slotHeightNDC - 1.0f) * 0.5f;
    float slotWidthOffset = abs(slotWidthNDC - rotatedScaleX) * 0.5f;

    float itemScale = 1.5f * uniformScale;

    // fillSlotsBlock(CraftingTable, BLOCK_DIRT, 32, terrainTex);

    // fillSlotsItem(CraftingTable, ITEM_STICK, 32, itemTex);

    // item count captions location
    float captionX = 0;
    float captionY = 0;

    float captionOffsetX = 0.010f;
    float captionOffsetY = 0.016f;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // draw hotbar
    for (int i = 0; i < HOTBAR_SLOTS; i++)
    {
        Slot &slot = inventory.hotbar[i];

        slotCenterX = CraftingTableLeft + i * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom;


        if (slot.empty || slot.quantity == 0)
            continue;

        if (slot.isBlock)
        {
            Block &block = slot.block;

            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawBlockModelled(block, position, modelShader, aspectRatio, uniformScale, uniformScale, uniformScale,
                              rotX, rotY, rotZ);
        }
        else
        {
            Item &item = slot.item;

            slotCenterX = CraftingTableLeft + i * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
            slotCenterY -= 0.25f * uniformScale;

            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawItemModelled(item, position, modelShader, aspectRatio,
                             itemScale, itemScale, itemScale,
                             zero, zero, zero);
        }

        if (slot.quantity > 1)
        {
            int &quantity = slot.quantity;

            char itemCount[3] = "";
            snprintf(itemCount, sizeof(itemCount), "%d", quantity);

            int digits = strlen(itemCount);

            slotCenterX = CraftingTableLeft + i * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
            slotCenterY = CraftingTableBottom;

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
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

        slotCenterX = CraftingTableLeft + (i % 9) * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        if (slot.empty || slot.quantity == 0)
            continue;

        if (slot.isBlock)
        {
            Block &block = slot.block;

            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawBlockModelled(block, position, modelShader, aspectRatio, uniformScale, uniformScale, uniformScale,
                              rotX, rotY, rotZ);
        }
        else
        {
            Item &item = slot.item;

            slotCenterX = CraftingTableLeft + (i % 9) * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
            slotCenterY -= 0.25f * uniformScale;

            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawItemModelled(item, position, modelShader, aspectRatio, itemScale, itemScale, itemScale,
                             rotX, rotY, rotZ);
        }

        if (slot.quantity > 1)
        {
            int &quantity = slot.quantity;

            char itemCount[3] = "";
            snprintf(itemCount, sizeof(itemCount), "%d", quantity);

            int digits = strlen(itemCount);

            slotCenterX = CraftingTableLeft + (i % 9) * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
            slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
        }
    }

    CraftingTableBottom += 4.05f * slotHeightNDC;

    // draw crafting grid
    for (int i = 0; i < CRAFTING_TABLE_CRAFTING_SLOTS; i++)
    {
        Slot &slot = craftingTable.crafting[i];

        storageHeight = (int)((float)i / (float)3.0f);

        float horizontalIndex = 1.24f + i % 3;

        slotCenterX = CraftingTableLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        if (slot.empty || slot.quantity == 0)
            continue;

        if (slot.isBlock)
        {
            Block &block = slot.block;

            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawBlockModelled(block, position, modelShader, aspectRatio, uniformScale, uniformScale, uniformScale,
                              rotX, rotY, rotZ);
        }
        else
        {
            
            Item &item = slot.item;

            slotCenterX = CraftingTableLeft + (horizontalIndex) * (slotWidthNDC * 1.125f + 0.00014 * (horizontalIndex)) - 0.71 * uniformScale;
            slotCenterY -= 0.25f * uniformScale;

            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawItemModelled(item, position, modelShader, aspectRatio, itemScale, itemScale, itemScale,
                             rotX, rotY, rotZ);
        }

        if (slot.quantity > 1)
        {
            int &quantity = slot.quantity;

            char itemCount[3] = "";
            snprintf(itemCount, sizeof(itemCount), "%d", quantity);

            int digits = strlen(itemCount);

            slotCenterX = CraftingTableLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
            slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
        }
    }

    Slot &outputSlot = craftingTable.output;

    // draw crafting grid output
    CraftingTableBottom -= 1.10f * slotHeightNDC;
    float horizontalIndex = 6.5;

    slotCenterX = CraftingTableLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
    slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

    if (outputSlot.isBlock)
    {
        Block &block = outputSlot.block;

        glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

        drawBlockModelled(block, position, modelShader, aspectRatio, uniformScale, uniformScale, uniformScale,
                          rotX, rotY, rotZ);
    }
    else
    {
        Item &item = outputSlot.item;

        slotCenterX = CraftingTableLeft + (horizontalIndex) * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
        slotCenterY -= 0.25f * uniformScale;

        glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

        drawItemModelled(item, position, modelShader, aspectRatio, itemScale, itemScale, itemScale,
                         rotX, rotY, rotZ);
    }

    if (outputSlot.quantity > 1)
    {
        int &quantity = outputSlot.quantity;

        char itemCount[3] = "";
        snprintf(itemCount, sizeof(itemCount), "%d", quantity);

        int digits = strlen(itemCount);

        slotCenterX = CraftingTableLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = CraftingTableBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
        captionY = slotCenterY - captionOffsetY;

        glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

        drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                 white, itemCount, aspectRatio);
    }

    CraftingTableBottom -= 0.5 * slotHeightNDC;
    horizontalIndex = 0.0f;

    // finally draw dragged items
    bool drawDragged = true;

    Slot &dragged = craftingTable.dragged;
    glm::vec3 &position = craftingTable.dragPosition;

    if (dragged.empty || dragged.quantity == 0)
        drawDragged = false;

    if (drawDragged)
    {

        if (dragged.isBlock)
        {
            Block &block = dragged.block;
            drawBlockModelled(block, position, modelShader, aspectRatio, uniformScale, uniformScale, uniformScale,
                              rotX, rotY, rotZ);
        }
        else
        {
            Item &item = dragged.item;
            drawItemModelled(item, position, modelShader, aspectRatio, itemScale, itemScale, itemScale,
                             rotX, rotY, rotZ);
        }

        if (dragged.quantity > 1)
        {
            int &quantity = dragged.quantity;

            char itemCount[3] = "";
            snprintf(itemCount, sizeof(itemCount), "%d", quantity);

            int digits = strlen(itemCount);

            captionX = position.x - captionOffsetX;
            captionY = position.y - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
        }
    }

    glDisable(GL_DEPTH_TEST);
    glBindVertexArray(0);
}

void destroyCraftingTable(CraftingTable &CraftingTable)
{
    glDeleteVertexArrays(1, &CraftingTable.vao);
    glDeleteBuffers(1, &CraftingTable.vboPos);
    glDeleteBuffers(1, &CraftingTable.vboTex);
    glDeleteBuffers(1, &CraftingTable.ebo);
    
    // delete all CraftingTable slots
}

void copyCraftingTableSlot(Slot *destination, Slot *source)
{
    destination->empty = source->empty;
    destination->quantity = source->quantity;
    destination->stackQuantity = source->stackQuantity;
    destination->itemID = source->itemID;
    destination->isBlock = source->isBlock;

    if (source->isBlock)
    {
        destination->block = source->block;
    }
    else
    {
        destination->item = source->item;
    }
}

void swapCraftingTableSlot(Slot *a, Slot *b)
{

    // temp = b
    // b = a
    // a = temp

    Slot temp = {};
    copyCraftingTableSlot(&temp, b);
    copyCraftingTableSlot(b, a);
    copyCraftingTableSlot(a, &temp);
}

void fillSlotsBlock(CraftingTable &craftingTable, int blockID, int quantity,
                    int textureAtlas)
{
    if (!craftingTable.loaded)
        return;

    for (auto &slot : craftingTable.crafting)
    {
        if (!slot.empty || slot.quantity != 0)
            return;
        slot.itemID = blockID;
        slot.block = createBlockEx(textureAtlas, blockID);
        slot.isBlock = true;
        slot.quantity = quantity % getItemStackSize(blockID);
        slot.empty = false;
        slot.stackQuantity = getItemStackSize(blockID);
    }

    auto &output = craftingTable.output;
    if (!output.empty || output.quantity != 0)
        return;

    output.itemID = blockID;
    output.block = createBlockEx(textureAtlas, blockID);
    output.isBlock = true;
    output.quantity = quantity % getItemStackSize(blockID);
    output.empty = false;
    output.stackQuantity = getItemStackSize(blockID);
}

void fillSlotsItem(CraftingTable &craftingTable, int itemID, int quantity,
                   int itemAtlas)
{
    for (auto &slot : craftingTable.crafting)
    {
        if (!slot.empty || slot.quantity != 0)
            return;
        slot.itemID = itemID;
        slot.item = createItemEx(itemAtlas, itemID);
        slot.isBlock = false;
        slot.quantity = quantity % getItemStackSize(itemID);
        slot.empty = false;
        slot.stackQuantity = getItemStackSize(itemID);
    }

    auto &output = craftingTable.output;
    if (!output.empty || output.quantity != 0)
        return;

    output.itemID = itemID;
    output.item = createItemEx(itemAtlas, itemID);
    output.isBlock = false;
    output.quantity = quantity % getItemStackSize(itemID);
    output.empty = false;
    output.stackQuantity = getItemStackSize(itemID);
}

