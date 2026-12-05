#include "player.h"
#include <stdio.h>
#include <random>
#include "audio_map.h"
#include "algorithm"
#include "raycast.h"

bool isPlayerMoving(Player &player, glm::vec3 &currentVelocity)
{
    float epsilon = 10e-5;
    // calculate velocity in current frame
    currentVelocity = player.position - player.positionLastFrame;
    // return true if length of that is strictly non zero
    return fabs(glm::length(currentVelocity)) > epsilon;
}

void spawnPlayer(Player &player, std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &visibleChunks, int &seed,
                 std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks,
                 std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks)
{

    player.onGround = true;
    player.crouching = false;

    if (!placedBlocks.empty())
    {
        placedBlocks.clear();
    }

    if (!brokenBlocks.empty())
    {
        brokenBlocks.clear();
    }

    // for respawning, clear the chunk vector so that new terrain appears instantly
    if (!visibleChunks.empty())
    {
        visibleChunks.clear();
    }

    // spawn player at a random location in world
    player.position.x = rand();
    player.position.z = rand();



    // calculate player chunk coordinates
    int chunkX = floor(player.position.x / DEFAULT_CHUNK_SIZE);
    int chunkZ = floor(player.position.z / DEFAULT_CHUNK_SIZE);

    visibleChunks.insert({glm::ivec2(chunkX, chunkZ), generateChunkMesh(chunkX, chunkZ, seed, placedBlocks, brokenBlocks)});
    Chunk &chunk = visibleChunks.at(glm::ivec2(chunkX, chunkZ));

    // calculate player local coordinates to chunk
    int chunkOriginX = chunkX * DEFAULT_CHUNK_SIZE;
    int chunkOriginZ = chunkZ * DEFAULT_CHUNK_SIZE;

    int localX = player.position.x - chunkOriginX;
    int localZ = player.position.z - chunkOriginZ;

    int maxSolidHeight = getChunkMaximumSolidHeight(chunk, localX, localZ);

    // get the block player spawned at;
    int spawnBlock = getChunkBlock(chunk, localX, maxSolidHeight + 1, localZ);
    int blockAbove = getChunkBlock(chunk, localX, maxSolidHeight + 2, localZ);

    int attemps = 0;

    int maxAttemps = 10000;

    while (spawnBlock != BLOCK_AIR && attemps < maxAttemps)
    {

        player.position.x = rand();
        player.position.z = rand();

        seed = rand();
        
        chunkX = floor(player.position.x / DEFAULT_CHUNK_SIZE);
        chunkZ = floor(player.position.z / DEFAULT_CHUNK_SIZE);

        chunk.chunkX = chunkX;
        chunk.chunkZ = chunkZ;
        updateChunkMesh(chunk,seed,placedBlocks,brokenBlocks,true);

        chunkOriginX = chunkX * DEFAULT_CHUNK_SIZE;
        chunkOriginZ = chunkZ * DEFAULT_CHUNK_SIZE;

        localX = player.position.x - chunkOriginX;
        localZ = player.position.z - chunkOriginZ;

        maxSolidHeight = getChunkMaximumSolidHeight(chunk, localX, localZ);
        spawnBlock = getChunkBlock(chunk, localX, maxSolidHeight + 1, localZ);
        
        attemps++;
    }
    
    // make player feet touch the surface of ground
    player.position.y = maxSolidHeight + 1;

    if (player.inventory != NULL) {
        Inventory& inventory = *player.inventory;
        clearInventory(inventory);
    }
}

void updatePlayer(Player &player, Camera &camera, bool &doRender, std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &visibleChunks, int &chunksLoaded)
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
    int &swimIndex = player.swimIndex;

    double &lastMovementTime = player.lastMovementTime;
    double &elapsedMovementTime = player.elapsedMovementTime;

    double &lastSwimmingTime = player.lastSwimmingTime;
    double &elapsedSwimmingTime = player.elapsedSwimmingTime;

    double &lastHitTime = player.lastHit;
    double &elapsedHitTime = player.elapsedHit;

    bool &swimming = player.swimming;

    position = crouching ? camera.position - glm::vec3(0.0f, CROUCHING_OFFSET, 0.0f) : camera.position - glm::vec3(0.0f, STANDING_OFFSET, 0.0f);

    glm::vec3 currentVelocity = glm::vec3(0.0f);
    // check if player just started moving from rest
    if (isPlayerMoving(player, currentVelocity) && fabs(glm::length(previousVelocity)) < epsilon)
    {
        player.nextSwimSound = 0.5f;
        player.nextStepSoundTime = 0.2f;
        lastMovementTime = glfwGetTime();
        lastSwimmingTime = glfwGetTime();
        elapsedMovementTime = 0;
        elapsedSwimmingTime = 0;
        stepIndex = generateRandomPlayerAudioIndex(player, visibleChunks, STEP_INDEX, empty, empty, camera);
        
        if (swimming) {
            swimIndex = INDEX_HEAVY_SPLASH;
        }
    }

    // if the player is moving now and before frame then add last movement time
    else if (isPlayerMoving(player, currentVelocity) && fabs(glm::length(previousVelocity)) > epsilon)
    {

        if (swimming) {
            elapsedSwimmingTime = glfwGetTime() - lastSwimmingTime;
        }

        elapsedMovementTime = glfwGetTime() - lastMovementTime;
    }

    // if the player comes to a stop then reset the movement times and swimming times
    else if (!isPlayerMoving(player, currentVelocity) && fabs(glm::length(previousVelocity)) > epsilon)
    {
        lastMovementTime = glfwGetTime();
        elapsedMovementTime = 0.0f;
        lastSwimmingTime = glfwGetTime();
        elapsedSwimmingTime = 0.0f;

        doRender = true;
        stepIndex = generateRandomPlayerAudioIndex(player, visibleChunks, STEP_INDEX, empty, empty, camera);

        player.nextStepSoundTime = 0.2f;
    }

    addDebugText(player.debugWindow, "Current Pos: (%d,%d,%d) ", (int) position.x, (int) position.y, (int) position.z);
    addDebugText(player.debugWindow, "Last Pos: (%d,%d,%d) ", (int) positionLastFrame.x, (int) positionLastFrame.y, (int) positionLastFrame.z);

    addDebugText(player.debugWindow, "Current Velocity: (%.2f,%.2f,%.2f) ", currentVelocity.x, currentVelocity.y, currentVelocity.z);
    addDebugText(player.debugWindow, "Previous Velocity: (%.2f,%.2f,%.2f) ", previousVelocity.x, previousVelocity.y, previousVelocity.z);

    addDebugText(player.debugWindow, "Movement time elapsed: %.2lf seconds", elapsedMovementTime);
    addDebugText(player.debugWindow, "Last movement time: %.2lf seconds", lastMovementTime);

    addDebugText(player.debugWindow, "Step index: %d ", stepIndex);

    addDebugText(player.debugWindow, "Hit time elapsed: %d miliseconds", (int)(elapsedHitTime * 1000));
    addDebugText(player.debugWindow, "Last Hit time: %d miliseconds", (int)(lastHitTime * 1000));

    addDebugText(player.debugWindow, "Standing block: %d ", getPlayerStandingBlock(visibleChunks, player));
    addDebugText(player.debugWindow, "look at block: %d ", getPlayerLookBlock(player, camera, visibleChunks));

    addDebugText(player.debugWindow, "seed: %d ", player.seed);

    addDebugText(player.debugWindow, "speed: %.2f ", camera.speed);
    addDebugText(player.debugWindow, "alive: %s ", isPlayerAlive(player) ? "true" : "false");
    addDebugText(player.debugWindow, "Step index: %d ", player.stepIndex);

    addDebugText(player.debugWindow, "chunks: %d ", visibleChunks.size());
    addDebugText(player.debugWindow, "chunks rendered: %d \n", chunksLoaded);

    addDebugText(player.debugWindow,"swimming: %s \n",player.swimming ? "true":"false");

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
        else if (block == BLOCK_OAK_LOG || block == BLOCK_OAK_PLANKS || block == BLOCK_CRAFTING_TABLE)
        {
            lower = INDEX_WOOD_STEP0;
            upper = INDEX_WOOD_STEP5;
        }
        else if (block == BLOCK_AIR)
        {
            lower = INDEX_SILENCE;
            upper = INDEX_SILENCE;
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
        else if (block == BLOCK_OAK_LOG || block == BLOCK_OAK_PLANKS || block == BLOCK_CRAFTING_TABLE)
        {
            lower = INDEX_WOOD_DIG0;
            upper = INDEX_WOOD_DIG3;
        }
    }
};

// get the respected indices for audio once a player requests sound to be played based on their action
int generateRandomPlayerAudioIndex(Player &player, std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &chunks, int type,
                                   int &lowerBound, int &upperBound, Camera &camera)
{

    // block player is standing on and looking at
    int standingBlock = getPlayerStandingBlock(chunks, player);
    int lookAtBlock = getPlayerLookBlock(player, camera, chunks);

    // curent working block
    int block = 0;

    int lower = 0, upper = 0;

    if (type == STEP_INDEX)
    {
        block = standingBlock;
        getAudioOutputIndexBounds(type, block, lower, upper);
    }
    else if (type == HIT_INDEX)
    {
        block = lookAtBlock;
        getAudioOutputIndexBounds(type, block, lower, upper);
    }

    lowerBound = lower;
    upperBound = upper;

    if ((lower == INDEX_SILENCE) || (upper = INDEX_SILENCE))
        return INDEX_SILENCE;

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

// block ID of the block the player is looking at
int getPlayerLookBlock(Player &player, Camera &camera, std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &chunks)
{

    glm::vec3 hitPosition = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f);

    int index = -1;

    if (!performRayCast(camera, hitPosition, normal, chunks, index) || index == -1)
    {
        return BLOCK_AIR;
    }

    int worldX = floor(hitPosition.x);
    int Y = floor(hitPosition.y);
    int worldZ = floor(hitPosition.z);
    int chunkX = worldX / DEFAULT_CHUNK_SIZE;
    int chunkZ = worldZ / DEFAULT_CHUNK_SIZE;
    if (worldX < 0 && worldX % DEFAULT_CHUNK_SIZE != 0)
        --chunkX;
    if (worldZ < 0 && worldZ % DEFAULT_CHUNK_SIZE != 0)
        --chunkZ;
    int X = worldX - chunkX * DEFAULT_CHUNK_SIZE;
    int Z = worldZ - chunkZ * DEFAULT_CHUNK_SIZE;

    Chunk &chunk = chunks.at(glm::ivec2(chunkX, chunkZ));

    // get look at block ID
    int block = getChunkBlock(chunk, X, Y, Z);

    return block;
}

// block ID of the block the player is standing on
int getPlayerStandingBlock(std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &visibleChunks, Player &player)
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

    auto it = visibleChunks.find(glm::ivec2(chunkX, chunkZ));

    // chunk doesnt exist or player high up in air or in void so we return air
    if (it == visibleChunks.end())
    {
        // printf("chunk not visible \n");
        return BLOCK_AIR;
    }

    // printf("chunk is visible \n");
    Chunk &chunk = it->second;
    int block = getChunkBlock(chunk, localX, localY - 1, localZ);

    addDebugText(player.debugWindow, "Retrieved chunk pos: (%d,%d) ", chunk.chunkX, chunk.chunkZ);

    // for (int i = 0; i <= 10; i++)
    // {
    //     // printf("y = %d, block = %d \n",localY - i,getChunkBlock(chunk,localX,localY-i,localZ));
    // }
    // printf("\n");

    return block;
}

bool isPlayerAlive(Player &player)
{
    return player.health > 0.0f;
}

bool pickupItem(Player &player, int &ID, Block &droppedBlock, Item &droppedItem, bool &isBlock, unsigned int &terrainAtlas,
                unsigned int &itemAtlas, Camera& camera, int quantity)
{

    if (player.inventory == NULL)
        return false;

    Inventory &inventory = *player.inventory;

    int n = 1;

    Slot *slot = NULL;

    int stackSize = getItemStackSize(ID);

    int i = 0;

    while (quantity > 0)
    {
        // find next matching slot with block quantity lower than stack
        slot = findExistingStack(inventory, ID, n);

        if (slot != NULL)
        {
             // quantity remaining until full stack
            int remaining = abs(stackSize - slot->quantity);
            // constraint the added amount to remaining
            int added = std::min(quantity, remaining);
            // add the quantity tot he slot
            slot->quantity += added;
            // finally decrease added value from the quantity
            quantity -= added;

            if (quantity <= 0)
                return true;

            n++;
        }
        else
        {
             // if no matching slot not found then exit out of loop
            n = 1;
            break;
        }

        i++;
    }

    i = 0;

    while (quantity > 0)
    {
        slot = getNextFreeSlot(inventory, n);

        if (slot != NULL)
        {

             int added = std::min(quantity, stackSize);

            slot->quantity = added;
            slot->empty = false;
            slot->itemID = ID;
            slot->isBlock = isBlock;
            if (slot->isBlock)
            {
                slot->block = createBlockEx(terrainAtlas, ID, camera.position);
            }
            else
            {
                slot->item = createItemEx(itemAtlas, ID, camera.position);
            }

            slot->stackQuantity = stackSize;

            quantity -= added;

            if (quantity <= 0)
                return true;

            n++;
        }
        else
        {
 
            // if there is actually no space then dont pick up item
            n = 1;
            break;
        }

        i++;
    }

 
    return false;
}

