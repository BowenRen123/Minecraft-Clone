#include "dropped_item.h"
#include "shared_constants.h"
#include "block.h"
#include <stdio.h>
#include "item.h"

int getDroppedItem(int &block)
{

    // induced drops
    if (block == BLOCK_PLAINSTONE || block == BLOCK_COBBLESTONE)
        return BLOCK_COBBLESTONE;
    else if (block == BLOCK_GRASS || block == BLOCK_DIRT)
        return BLOCK_DIRT;
    else if (block == BLOCK_OAK_LOG)
        return BLOCK_OAK_LOG;
    
    // reflective drop
    if (block == BLOCK_CRAFTING_TABLE
    || block == BLOCK_OAK_PLANKS) return block;

    return BLOCK_AIR;
}

void updateDroppedItem(DroppedItem &item, float &dt)
{
    item.position += item.velocity * dt;
    // printf("item position: %.2f %.2f %.2f  \n",item.position.x,item.position.y,item.position.z);

    item.rotX += item.angularVelocityX * dt;
    item.rotY += item.angularVelocityY * dt;
    item.rotZ += item.angularVelocityZ * dt;

    item.block.position = item.position;
    item.item.position = item.position;
}

bool isDroppedItemBlock(int &droppedItem)
{
    return droppedItem == BLOCK_BEDROCK || droppedItem == BLOCK_COBBLESTONE ||
           droppedItem == BLOCK_DIRT || droppedItem == BLOCK_GRASS ||
           droppedItem == BLOCK_OAK_LOG || droppedItem == BLOCK_LEAVES_FANCY ||
           droppedItem == BLOCK_LEAVES_FAST || droppedItem == BLOCK_OAK_PLANKS || 
           droppedItem == BLOCK_CRAFTING_TABLE;
}

// spawn dropped item where it had been destroyed
DroppedItem spawnDroppedItem(glm::vec3 &droppedPosition, int &destroyedID,
                             unsigned int &textureAtlas,unsigned int& itemAtlas,bool blockBroken)
{
    DroppedItem dropped = {};

    // get item dropped from destroying that block
    int droppedItem = blockBroken ? getDroppedItem(destroyedID) : destroyedID;

    // nothing was dropped
    if (droppedItem == BLOCK_AIR)
    {
        return dropped;
    }

    dropped.isBlock = isDroppedItemBlock(droppedItem);

    // get the position of the block
    float edgeX = floor(droppedPosition.x);
    float edgeY = floor(droppedPosition.y);
    float edgeZ = floor(droppedPosition.z);

    // compute center of destroyed block
    float centerX = edgeX + 0.5f;
    float centerY = edgeY + 0.5f;
    float centerZ = edgeZ + 0.5f;

    // offset from the center of block
    float xOffset = fmod((float)rand(), 0.2f) - 0.1f;
    float yOffset = fmod((float)rand(), 0.2f) - 0.1f;
    float zOffset = fmod((float)rand(), 0.2f) - 0.1f;

    // finally compute spawn positions
    float spawnX = centerX + xOffset;
    float spawnY = centerY + yOffset;
    float spawnZ = centerZ + zOffset;

    dropped.position = glm::vec3(spawnX, spawnY, spawnZ);

    // compute velocities
    float velocityX = fmod((float)rand(), 0.6f) - 0.3f;
    float velocityY = fmod((float)rand(), 2.0) - 1.0f;
    float velocityZ = fmod((float)rand(), 0.6f) - 0.3f;

    dropped.velocity = glm::vec3(velocityX, velocityY, velocityZ);
    dropped.ID = droppedItem;

    if (isDroppedItemBlock(droppedItem))
    {
        dropped.block = createBlock(textureAtlas, dropped.position);
        changeBlock(dropped.block, droppedItem);
    } else {
        dropped.item = createItem(itemAtlas, dropped.position);
        changeItem(dropped.item, destroyedID);
    }

    dropped.angularVelocityX = (rand() % 60 + 1) - 30;
    dropped.angularVelocityY = (rand() % 60 + 1) + 60;
    dropped.angularVelocityZ = (rand() % 60 + 1) - 30;

    return dropped;
}

// remove the dropeed item once it has been picked up or incinerated in lava
void removeDroppedItem(DroppedItem &item)
{

    if (item.isBlock)
    {
        deleteBlock(item.block);
    } else {
        deleteItem(item.item);
    }

}