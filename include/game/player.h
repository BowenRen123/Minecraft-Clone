#pragma once


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include "GLFW/glfw3.h"
#include "chunk.h"

#include "debug.h"
#include "inventory.h"

struct Player {
    glm::vec3 position = glm::vec3(0.0f,0.0f,0.0f);
    glm::vec3 positionLastFrame = position;

    bool crouching = false;
    bool onGround = true;

    // for strafing
    double lastMovementTime = 0;
    double elapsedMovementTime = 0;

    // for swimmming
    double lastSwimmingTime = 0;
    double elapsedSwimmingTime = 0;

    glm::vec3 previousVelocity = glm::vec3(0.0f);

    // breaking blocks
    double lastHit = 0;
    double elapsedHit = 0;

    DebugWindow debugWindow = {};

    // used to render the correct sequence of stepping audio
    int stepIndex = 0;
    int hitIndex = 0;
    int swimIndex = 0;
    int lastStepSoundIndex = -1;
    int lastHitSoundIndex = -1;
    int lastSwimSoundIndex = -1;

    double nextHitSoundTime = 0.3;    
    double nextStepSoundTime = 0.2f; 
    double nextSwimSound = 0.5f;

    int seed = 0;

    // slot currently selected by player 
    int slotIndex = 0; // (note that 0 = first slot)

    // make player spawn with max HP
    float health = 6.5f;

    Inventory* inventory = NULL;

    bool swimming = false;
};

bool isPlayerAlive(Player& player);
bool isPlayerMoving(Player& player);
void updatePlayer(Player& player,Camera& camera,bool& doRender,std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal> &visibleChunks,int& chunksLoaded);
int randomIntPlayer(int min, int max);
int getPlayerStandingBlock(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,Player& player);
int generateRandomPlayerAudioIndex(Player &player, std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& visibleChunks, int type,
                                    int &upperBound, int &lowerBound,Camera& camera);
void getAudioOutputIndexBounds(int type, int block, int &lower, int &upper);
int getPlayerLookBlock(Player& player,Camera& camera,std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks);
void spawnPlayer(Player& player,std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& visibleChunks,int& seed,
std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks,std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks);

bool pickupItem(Player& player,int& ID,Block& droppedBlock,Item& droppedItem,bool& isBlock,unsigned int& terrainAtlas,unsigned int& itemAtlas,Camera& camera,int quantity=1);