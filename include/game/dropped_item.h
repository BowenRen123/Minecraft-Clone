#pragma once

#include "glm/glm.hpp"

#include "shared_constants.h"
#include "block.h"

struct DroppedItem {

    int ID = BLOCK_AIR; // item ID

    bool isBlock = true;

    glm::vec3 position = glm::vec3(0.0f); // position in world space
    glm::vec3 velocity = glm::vec3(0.0f); // velocity of block in scene coordinates

    // rotation of item in the scene in degrees
    float rotX = 0;
    float rotY = 0;
    float rotZ = 0;

    // angular velocity in degrees
    float angularVelocityX = 0;
    float angularVelocityY = 0;
    float angularVelocityZ = 0;

    Block block = {};
    Item item = {};
    
};

DroppedItem spawnDroppedItem(glm::vec3& droppedPosition,int& destroyedBlock,unsigned int& textureAtlas,
unsigned int& itemAtlas,bool blockBroken=true);
int getDroppedItem(int& block);
bool isDroppedItemBlock(int& droppedItem);
void removeDroppedItem(DroppedItem& item);
void updateDroppedItem(DroppedItem& item,float& dt);