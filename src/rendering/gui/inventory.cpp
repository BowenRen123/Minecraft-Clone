#include "inventory.h"
#include <stdio.h>
#include <cmath>
#include "shared_constants.h"

void initInventory(Inventory &inventory, bool init, float uiRatio)
{
    int slotID = 0;

    if (!init)
    {
        inventory.vertices.clear();
        inventory.texCoords.clear();
        inventory.indices.clear();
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
    inventory.vertices.push_back(glm::vec2(minX, minY));
    inventory.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    inventory.vertices.push_back(glm::vec2(maxX, minY));
    inventory.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    inventory.vertices.push_back(glm::vec2(minX, maxY));
    inventory.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    inventory.vertices.push_back(glm::vec2(maxX, maxY));
    inventory.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    inventory.indices.push_back(0);
    inventory.indices.push_back(1);
    inventory.indices.push_back(2);

    inventory.indices.push_back(2);
    inventory.indices.push_back(1);
    inventory.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(inventory.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, inventory.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, inventory.vertices.size() * sizeof(glm::vec2),
                 inventory.vertices.data(), GL_STATIC_DRAW);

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
        glBindBuffer(GL_ARRAY_BUFFER, inventory.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, inventory.texCoords.size() * sizeof(glm::vec2),
                 inventory.texCoords.data(), GL_STATIC_DRAW);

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
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, inventory.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, inventory.indices.size() * sizeof(unsigned int),
                 inventory.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        inventory.vao = vao;
        inventory.vboTex = vboTex;
        inventory.vboPos = vboPos;
        inventory.ebo = ebo;
    }

    inventory.width = wNdc * scale;
    inventory.height = hNdc * scale;

    if (init)
    {
        inventory.loaded = true;

        for (int i = 0; i < HOTBAR_SLOTS; i++)
        {
            inventory.hotbar[i].ID = slotID;
            slotID++;
        }

        for (int i = 0; i < MAIN_SLOTS; i++)
        {
            inventory.main[i].ID = slotID;
            slotID++;
        }

        for (int i = 0; i < INVENTORY_CRAFTING_SLOTS; i++)
        {
            inventory.crafting[i].ID = slotID;
            slotID++;
        }

        for (int i = 0; i < ARMOUR_SLOTS; i++)
        {
            inventory.armor[i].ID = slotID;
            slotID++;
        }

        inventory.output.ID = slotID;
    }
}

void clearInventorySlot(Slot &slot)
{
    slot.empty = true;
    slot.quantity = 0;
    slot.stackQuantity = 0;
    slot.isBlock = false;
    slot.block = {};
    slot.item = {};
    slot.itemID = BLOCK_AIR;
}

void clearInventory(Inventory &inventory, bool discardHotbarAndStorage)
{
    if (!discardHotbarAndStorage) {

        for (int i = 0; i < HOTBAR_SLOTS; i++)
        {
            clearInventorySlot(inventory.hotbar[i]);
        }

        for (int i = 0; i < MAIN_SLOTS; i++)
        {
            clearInventorySlot(inventory.main[i]);
        }

    }

    for (int i = 0; i < INVENTORY_CRAFTING_SLOTS; i++)
    {
        clearInventorySlot(inventory.crafting[i]);
    }

    clearInventorySlot(inventory.output);

    for (int i = 0; i < ARMOUR_SLOTS; i++)
    {
        clearInventorySlot(inventory.armor[i]);
    }

}

void fillSlotsItem(Inventory &inventory, int itemID, int quantity,
                   int itemAtlas)
{
    if (!inventory.loaded)
        return;

    for (auto &slot : inventory.hotbar)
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

    for (auto &slot : inventory.main)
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

    Slot &output = inventory.output;
    if (!output.empty || output.quantity != 0)
        return;
    output.itemID = itemID;
    output.item = createItemEx(itemAtlas, itemID);
    output.isBlock = false;
    output.quantity = quantity % getItemStackSize(itemID);
    output.empty = false;
    output.stackQuantity = getItemStackSize(itemID);

    for (auto &slot : inventory.armor)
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
}

void fillSlotsBlock(Inventory &inventory, int blockID, int quantity,
                    int textureAtlas)
{

    if (!inventory.loaded)
        return;

    for (auto &slot : inventory.hotbar)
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

    for (auto &slot : inventory.main)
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

    Slot &output = inventory.output;
    if (!output.empty || output.quantity != 0)
        return;
    output.itemID = blockID;
    output.block = createBlockEx(textureAtlas, blockID);
    output.isBlock = true;
    output.quantity = quantity % getItemStackSize(blockID);
    output.empty = false;
    output.stackQuantity = getItemStackSize(blockID);

    for (auto &slot : inventory.armor)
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
}

void showInventory(Inventory &inventory, unsigned int &inventoryTex,
                   unsigned int &terrainTex, unsigned int &itemTex, int &guiShader, int &modelShader,
                   Font &font, int &fontShader)
{
        
    // inventory.main[15].itemID = BLOCK_CRAFTING_TABLE;
    // inventory.main[15].quantity = 1;
    // inventory.main[15].isBlock = true;
    // inventory.main[15].empty = false;
    // inventory.main[15].block = createBlockEx(terrainTex, BLOCK_CRAFTING_TABLE);
    // inventory.main[15].stackQuantity = getItemStackSize(BLOCK_CRAFTING_TABLE);

    // inventory.main[16].itemID = BLOCK_OAK_LOG;
    // inventory.main[16].quantity = 32;
    // inventory.main[16].isBlock = true;
    // inventory.main[16].empty = false;
    // inventory.main[16].block = createBlockEx(terrainTex, BLOCK_OAK_LOG);
    // inventory.main[16].stackQuantity = getItemStackSize(BLOCK_OAK_LOG);

    glm::vec3 white = glm::vec3(1.0f);

    GLFWwindow *window = glfwGetCurrentContext();

    if (!window)
        return;

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);

    float aspectRatio = (float)width / (float)height;

    glUseProgram(guiShader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inventoryTex);

    glBindVertexArray(inventory.vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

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
    float rotatedScaleY = (sin(glm::radians(rotY)) + sin(glm::radians(90 - rotY))) * uniformScale;

    float slotHeightOffset = abs(slotHeightNDC - 1.0f) * 0.5f;
    float slotWidthOffset = abs(slotWidthNDC - rotatedScaleX) * 0.5f;

    float itemScale = 1.5f * uniformScale;

    // fillSlotsBlock(inventory, BLOCK_DIRT, 32, terrainTex);

    // fillSlotsItem(inventory, ITEM_STICK, 32, itemTex);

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

        slotCenterX = inventoryLeft + i * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom;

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

            slotCenterX = inventoryLeft + i * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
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

            slotCenterX = inventoryLeft + i * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
            slotCenterY = inventoryBottom;

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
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

        slotCenterX = inventoryLeft + (i % 9) * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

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

            slotCenterX = inventoryLeft + (i % 9) * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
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

            slotCenterX = inventoryLeft + (i % 9) * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
            slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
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

            slotCenterX = inventoryLeft + (horizontalIndex) * (slotWidthNDC * 1.125f + 0.00014 * (horizontalIndex)) - 0.71 * uniformScale;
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

            slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
            slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
        }
    }

    Slot &outputSlot = inventory.output;

    // draw crafting grid output
    inventoryBottom -= 0.58f * slotHeightNDC;
    float horizontalIndex = 7.55;

    slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
    slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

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

        slotCenterX = inventoryLeft + (horizontalIndex) * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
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

        slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(storageHeight, 1.15f)));

        captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
        captionY = slotCenterY - captionOffsetY;

        glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

        drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                 white, itemCount, aspectRatio);
    }

    inventoryBottom -= 0.5 * slotHeightNDC;
    horizontalIndex = 0.0f;

    // draw armour slots

    for (int i = 0; i < ARMOUR_SLOTS; i++)
    {
        Slot &slot = inventory.armor[i];

        storageHeight = i;

        slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(std::min(storageHeight, 2), 1.15f)));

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

            slotCenterX = inventoryLeft + (horizontalIndex) * (slotWidthNDC * 1.125f) - 0.71 * uniformScale;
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

            slotCenterX = inventoryLeft + horizontalIndex * (slotWidthNDC * 1.125f + 0.00014 * horizontalIndex) + slotWidthOffset / aspectRatio;
            slotCenterY = inventoryBottom + storageHeight * (slotHeightNDC * 1.015f + 0.0055 * (pow(std::min(storageHeight, 2), 1.15f)));

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
        }
    }

    // finally draw dragged items
    bool drawDragged = true;

    Slot &dragged = inventory.dragged;
    glm::vec3 &position = inventory.dragPosition;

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

void destroyInventory(Inventory &inventory)
{
    glDeleteVertexArrays(1, &inventory.vao);
    glDeleteBuffers(1, &inventory.vboPos);
    glDeleteBuffers(1, &inventory.vboTex);
    glDeleteBuffers(1, &inventory.ebo);

    // delete all inventory slots
    for (int i = 0; i < HOTBAR_SLOTS; i++)
    {
        Slot &slot = inventory.hotbar[i];
        if (slot.isBlock)
        {
            deleteBlock(slot.block);
        }
        else
        {
            deleteItem(slot.item);
        }
    }

    for (int i = 0; i < MAIN_SLOTS; i++)
    {
        Slot &slot = inventory.main[i];

        if (slot.isBlock)
        {
            deleteBlock(slot.block);
        }
        else
        {
            deleteItem(slot.item);
        }
    }

    for (int i = 0; i < INVENTORY_CRAFTING_SLOTS; i++)
    {
        Slot &slot = inventory.crafting[i];

        if (slot.isBlock)
        {
            deleteBlock(slot.block);
        }
        else
        {
            deleteItem(slot.item);
        }
    }

    for (int i = 0; i < ARMOUR_SLOTS; i++)
    {
        Slot &slot = inventory.armor[i];

        if (slot.isBlock)
        {
            deleteBlock(slot.block);
        }
        else
        {
            deleteItem(slot.item);
        }
    }

    Slot &outputSlot = inventory.output;
    if (outputSlot.isBlock)
    {
        deleteBlock(outputSlot.block);
    }
    else
    {
        deleteItem(outputSlot.item);
    }
}

Slot *findExistingStack(Inventory &inventory, int &id, int n)
{
    int found = 0;

    for (int i = 0; i < HOTBAR_SLOTS; i++)
    {
        Slot &slot = inventory.hotbar[i];
        int &itemID = slot.itemID;

        if (itemID != id)
            continue;

        // info of item at current slot
        int maxQuantity = getItemStackSize(itemID);
        int itemQuantity = slot.quantity;

        if (itemQuantity > 0 && itemQuantity < maxQuantity)
        {
            found++;

            if (found == n)
            {
                return &slot;
            }
        }
    }

    for (int i = 0; i < MAIN_SLOTS; i++)
    {
        Slot &slot = inventory.main[i];
        int &itemID = slot.itemID;

        if (itemID != id)
            continue;

        // info of item at current slot
        int maxQuantity = getItemStackSize(itemID);
        int itemQuantity = slot.quantity;

        if (itemQuantity > 0 && itemQuantity < maxQuantity)
        {
            found++;

            if (found == n)
            {
                return &slot;
            }
        }
    }

    return NULL;
}

Slot *getNextFreeSlot(Inventory &inventory, int n)
{

    int found = 0;

    for (int i = 0; i < HOTBAR_SLOTS; i++)
    {
        Slot &slot = inventory.hotbar[i];

        if (slot.empty)
        {
            found++;

            if (found == n)
            {
                return &slot;
            }
        }
    }

    for (int i = 0; i < MAIN_SLOTS; i++)
    {
        Slot &slot = inventory.main[i];

        if (slot.empty)
        {
            found++;

            if (found == n)
            {
                return &slot;
            }
        }
    }

    return NULL;
}

void copyInventorySlot(Slot *destination, Slot *source)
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

void swapInventorySlot(Slot *a, Slot *b)
{

    // temp = b
    // b = a
    // a = temp

    Slot temp = {};
    copyInventorySlot(&temp, b);
    copyInventorySlot(b, a);
    copyInventorySlot(a, &temp);
}
