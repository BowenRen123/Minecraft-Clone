#include "player.h"
#include <stdio.h>
#include <random>
#include "audio_map.h"
#include "algorithm"

bool isPlayerMoving(Player &player, glm::vec3 &currentVelocity)
{
    float epsilon = 10e-5;
    // calculate velocity in current frame
    currentVelocity = player.position - player.positionLastFrame;
    // return true if length of that is strictly non zero
    return fabs(glm::length(currentVelocity)) > epsilon;
}

void updatePlayer(Player &player, Camera &camera, bool &doRender, std::vector<Chunk> &visibleChunks)
{
    int empty = 0;

    // Debug output is a snapshot; rendering may be skipped for multiple updates.
    player.debugWindow.texts.clear();

    float epsilon = 10e-5;
    bool &crouching = player.crouching;
    glm::vec3 &position = player.position;
    glm::vec3 &positionLastFrame = player.positionLastFrame;
    glm::vec3 &previousVelocity = player.previousVelocity;
    int &stepIndex = player.stepIndex;

    double &lastMovementTime = player.lastMovementTime;
    double &elapsedMovementTime = player.elapsedMovementTime;

    double &lastHitTime = player.lastHit;
    double &elapsedHitTime = player.elapsedHit;

    position = crouching ? camera.position - glm::vec3(0.0f, CROUCHING_OFFSET, 0.0f) : camera.position - glm::vec3(0.0f, STANDING_OFFSET, 0.0f);

    glm::vec3 currentVelocity = glm::vec3(0.0f);
    // check if player just started moving from rest
    if (isPlayerMoving(player, currentVelocity) && fabs(glm::length(previousVelocity)) < epsilon)
    {
        lastMovementTime = glfwGetTime();
        elapsedMovementTime = 0;
        stepIndex = generateRandomPlayerAudioIndex(player,visibleChunks,STEP_INDEX,empty,empty);
    }

    // if the player is moving now and before frame then add last movement time
    else if (isPlayerMoving(player, currentVelocity) && fabs(glm::length(previousVelocity)) > epsilon)
    {
        elapsedMovementTime = glfwGetTime() - lastMovementTime;
    }

    // if the player comes to a stop then reset the movement times
    else if (!isPlayerMoving(player, currentVelocity) && fabs(glm::length(previousVelocity)) > epsilon)
    {
        lastMovementTime = glfwGetTime();
        elapsedMovementTime = 0;
        doRender = true;
        stepIndex = 0;
    }

    addDebugText(player.debugWindow, "Current Pos: (%.2f,%.2f,%.2f) ", position.x, position.y, position.z);
    addDebugText(player.debugWindow, "Last Pos: (%.2f,%.2f,%.2f) ", positionLastFrame.x, positionLastFrame.y, positionLastFrame.z);

    addDebugText(player.debugWindow, "Current Velocity: (%.2f,%.2f,%.2f) ", currentVelocity.x, currentVelocity.y, currentVelocity.z);
    addDebugText(player.debugWindow, "Previous Velocity: (%.2f,%.2f,%.2f) ", previousVelocity.x, previousVelocity.y, previousVelocity.z);

    addDebugText(player.debugWindow, "Movement time elapsed: %.2lf seconds", elapsedMovementTime);
    addDebugText(player.debugWindow, "Last movement time: %.2lf seconds", lastMovementTime);

    addDebugText(player.debugWindow, "Step index: %d ", stepIndex);

    addDebugText(player.debugWindow, "Hit time elapsed: %d miliseconds", (int)(elapsedHitTime * 1000));
    addDebugText(player.debugWindow, "Last Hit time: %d miliseconds", (int)(lastHitTime * 1000));

    addDebugText(player.debugWindow, "Standing block: %d ", getPlayerStandingBlock(visibleChunks, player));

    positionLastFrame = player.position;
    previousVelocity = currentVelocity;
}

void getAudioOutputIndexBounds(int type, int block, int &lower, int &upper)
{
    if (type == STEP_INDEX)
    {
        // make grass and dirt using grass stepping sound
        if (block == BLOCK_GRASS | block == BLOCK_DIRT)
        {
            lower = INDEX_GRASS_STEP0;
            upper = INDEX_GRASS_STEP5;
        }
        // make all stores and ores or any hard material use stone stepping sound
        else if (block == BLOCK_PLAINSTONE || block == BLOCK_COBBLESTONE || block == BLOCK_BEDROCK)
        {
            lower = INDEX_STONE_STEP0;
            upper = INDEX_STONE_STEP5;
        }
    }
    
    if (type == HIT_INDEX)
    {
        // make grass and dirt use gravel hit sound
        if (block == BLOCK_GRASS || block == BLOCK_DIRT)
        {
            lower = INDEX_GRAVEL_DIG0;
            upper = INDEX_GRAVEL_DIG3;
        }
        // make all stones and ores or any hard material use stone breaking sound
        else if (block == BLOCK_PLAINSTONE || block == BLOCK_COBBLESTONE || block == BLOCK_BEDROCK)
        {
            lower = INDEX_STONE_DIG0;
            upper = INDEX_STONE_DIG3;
        }

    }
};


// get the respected indices for audio once a player requests sound to be played based on their action
int generateRandomPlayerAudioIndex(Player &player, std::vector<Chunk> &chunks, int type,
                                    int &lowerBound, int &upperBound)
{

    int block = getPlayerStandingBlock(chunks, player);

    if (block == BLOCK_AIR)
        return 0;

    int lower = 0, upper = 0;
    getAudioOutputIndexBounds(type, block, lower, upper);

    lowerBound = lower;
    upperBound = upper;

    return randomIntPlayer(lower, upper);
}

int randomIntPlayer(int min, int max)
{
    // 'static' ensures the engine is seeded only once across all function calls
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

// block ID of the block the player is standing on
int getPlayerStandingBlock(std::vector<Chunk> &visibleChunks, Player &player)
{

    glm::vec3 &position = player.position;

    // chunk coordinates of player
    int chunkX = floor(position.x / (float)DEFAULT_CHUNK_SIZE);
    int chunkZ = floor(position.z / (float)DEFAULT_CHUNK_SIZE);

    // position.x = -3, chunk (-1,0) and local (12,76,7)
    // position.x - chunkX = -3 - (-1) * 16 = -3 + 16 = 13
    // expected: ()

    addDebugText(player.debugWindow, "Chunk position (%d,%d) ", chunkX, chunkZ);

    // local coordinates relative to chunk
    int localX = floor(position.x - chunkX * (float)DEFAULT_CHUNK_SIZE);
    int localY = floor(position.y);
    int localZ = floor(position.z - chunkZ * (float)DEFAULT_CHUNK_SIZE);

    addDebugText(player.debugWindow, "Local position: (%d,%d,%d) ", localX, localY, localZ);

    // find the chunk player is standing in
    auto it = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                           [chunkX, chunkZ](Chunk &chunk)
                           {
                               return chunk.chunkX == chunkX && chunk.chunkZ == chunkZ;
                           });

    // chunk doesnt exist or player high up in air or in void so we return air
    if (it >= visibleChunks.end())
    {
        // printf("chunk not visible \n");
        return BLOCK_AIR;
    }

    // printf("chunk is visible \n");
    Chunk &chunk = *it;
    int block = getChunkBlock(chunk, localX, localY - 1, localZ);

    addDebugText(player.debugWindow, "Retrieved chunk pos: (%d,%d) ", chunk.chunkX, chunk.chunkZ);

    // for (int i = 0; i <= 10; i++)
    // {
    //     // printf("y = %d, block = %d \n",localY - i,getChunkBlock(chunk,localX,localY-i,localZ));
    // }
    // printf("\n");

    return block;
}