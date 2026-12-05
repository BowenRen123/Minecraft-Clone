#pragma once
#include "chunk.h"
#include "camera.h"
#include "player.h"
#include "unordered_map"
#include "debug.h"

#include "shared_constants.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "dropped_item.h"

struct Level {
    std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal> chunks = {}; // chunks visible to the camera
    Camera camera = {}; // camera of that level
    int seed = 0; 

    Player player = {}; // player 
    bool doRender = false; // render the level or skip it

    // block id to block position in world space of placed and broken blocks 
    // ensure that the changes to these brokens are reflected when chunks are regenerated
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal> placedBlocks = {};
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal> brokenBlocks = {}; 

    DebugWindow debugWindow = {};
        
    bool chunkNeighboursLinked = false;

    int chunksRendered = 0;

    std::unordered_map<glm::vec3,DroppedItem,Vec3Hash,Vec3Equal> droppedItems = {};
};

Level generateNewlevel(DebugWindow& debugWindow,Inventory& inventory,bool developer=false);
void updateLevel(Level &level, int &viewDistance, glm::mat4 &projectionView,
                 float &dt,unsigned int& terrainAtlas,unsigned int& itemAtlas);
void updateLevelMeshes(Level& level,int& viewDistance,glm::mat4& viewProjection);

void disposeLevelResources(Level& level);
void saveLevel();
void loadLevel();
void linkChunkNeighbours(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,
    std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks, std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks,
int& seed,int& viewDistance);

bool loadChunks(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,int& cameraChunkX,int& cameraChunkZ,
int& spawnRadius,std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal>& placedBlocks,std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal>& brokenBlocks,int& seed,glm::mat4& projectionView,bool& doRender);
void unloadChunks(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,int& cameraChunkX,int& cameraChunkZ,int& spawnRadius,glm::mat4& viewProjection,bool& doRender);
void updateLevel(Level &level, int &viewDistance, glm::mat4 &projectionView,
                 float &dt,unsigned int& terrainAtlas,unsigned int& itemAtlas);

void drawLevel(Level& level,Camera& camera,int& viewDistance,glm::mat4& projection,glm::mat4& view,
int& shader,bool& inMenu);