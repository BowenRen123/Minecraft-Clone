#pragma once

#include "Camera.h"
#include "glm/glm.hpp"
#include "Block.h"
#include "Chunk.h"
#include <vector>

// get the position of block the ray hits using ray casting 
bool performRayCast(Camera& camera,glm::vec3& hitPosition,glm::vec3& normal,std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,int& index);
bool isBlockSolid(Chunk& chunk,int x,int y,int z,glm::vec3& hitPosition);
bool inRange(float min,float max,float target);

