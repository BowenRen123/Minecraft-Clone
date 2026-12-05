#include "level.h"
#include <algorithm>
#include <stdio.h>
#include <utility>
#include <queue>
#include <string.h>
#include "shader.h"
#include "item.h"

std::unordered_set<glm::ivec2, Vec2Hash, Vec2Equal> dueUpdateChunks = {};

void linkChunkNeighbours(std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &chunks,
                         std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks, std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks,
                         int &seed, bool &doRender, int &viewDistance)
{
    // for (auto &[position, chunk] : chunks)
    // {
    //     chunk.left = chunk.right = chunk.front = chunk.back = nullptr;
    // }

    // max before: 114

    int counter = 0;

    for (auto &[position, chunk] : chunks)
    {
        for (auto &[position, other] : chunks)
        {

            if ((other.chunkX == chunk.chunkX - 1 && other.chunkZ == chunk.chunkZ) ||
                (other.chunkX == chunk.chunkX + 1 && other.chunkZ == chunk.chunkZ) ||
                (other.chunkX == chunk.chunkX && other.chunkZ == chunk.chunkZ + 1) ||
                other.chunkX == chunk.chunkX && other.chunkZ == chunk.chunkZ - 1)
            {
                if (other.chunkX == chunk.chunkX - 1 && other.chunkZ == chunk.chunkZ)
                {
                    chunk.left = &other;
                }

                if (other.chunkX == chunk.chunkX + 1 && other.chunkZ == chunk.chunkZ)
                {
                    chunk.right = &other;
                }

                if (other.chunkX == chunk.chunkX && other.chunkZ == chunk.chunkZ + 1)
                {
                    chunk.front = &other;
                }

                if (other.chunkX == chunk.chunkX && other.chunkZ == chunk.chunkZ - 1)
                {
                    chunk.back = &other;
                }
            }
        }
    }
}

Level generateNewlevel(DebugWindow &debugWindow, Inventory &inventory, bool developer)
{

    Level level = {};
    // generate seed for new level
    int seed = rand();
    // initialise chunks
    std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> chunks;

    // printf("spawnY = %.2f \n",spawnY);

    Player player = {};

    player.positionLastFrame = player.position;
    player.onGround = true;
    player.crouching = false;
    player.previousVelocity = glm::vec3(0.0f); // set player to idle
    player.debugWindow = debugWindow;
    player.seed = seed;
    player.inventory = &inventory;

    spawnPlayer(player, chunks, seed, level.placedBlocks, level.brokenBlocks);

    glm::vec3 cameraPosition = glm::vec3(player.position.x, player.position.y + STANDING_OFFSET, player.position.z);

    level.camera = initCamera(DEFAULT_YAW, -45.0f, DEFAULT_SPEED, DEFAULT_SENSITIVITY, cameraPosition);

    if (developer)
    {
        level.camera.speed = 10 * DEFAULT_SPEED;
    }

    level.player = player;
    level.seed = seed;
    level.chunks = chunks;
    level.debugWindow = debugWindow;

    return level;
}

// load generates that havent been loaded around the camera
bool loadChunks(std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &chunks, int &cameraChunkX, int &cameraChunkZ,
                int &spawnRadius, std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks, std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks, int &seed,
                glm::mat4 &projectionView, glm::ivec2 &addedPosition, bool &doRender)
{

    Chunk *chunkRef = nullptr;

    for (int x = -spawnRadius; abs(x) <= spawnRadius; x += 1)
    {
        for (int z = -spawnRadius; abs(z) <= spawnRadius; z += 1)
        {
            // world chunk coordinates
            int spawnX = cameraChunkX + x;
            int spawnZ = cameraChunkZ + z;

            glm::ivec2 spawnPosition = glm::ivec2(spawnX, spawnZ);

            // distance to the camera squared
            int distance = x * x + z * z;

            // skip any chunks outside the spawn circke
            Chunk c = {.chunkX = spawnX, .chunkZ = spawnZ};
            if (distance > spawnRadius * spawnRadius)
            {
                continue;
            }

            // if the chunk doesnt exist, then generate a new one or use an existing empty one
            if (!doesChunkExist(chunks, spawnPosition, chunkRef))
            {
                float start = glfwGetTime();
                chunks.emplace(spawnPosition, generateChunkMesh(spawnX, spawnZ, seed, placedBlocks, brokenBlocks, true));
                float end = glfwGetTime();

                float delta = end - start;

                addedPosition = spawnPosition;
                return true;
            }
        }
    }

    return false;
}

// delete any chunks that are invisible or far awway from the camera
bool unloadChunks(std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &chunks, int &cameraChunkX, int &cameraChunkZ, int &spawnRadius,
                  glm::mat4 &viewProjection, glm::ivec2 &removedPosition, bool &doRender)
{
    std::vector<glm::ivec2> positions = {};

    bool removed = false;

    for (auto it = chunks.begin(); it != chunks.end(); it++)
    {
        const glm::ivec2 &position = it->first;
        Chunk &chunk = it->second;

        int x = position.x - cameraChunkX;
        int z = position.y - cameraChunkZ;

        // distance between chunk and camera
        int distance = x * x + z * z;

        // remove invisible chunks to the camera
        if (distance > spawnRadius * spawnRadius)
        {
            chunk.visible = false;
            chunk.free = true;

            positions.push_back(position);
            deleteChunkMesh(chunk);
            removedPosition = position;
            removed = true;
            doRender = true;
            break;
        }
    }

    for (const auto &position : positions)
    {
        chunks.erase(position);
    }

    return !positions.empty();
}

void updateChunks(std::unordered_map<glm::ivec2, Chunk, Vec2Hash, Vec2Equal> &chunks,
                  std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks, std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks, int &seed)
{
}

void updateLevelMeshes(Level &level, int &viewDistance, glm::mat4 &projectionView)
{
    Camera &camera = level.camera;
    auto &chunks = level.chunks;
    bool &doRender = level.doRender;
    int &seed = level.seed;

    auto &placedBlocks = level.placedBlocks;
    auto &brokenBlocks = level.brokenBlocks;

    int cameraChunkX = floor((float)camera.position.x / (float)DEFAULT_CHUNK_SIZE);
    int cameraChunkZ = floor((float)camera.position.z / (float)DEFAULT_CHUNK_SIZE);

    // chunk spawn radius relative to camera
    int spawnRadius = abs(viewDistance);

    glm::vec3 &front = camera.front;

    int dx = glm::sign(camera.direction.x);
    int dz = glm::sign(camera.direction.z);

    bool firstLink = !level.chunkNeighboursLinked;
    glm::ivec2 addedPosition(0);
    glm::ivec2 removedPosition(0);

    bool added = loadChunks(chunks, cameraChunkX, cameraChunkZ, spawnRadius, placedBlocks, brokenBlocks, seed, projectionView, addedPosition,
                            doRender);
    bool removed = unloadChunks(chunks, cameraChunkX, cameraChunkZ, spawnRadius, projectionView, removedPosition, doRender);

    // link the nieghbours when chunks change to save performance
    // if (added || removed)
    // {
    // linkChunkNeighbours(chunks, placedBlocks, brokenBlocks, seed, doRender,viewDistance);
    // }
}

void updateLevel(Level &level, int &viewDistance, glm::mat4 &projectionView,
                 float &dt,unsigned int& terrainAtlas,unsigned int& itemAtlas)
{
    bool &doRender = level.doRender;

    updateLevelMeshes(level, viewDistance, projectionView);

    Player &player = level.player;
    Camera &camera = level.camera;
    auto &visibleChunks = level.chunks;
    int &chunksLoaded = level.chunksRendered;

    auto &droppedItems = level.droppedItems;

    updatePlayer(player, camera, doRender, visibleChunks, chunksLoaded);
    
    // pickup nearby dropped items
    float pickupRadius = 1.5f;

    for (auto it = droppedItems.begin(); it != droppedItems.end();)
    {
        DroppedItem &dropped = it->second;
        float distance = glm::distance(player.position, dropped.position);

        // if pickup fails then dont delete the item from the world

        if (distance < pickupRadius)
        {

            if (!pickupItem(player, dropped.ID, dropped.block, dropped.item, dropped.isBlock,
            terrainAtlas,itemAtlas,camera))
            {       
                ++it;
                updateDroppedItem(dropped, dt);
                continue;
            }

            it = droppedItems.erase(it);
            continue;
        }

        updateDroppedItem(dropped, dt);
        it++;
    }
}

void disposeLevelResources(Level &level)
{

    for (auto &[position, item] : level.droppedItems)
    {
        removeDroppedItem(item);
    }

    for (auto &[position, chunk] : level.chunks)
    {
        deleteChunkMesh(chunk);
    }
}

// draw the whole scene
void drawLevel(Level &level, Camera &camera, int &viewDistance, glm::mat4 &projection, glm::mat4 &view,
               int &shader, bool &inMenu)
{

    float maxTime = 0.0f;
    float minTime = 0.0f;

    int chunksRendered = 0;
    int threshold = 5;

    int cameraChunkX = floor(camera.position.x / DEFAULT_CHUNK_SIZE);
    int cameraChunkZ = floor(camera.position.z / DEFAULT_CHUNK_SIZE);

    // fade the scene when inventory opens
    setUniformBool(shader, "inventoryOpen", inMenu);

    // draw the chunks
    for (auto &[position, chunk] : level.chunks)
    {
        int dx = position.x - cameraChunkX;
        int dy = position.y - cameraChunkZ;

        int distance = dx * dx + dy * dy;

        bool chunkInSpawnRadius = distance <= viewDistance * viewDistance;

        if (chunk.visible && chunkInFrustrum(chunk, projection * view) && !chunk.free && chunkInSpawnRadius)
        {
            float start = glfwGetTime();
            drawChunk(shader, chunk, view, projection);
            float end = glfwGetTime();

            float delta = end - start;

            maxTime = std::max(maxTime, delta);
            minTime = std::min(minTime, delta);

            chunksRendered++;
        }
    }

    level.chunksRendered = chunksRendered;

    // draw the dropped items
    for (auto &[position, item] : level.droppedItems)
    {
        drawItem(item, camera, projection, shader);
    }
}