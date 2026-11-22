#include "level.h"
#include <algorithm>
#include <stdio.h>


Level generateNewlevel(DebugWindow& debugWindow) {
    
    Level level = {};
    // generate seed for new level
    int seed = rand();
    // initialise chunks
    std::vector<Chunk> chunks;

    chunks.push_back(generateChunkMesh(0, 0, seed,level.placedBlocks,level.brokenBlocks));
    // spawn location of the top block
    int spawnY = chunks.back().heightMap[10][10];
    
    // printf("spawnY = %.2f \n",spawnY);

    Player player = {};

    player.position = glm::vec3(10.0f,spawnY + 1,10.0f);
    
    player.positionLastFrame = player.position;
    player.onGround = true;
    player.crouching = false;
    player.previousVelocity = glm::vec3(0.0f); // set player to idle
    player.debugWindow = debugWindow;
    
    glm::vec3 cameraPosition = glm::vec3(player.position.x,player.position.y + STANDING_OFFSET,player.position.z);
    
    level.camera = initCamera(DEFAULT_YAW, -45.0f, DEFAULT_SPEED, DEFAULT_SENSITIVITY, cameraPosition);
    
    level.player = player;
    level.seed = seed;
    level.chunks = chunks;
    level.debugWindow = debugWindow;

    return level;
}

void updateLevelMeshes(Level& level) {
    Camera& camera = level.camera;
    std::vector<Chunk>& chunks = level.chunks;
    bool& doRender = level.doRender;
    int& seed = level.seed;

    auto& placedBlocks = level.placedBlocks;
    auto& brokenBlocks = level.brokenBlocks;

    int cameraChunkX = floor((float)camera.position.x / (float)DEFAULT_CHUNK_SIZE);
    int cameraChunkZ = floor((float)camera.position.z / (float)DEFAULT_CHUNK_SIZE);

    // chunk spawn radius relative to camera
    int spawnRadius = 1;
    

    // remove any chunks too far from camera
    for (auto it = chunks.begin(); it != chunks.end();)
    {
        Chunk& chunk = *it;

        int deltaX = abs(chunk.chunkX - cameraChunkX);
        int deltaZ = abs(chunk.chunkZ - cameraChunkZ);

        if (deltaX > spawnRadius + 1 || deltaZ > spawnRadius + 1)
        {
            deleteChunkMesh(chunk);
            it = chunks.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // generate chunks aroaund camera if needed
    for (int x = -spawnRadius; x <= spawnRadius; x++)
    {
        for (int z = -spawnRadius; z <= spawnRadius; z++)
        {

            auto it = std::find_if(chunks.begin(), chunks.end(), [cameraChunkX, cameraChunkZ, x, z](const Chunk &c)
                                   { return c.chunkX == cameraChunkX + x && c.chunkZ == cameraChunkZ + z; });

            // Generate one missing chunk synchronously on the main thread.
            if (it == chunks.end())
            {
                chunks.push_back(generateChunkMesh(cameraChunkX + x, cameraChunkZ + z, seed,placedBlocks,brokenBlocks));
                doRender = true;
                return;
            }
        }
    }
}

void updateLevel(Level& level) {
    bool& doRender = level.doRender;

    updateLevelMeshes(level);

    Player& player = level.player;
    Camera& camera = level.camera; 
    std::vector<Chunk>& visibleChunks = level.chunks;

    updatePlayer(player,camera,doRender,visibleChunks);
}


void disposeLevelResources(Level& level) {
    for (Chunk &chunk : level.chunks)
    {
        deleteChunkMesh(chunk);
    }


}
