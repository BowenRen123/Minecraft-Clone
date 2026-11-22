#pragma once
#include "chunk.h"
#include "camera.h"
#include "player.h"
#include "unordered_map"
#include "debug.h"

#include "shared_constants.h"


struct Level {
    std::vector<Chunk> chunks = {}; // chunks visible to the camera
    Camera camera = {}; // camera of that level
    int seed = 0; 

    Player player = {}; // player 
    bool doRender = false; // render the level or skip it

    // block id to block position in world space of placed and broken blocks 
    // ensure that the changes to these brokens are reflected when chunks are regenerated
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal> placedBlocks = {};
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal> brokenBlocks = {}; 

    DebugWindow debugWindow = {};
};

Level generateNewlevel(DebugWindow& debugWindow);
void updateLevel(Level& level);
void updateLevelMeshes(Level& level);

void disposeLevelResources(Level& level);
void saveLevel();
void loadLevel();
