#include "raycast.h"
#include "block.h"
#include "shared_constants.h"

#include <cmath>
#include <limits>

bool isBlockSolid(Chunk& chunk, int blockX, int blockY, int blockZ, glm::vec3& hitPosition) {
    // Blocks occupy [x, x + 1], [y, y + 1], [z, z + 1].
    // floor division is needed because C++ integer division rounds toward zero.
    int chunkX = blockX / DEFAULT_CHUNK_SIZE;
    int chunkZ = blockZ / DEFAULT_CHUNK_SIZE;
    if (blockX < 0 && blockX % DEFAULT_CHUNK_SIZE != 0) --chunkX;
    if (blockZ < 0 && blockZ % DEFAULT_CHUNK_SIZE != 0) --chunkZ;

    if (chunk.chunkX != chunkX || chunk.chunkZ != chunkZ) {
        return false;
    }

    const int localX = blockX - chunkX * DEFAULT_CHUNK_SIZE;
    const int localZ = blockZ - chunkZ * DEFAULT_CHUNK_SIZE;
    if (getChunkBlock(chunk, localX, blockY, localZ) == BLOCK_AIR
    || getChunkBlock(chunk,localX,blockY,localZ) == BLOCK_WATER) {
        return false;
    }

    // Return the integer world-space lower corner of the hit block.
    hitPosition = glm::vec3(blockX, blockY, blockZ);
    return true;    
}

bool performRayCast(Camera& camera, glm::vec3& hitPosition, glm::vec3& normal,
                    std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks, int& index) {
    const glm::vec3 direction = glm::normalize(camera.front);
    const glm::vec3 origin = camera.position;
    const float infinity = std::numeric_limits<float>::infinity();
    const float maxDistance = 15.0f;

    int cellX = std::floor(origin.x);
    int cellY = std::floor(origin.y);
    int cellZ = std::floor(origin.z);

    const int stepX = (direction.x > 0.0f) - (direction.x < 0.0f);
    const int stepY = (direction.y > 0.0f) - (direction.y < 0.0f);
    const int stepZ = (direction.z  > 0.0f) - (direction.z < 0.0f);

    const float deltaX = stepX == 0 ? infinity : std::fabs(1.0f / direction.x);
    const float deltaY = stepY == 0 ? infinity : std::fabs(1.0f / direction.y);
    const float deltaZ = stepZ == 0 ? infinity : std::fabs(1.0f / direction.z);

    float nextX = stepX > 0 ? (cellX + 1.0f - origin.x) / direction.x
                : stepX < 0 ? (origin.x - cellX) / -direction.x : infinity;
    float nextY = stepY > 0 ? (cellY + 1.0f - origin.y) / direction.y
                : stepY < 0 ? (origin.y - cellY) / -direction.y : infinity;
    float nextZ = stepZ > 0 ? (cellZ + 1.0f - origin.z) / direction.z
                : stepZ < 0 ? (origin.z - cellZ) / -direction.z : infinity;

    float distance = 0.0f;
    normal = glm::vec3(0.0f);
    index = -1;

    while (distance <= maxDistance) {
        int chunkIndex = 0;
        for (auto& [position,chunk] : chunks) {
            if (isBlockSolid(chunk, cellX, cellY, cellZ, hitPosition)) {
                index = chunkIndex;
                return true;
            }
            ++chunkIndex;
        }

        distance = std::min(nextX, std::min(nextY, nextZ));
        const float tieEpsilon = 1e-6f;
        const bool crossX = nextX <= distance + tieEpsilon;
        const bool crossY = nextY <= distance + tieEpsilon;
        const bool crossZ = nextZ <= distance + tieEpsilon;

        // Advance every axis crossed at the same ray distance. Otherwise the
        // intermediate side cells at an edge/corner can be reported as hits.
        if (crossX) {
            cellX += stepX;
            nextX += deltaX;
        }
        if (crossY) {
            cellY += stepY;
            nextY += deltaY;
        }
        if (crossZ) {
            cellZ += stepZ;
            nextZ += deltaZ;
        }

        // For placement, use one deterministic face when the ray crosses an
        // edge or corner exactly.
        if (crossX)
            normal = glm::vec3(-stepX, 0.0f, 0.0f);
        else if (crossY)
            normal = glm::vec3(0.0f, -stepY, 0.0f);
        else
            normal = glm::vec3(0.0f, 0.0f, -stepZ);
    }

    return false;
}
