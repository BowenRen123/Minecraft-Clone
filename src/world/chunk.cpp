#include "chunk.h"
#include "shared_constants.h"
#include "camera.h"
#include "shader.h"
#include "FastNoiseLite.h"
#include <unordered_map>
#include <algorithm>
#include <utility>
#include "glm/glm.hpp"

const int DIR_LEFT = 0;
const int DIR_RIGHT = 1;
const int DIR_UP = 2;
const int DIR_DOWN = 3;
const int DIR_FORWARD = 4;
const int DIR_BACKWARD = 5;

NoiseMap noiseMap = {0};
void initNoiseSystems(int seed, bool load)
{
    FastNoiseLite treeNoise;
    FastNoiseLite caveNoise;
    FastNoiseLite heightNoise;

    if (load)
    {
        treeNoise.SetSeed(seed);
        treeNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
        treeNoise.SetFractalOctaves(4.0f);
        treeNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
        treeNoise.SetFractalLacunarity(2.0f);
        treeNoise.SetFractalGain(0.5f);
        treeNoise.SetFrequency(0.015f);

        // spawn caves
        caveNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
        caveNoise.SetSeed(seed);
        caveNoise.SetFrequency(0.08f);

        // height noise
        heightNoise.SetSeed(seed);
        heightNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
        heightNoise.SetFractalOctaves(16.0f);
        heightNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
        heightNoise.SetFractalLacunarity(2.0f);
        heightNoise.SetFractalGain(0.5f);

        noiseMap.treeNoise = treeNoise;
        noiseMap.heightNoise = heightNoise;
        noiseMap.caveNoise = caveNoise;
    }
    else
    {
        noiseMap.treeNoise.SetSeed(seed);
        noiseMap.caveNoise.SetSeed(seed);
        noiseMap.heightNoise.SetSeed(seed);
    }
}

// gets the neighbour of the block with block coordinates x,y relative to chunk
// with a specific direction
int isNeighbouringBlockAir(Chunk &chunk, int x, int y, int z, int direction)
{
    // if the block is at chunk boundary then get block of neighbour chunk opposite to that

    Chunk &old = chunk;
    Chunk *current = &chunk;

    int dx = 0;
    int dy = 0;
    int dz = 0;

    if (direction == DIR_LEFT)
    {
        dx = -1;
    }
    else if (direction == DIR_RIGHT)
    {
        dx = 1;
    }

    if (direction == DIR_UP)
    {
        dy = 1;
    }
    else if (direction == DIR_DOWN)
    {
        dy = -1;
    }
    else if (direction == DIR_FORWARD)
    {
        dz = 1;
    }
    else if (direction == DIR_BACKWARD)
    {
        dz = -1;
    }

    x += dx;

    if (x >= DEFAULT_CHUNK_SIZE)
    {
        if (current->right != NULL)
        {
            current = current->right;
            x = 0;
        }
        else
        {
            return true;
        }
    }
    else if (x < 0)
    {
        if (current->left != NULL)
        {
            current = current->left;
            x = DEFAULT_CHUNK_SIZE - 1;
        }
        else
        {
            return true;
        }
    }

    y += dy;

    if (y >= DEFAULT_CHUNK_HEIGHT)
    {

        return true;
    }
    else if (y < 0)
        return false;

    z += dz;

    if (z >= DEFAULT_CHUNK_SIZE)
    {
        if (current->front != NULL)
        {
            current = current->front;
            z = 0;
        }
        else
        {
            return true;
        }
    }
    else if (z < 0)
    {
        if (current->back != NULL)
        {
            current = current->back;
            z = DEFAULT_CHUNK_SIZE - 1;
        }
        else
        {
            return true;
        }
    }

    int block = getChunkBlock(*current, x, y, z);

    return block == BLOCK_AIR;
}

int getNeighbourBlock(Chunk &chunk, int x, int y, int z, int direction)
{
    // if the block is at chunk boundary then get block of neighbour chunk opposite to that

    Chunk &old = chunk;
    Chunk *current = &chunk;

    int dx = 0;
    int dy = 0;
    int dz = 0;

    if (direction == DIR_LEFT)
    {
        dx = -1;
    }
    else if (direction == DIR_RIGHT)
    {
        dx = 1;
    }

    if (direction == DIR_UP)
    {
        dy = 1;
    }
    else if (direction == DIR_DOWN)
    {
        dy = -1;
    }
    else if (direction == DIR_FORWARD)
    {
        dz = 1;
    }
    else if (direction == DIR_BACKWARD)
    {
        dz = -1;
    }

    x += dx;

    if (x >= DEFAULT_CHUNK_SIZE)
    {
        if (current->right != NULL)
        {
            current = current->right;
            x = 0;
        }
        else
        {
            return BLOCK_AIR;
        }
    }
    else if (x < 0)
    {
        if (current->left != NULL)
        {
            current = current->left;
            x = DEFAULT_CHUNK_SIZE - 1;
        }
        else
        {
            return BLOCK_AIR;
        }
    }

    y += dy;

    if (y >= DEFAULT_CHUNK_HEIGHT)
    {

        return BLOCK_AIR;
    }
    else if (y < 0)
        return BLOCK_AIR;

    z += dz;

    if (z >= DEFAULT_CHUNK_SIZE)
    {
        if (current->front != NULL)
        {
            current = current->front;
            z = 0;
        }
        else
        {
            return BLOCK_AIR;
        }
    }
    else if (z < 0)
    {
        if (current->back != NULL)
        {
            current = current->back;
            z = DEFAULT_CHUNK_SIZE - 1;
        }
        else
        {
            return BLOCK_AIR;
        }
    }

    int block = getChunkBlock(*current, x, y, z);
    
    return block;
}

int isNeighbouringBlockWater(Chunk &chunk, int x, int y, int z, int direction)
{

    int dx = 0;
    int dy = 0;
    int dz = 0;

    Chunk *current = &chunk;

    if (direction == DIR_LEFT)
    {
        dx = -1;
    }
    else if (direction == DIR_RIGHT)
    {
        dx = 1;
    }

    if (direction == DIR_UP)
    {
        dy = 1;
    }
    else if (direction == DIR_DOWN)
    {
        dy = -1;
    }

    if (direction == DIR_FORWARD)
    {
        dz = 1;
    }
    else if (direction == DIR_BACKWARD)
    {
        dz = -1;
    }

    x += dx;

    if (x >= DEFAULT_CHUNK_SIZE)
    {
        if (current->right != NULL)
        {
            current = current->right;
            x = 0;
        }
        else
        {
            return false;
        }
    }
    else if (x < 0)
    {
        if (current->left != NULL)
        {
            current = current->left;
            x = DEFAULT_CHUNK_SIZE - 1;
        }
        else
        {
            return false;
        }
    }

    y += dy;

    if (y < 0 || y >= DEFAULT_CHUNK_HEIGHT)
    {
        return false;
    }

    z += dz;

    if (z >= DEFAULT_CHUNK_SIZE)
    {
        if (current->front != NULL)
        {
            current = current->front;
            z = 0;
        }
        else
        {
            return false;
        }
    }
    else if (z < 0)
    {
        if (current->back != NULL)
        {
            current = current->back;
            z = DEFAULT_CHUNK_SIZE - 1;
        }
        else
        {
            return false;
        }
    }

    // x, y and z already include the direction offset and any chunk-boundary
    // adjustment above. Applying dx/dy/dz again can index outside the array.
    int block = getChunkBlock(*current, x, y, z);

    return block == BLOCK_WATER;
}

// get the uv coordinates for all faces of the block 
void getBlockCompleteTexCoord(int block,
float& uTop,float& vTop,float& uBottom,float& vBottom,float& uLeft,float& vLeft,float& uRight,float& vRight,
float& uFront,float& vFront,float& uBack,float& vBack) {
    getBlockFaceTexCoord(block, uTop, vTop);

    uLeft = uRight = uFront = uBack = uBottom = uTop;
    vLeft = vRight = vFront = vBack = vBottom = vTop;


    // load dirt + sides of grass to render whole grass block
    if (block == BLOCK_GRASS)
    {
        getBlockFaceTexCoord(BLOCK_GRASS_SIDE, uLeft, vLeft);
        uRight = uFront = uBack = uLeft;
        vRight = vFront = vBack = vLeft;
        getBlockFaceTexCoord(BLOCK_DIRT, uBottom, vBottom);
        // load oak logs' top and sides to render whole oak log block
    }
    else if (block == BLOCK_OAK_LOG)
    {
        getBlockFaceTexCoord(BLOCK_OAK_LOG_SIDE, uLeft, vLeft);
        uRight = uFront = uBack = uLeft;
        vRight = vFront = vBack = vLeft;
    } else if (block == BLOCK_CRAFTING_TABLE) {
        // load crafting tables 2 distinct side faces and bottom to render whole crafting table
        getBlockFaceTexCoord(BLOCK_CRAFTING_TABLE_SIDE1, uLeft, vLeft);
        uRight = uLeft;
        vRight = vLeft;

        getBlockFaceTexCoord(BLOCK_CRAFTING_TABLE_SIDE2, uBack, vBack);
        uFront = uBack;
        vFront = vBack;

        getBlockFaceTexCoord(BLOCK_OAK_PLANKS, uBottom,vBottom);
    }
}

// get the bottom left u,v code of texture inside its terrain atlas based on block code number
void getBlockFaceTexCoord(int blockNumber, float &u, float &v)
{

    if (blockNumber == BLOCK_AIR)
    {
        u = 1.0f;
        v = 1.0f;
    }

    else if (blockNumber == BLOCK_DIRT)
    {
        u = 0.1250f;
        v = 0.9375f;
    }

    else if (blockNumber == BLOCK_PLAINSTONE)
    {
        u = 0.0625f;
        v = 0.9375f;
    }

    else if (blockNumber == BLOCK_COBBLESTONE)
    {
        u = 0.0000f;
        v = 0.8750f;
    }

    else if (blockNumber == BLOCK_BEDROCK)
    {
        u = 0.0625f;
        v = 0.8750f;
    }

    else if (blockNumber == BLOCK_GRASS_SIDE)
    {
        u = 0.1875f;
        v = 0.9375f;
    }
    else if (blockNumber == BLOCK_GRASS)
    {
        u = 0.0f;
        v = 0.9375f;
    }
    else if (blockNumber == BLOCK_OAK_LOG)
    {
        u = 0.3125f;
        v = 0.8750f;
    }
    else if (blockNumber == BLOCK_OAK_LOG_SIDE)
    {
        u = 0.2500f;
        v = 0.8750f;
    }
    else if (blockNumber == BLOCK_LEAVES_FANCY)
    {
        u = 0.2500f;
        v = 0.7500f;
    }
    else if (blockNumber == BLOCK_LEAVES_FAST)
    {
        u = 0.3125f;
        v = 0.7500f;
    }
    else if (blockNumber == BLOCK_WATER)
    {
        u = 0.8125f;
        v = 0.1875f;
    } else if (blockNumber == BLOCK_OAK_PLANKS) {
        u = 0.2500f;
        v = 0.9375f;
    } else if (blockNumber == BLOCK_CRAFTING_TABLE) {
        u = 0.6875f;	
        v = 0.8125f;
    } else if (blockNumber == BLOCK_CRAFTING_TABLE_SIDE1) {
        u = 0.6875f;
        v = 0.7500f;
    } else if (blockNumber == BLOCK_CRAFTING_TABLE_SIDE2) {
        u = 0.7500f;
        v = 0.7500f;
    }
}

void addBlockToChunk(Chunk &chunk, int block, int x, int y, int z, int axis, float u, float v)
{
    // height offset to allow for continuos height positions in chunk
    float offset = getChunkBlockHeightOffset(chunk, x, y, z);

    float uCubeTop = 0.0f, vCubeTop = 0.0f;
    float uCubeLeft = 0.0f, vCubeLeft = 0.0f;
    float uCubeRight = 0.0f, vCubeRight = 0.0f;
    float uCubeFront = 0.0f, vCubeFront = 0.0f;
    float uCubeBack = 0.0f,vCubeBack = 0.0f;
    float uCubeBottom = 0.0f, vCubeBottom = 0.0f;
    
    // get the texture coordinates for all faces of the block 
    getBlockCompleteTexCoord(block,uCubeTop,vCubeTop,
                                    uCubeBottom,vCubeBottom,
                                    uCubeLeft,vCubeLeft,
                                    uCubeRight,vCubeRight,
                                    uCubeFront,vCubeFront,
                                    uCubeBack,vCubeBack);

    // float additional u,v just to multiple textures onto one block eg. grass
    bool forceBlockCull = getChunkBlock(chunk, x, y, z, true) > CULL_BLOCK;


    // get all the neighbouring blocks
    int leftBlock = getNeighbourBlock(chunk,x,y,z,DIR_LEFT);
    int rightBlock = getNeighbourBlock(chunk,x,y,z,DIR_RIGHT);
    int forwardBlock = getNeighbourBlock(chunk,x,y,z,DIR_FORWARD);
    int backBlock = getNeighbourBlock(chunk,x,y,z,DIR_BACKWARD);
    int topBlock = getNeighbourBlock(chunk,x,y,z,DIR_UP);
    int bottomBlock = getNeighbourBlock(chunk,x,y,z,DIR_DOWN);
 
    bool isLeftWaterOnEdge = x == 0 && block == BLOCK_WATER;
    bool isRightWaterOnEdge = x == DEFAULT_CHUNK_SIZE - 1 && block == BLOCK_WATER;
    bool isFrontWaterOnEdge = z == DEFAULT_CHUNK_SIZE - 1 && block == BLOCK_WATER;
    bool isBackWaterOnEdge = z == 0 && block == BLOCK_WATER;

    // left neighbour
    if (((leftBlock == BLOCK_AIR) ||
         (leftBlock == BLOCK_WATER && block != BLOCK_WATER)) &&
        (((axis & CULL_NEGATIVE_X_AXES) != CULL_NEGATIVE_X_AXES) || !forceBlockCull))
    {
        if (!isLeftWaterOnEdge)
        {

            unsigned int baseIndex = chunk.vertices.size();

            chunk.vertices.push_back(glm::vec3(x, y + offset, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeLeft, vCubeLeft));

            chunk.vertices.push_back(glm::vec3(x, y + offset, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeLeft + tileWidth, vCubeLeft));

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeLeft + tileWidth, vCubeLeft + tileHeight));

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeLeft, vCubeLeft + tileHeight));

            chunk.indices.push_back(baseIndex);
            chunk.indices.push_back(baseIndex + 1);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 3);
            chunk.indices.push_back(baseIndex);
        }
    }

    // right neighbour block
    if ((rightBlock == BLOCK_AIR ||
         (rightBlock == BLOCK_WATER && block != BLOCK_WATER)) &&
        (((axis & CULL_POSITIVE_X_AXES) != CULL_POSITIVE_X_AXES) || !forceBlockCull))
    {
        if (!isRightWaterOnEdge)
        {

            unsigned int baseIndex = chunk.vertices.size();

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeRight, vCubeRight));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeRight + tileWidth, vCubeRight));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeRight + tileWidth, vCubeRight + tileHeight));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeRight, vCubeRight + tileHeight));

            chunk.indices.push_back(baseIndex);
            chunk.indices.push_back(baseIndex + 1);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 3);
            chunk.indices.push_back(baseIndex);
        }
    }

    // forward neighbour block
    if ((forwardBlock == BLOCK_AIR ||
         (forwardBlock == BLOCK_WATER && block != BLOCK_WATER)) &&
        (((axis & CULL_POSITIVE_Z_AXES) != CULL_POSITIVE_Z_AXES) || !forceBlockCull))
    {
        if (!isFrontWaterOnEdge)
        {

            unsigned int baseIndex = chunk.vertices.size();

            chunk.vertices.push_back(glm::vec3(x, y + offset, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeFront, vCubeFront));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeFront + tileWidth, vCubeFront));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeFront + tileWidth, vCubeFront + tileHeight));

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeFront, vCubeFront + tileHeight));

            chunk.indices.push_back(baseIndex + 0);
            chunk.indices.push_back(baseIndex + 1);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 3);
            chunk.indices.push_back(baseIndex + 0);
        }
    }

    // backward neighbour block
    if ((backBlock == BLOCK_AIR ||
         (backBlock == BLOCK_WATER && block != BLOCK_WATER))

        && (((axis & CULL_NEGATIVE_Z_AXES) != CULL_NEGATIVE_Z_AXES) || !forceBlockCull))
    {
        if (!isBackWaterOnEdge)
        {
            unsigned int baseIndex = chunk.vertices.size();

            chunk.vertices.push_back(glm::vec3(x, y + offset, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeBack, vCubeBack));

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeBack, vCubeBack + tileHeight));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeBack + tileWidth, vCubeBack + tileHeight));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeBack + tileWidth, vCubeBack));

            chunk.indices.push_back(baseIndex);
            chunk.indices.push_back(baseIndex + 1);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 3);
            chunk.indices.push_back(baseIndex);
        }
    }

    // top neighbour block
    if ((topBlock == BLOCK_AIR ||
         (topBlock == BLOCK_WATER && block != BLOCK_WATER)) &&
        (((axis & CULL_POSITIVE_Y_AXES) != CULL_POSITIVE_Y_AXES) || !forceBlockCull))
    {

        // draw culled face permutation for non water blocks to save performance
        if (true)
        {
            unsigned int baseIndex = chunk.vertices.size();

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop, vCubeTop));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop + tileWidth, vCubeTop));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop + tileWidth, vCubeTop + tileHeight));

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop, vCubeTop + tileHeight));

            chunk.indices.push_back(baseIndex);
            chunk.indices.push_back(baseIndex + 1);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 3);
            chunk.indices.push_back(baseIndex);
        }

        if (block == BLOCK_WATER) {
            unsigned int baseIndex = chunk.vertices.size();

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop, vCubeTop));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z + 1.0f));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop + tileWidth, vCubeTop));

            chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop + tileWidth, vCubeTop + tileHeight));

            chunk.vertices.push_back(glm::vec3(x, y + offset + 1.0f, z));
            chunk.textureCoords.push_back(glm::vec2(uCubeTop, vCubeTop + tileHeight));

            // Same flat quad, with the winding reversed.
            chunk.indices.push_back(baseIndex);
            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex + 1);

            chunk.indices.push_back(baseIndex + 2);
            chunk.indices.push_back(baseIndex);
            chunk.indices.push_back(baseIndex + 3);
        }
    }

    // bottom neighbour block
    if (bottomBlock == BLOCK_AIR &&
        (((axis & CULL_NEGATIVE_Y_AXES) != CULL_NEGATIVE_Y_AXES) || !forceBlockCull))
    {

        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x, y + offset, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom, vCubeBottom));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom + tileWidth, vCubeBottom));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + offset, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom + tileWidth, vCubeBottom + tileHeight));

        chunk.vertices.push_back(glm::vec3(x, y + offset, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom, vCubeBottom + tileHeight));

        chunk.indices.push_back(baseIndex);
        chunk.indices.push_back(baseIndex + 1);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 3);
        chunk.indices.push_back(baseIndex);
    }
}

void buildChunkMesh(Chunk &chunk, bool generate, bool clearMesh, int axis)
{
    if (clearMesh)
    {
        chunk.vertices.clear();
        chunk.textureCoords.clear();
        chunk.indices.clear();
    }

    if (generate)
    {

        // perform mesh culling to avoid rendering neighbouring faces
        for (int y = 0; y < DEFAULT_CHUNK_HEIGHT; y++)
        {
            for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
            {
                for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
                {

                    // u,v coordinates for the top,sides and bottom faces of a cube
                    // account for blocks with multiple textures such as grass
                    int block = getChunkBlock(chunk, x, y, z);

                    if (block == BLOCK_AIR)
                        continue;

                    addBlockToChunk(chunk, block, x, y, z);
                }
            }
        }
    }

    // upload updated mesh data to the GPU for rendering
    if (chunk.vao == 0)
        return;

    glBindVertexArray(chunk.vao);
    glBindBuffer(GL_ARRAY_BUFFER, chunk.vboPos);
    glBufferData(GL_ARRAY_BUFFER, chunk.vertices.size() * sizeof(glm::vec3), chunk.vertices.data(), GL_STATIC_DRAW);

    // vertex position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, chunk.vboTex);
    glBufferData(GL_ARRAY_BUFFER, chunk.textureCoords.size() * sizeof(glm::vec2), chunk.textureCoords.data(), GL_STATIC_DRAW);

    // texture coordinates
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, chunk.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, chunk.indices.size() * sizeof(unsigned int), chunk.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);
}

int getIndexOfChunkVertexPosition(Chunk &chunk, glm::vec3 position)
{

    int index = -1;

    auto it = std::find_if(chunk.vertices.begin(), chunk.vertices.end(),
                           [position](glm::vec3 &target)
                           {
                               return target.x == position.x && target.y == position.y && target.z == position.z;
                           });

    if (it == chunk.vertices.end())
    {
        return index;
    }

    index = it - chunk.vertices.begin();

    return index;
}

int getIndexOfChunkFaceMesh(Chunk &chunk, glm::vec3 position, int face)
{
    glm::vec3 expected[4];

    glm::vec3 p000(position.x, position.y, position.z);
    glm::vec3 p100(position.x + 1, position.y, position.z);
    glm::vec3 p010(position.x, position.y + 1, position.z);
    glm::vec3 p110(position.x + 1, position.y + 1, position.z);
    glm::vec3 p001(position.x, position.y, position.z + 1);
    glm::vec3 p101(position.x + 1, position.y, position.z + 1);
    glm::vec3 p011(position.x, position.y + 1, position.z + 1);
    glm::vec3 p111(position.x + 1, position.y + 1, position.z + 1);

    switch (face)
    {
    case LEFT_FACE:
        expected[0] = p000;
        expected[1] = p001;
        expected[2] = p011;
        expected[3] = p010;
        break;
    case RIGHT_FACE:
        expected[0] = p101;
        expected[1] = p100;
        expected[2] = p110;
        expected[3] = p111;
        break;
    case BOTTOM_FACE:
        expected[0] = p000;
        expected[1] = p100;
        expected[2] = p101;
        expected[3] = p001;
        break;
    case TOP_FACE:
        expected[0] = p011;
        expected[1] = p111;
        expected[2] = p110;
        expected[3] = p010;
        break;
    case BACK_FACE:
        expected[0] = p000;
        expected[1] = p010;
        expected[2] = p110;
        expected[3] = p100;
        break;
    case FRONT_FACE:
        expected[0] = p001;
        expected[1] = p101;
        expected[2] = p111;
        expected[3] = p011;
        break;
    default:
        return -1;
    }

    for (int i = 0; i + 3 < chunk.vertices.size(); i += 4)
    {
        bool matches = true;

        for (int j = 0; j < 4; j++)
        {
            const glm::vec3 &vertex = chunk.vertices[i + j];
            if (vertex.x != expected[j].x ||
                vertex.y != expected[j].y ||
                vertex.z != expected[j].z)
            {
                matches = false;
                break;
            }
        }

        if (matches)
            return i;
    }

    return -1;
}

// remove a texture face from a chunk given the position of the bottom left corner of a cube
// returns true if faced removed successfully otherwise false
bool removeFaceFromChunk(Chunk &chunk, glm::vec3 position, int face)
{

    if (face == LEFT_FACE || face == RIGHT_FACE || face == TOP_FACE ||
        face == BOTTOM_FACE || face == FRONT_FACE || face == BACK_FACE)
    {
        // get the first indicence of vertex in the vertices array
        int vertexIndex = getIndexOfChunkFaceMesh(chunk, position, face);

        // face doesnt exist so we return false
        if (vertexIndex < 0)
        {
            return false;
        }

        // calculate index of the face vertices in the index buffer
        int indicesIndex = (vertexIndex / 4) * 6;

        if (vertexIndex + 4 > chunk.vertices.size() ||
            vertexIndex + 4 > chunk.textureCoords.size() ||
            indicesIndex + 6 > chunk.indices.size())
        {
            return false;
        }

        // delete every face attributes from the chunks vertex data
        chunk.vertices.erase(chunk.vertices.begin() + vertexIndex,
                             chunk.vertices.begin() + vertexIndex + 4);

        chunk.textureCoords.erase(chunk.textureCoords.begin() + vertexIndex,
                                  chunk.textureCoords.begin() + vertexIndex + 4);

        chunk.indices.erase(chunk.indices.begin() + indicesIndex,
                            chunk.indices.begin() + indicesIndex + 6);

        for (unsigned int &index : chunk.indices)
        {
            if (index >= vertexIndex + 4)
            {
                index -= 4;
            }
        }

        return true;
    }

    // indicate operation successsful
    return false;
}

// generate a random height at a random position in world space
int generateChunkHeight(int worldX, int worldZ, int seed, FastNoiseLite &noise)
{
    float scale = 0.3f; // smoothen out the terrain generated

    // get the noise value and generate the height from that
    float lowNoise = 0.0f;
    float highNoise = 0.0f;

    float value = 0.0f;

    // generate mountains and plains terrain
    for (int octave = 1; octave <= 16; octave++)
    {
        lowNoise += noise.GetNoise(octave * (seed + worldX) * scale, octave * (seed + worldZ) * scale);
        highNoise += noise.GetNoise(octave * (seed + 10000 + worldX) * scale, octave * (seed + 10000 + worldZ) * scale);
    }

    lowNoise /= 16.0f;
    highNoise /= 16.0f;

    float select = noise.GetNoise((seed + 20000 + worldX) * scale, (seed + 20000 + worldZ) * scale);
    select = fabs(select);

    value = std::max(highNoise, lowNoise) * select + (1 - select) * std::min(highNoise, lowNoise);
    value = 1.0f - fmod(value, 0.2f);

    int generatedHeight = value * 70.0f;

    return generatedHeight;
}

bool areChunksAdjacent(Chunk &one, Chunk &two)
{
    int xDelta = abs(one.chunkX - two.chunkX);
    int yDelta = abs(one.chunkZ - two.chunkZ);

    if (!((xDelta == 1 && yDelta == 0) || (xDelta == 0 && yDelta == 1)))
    {
        return false;
    }

    return true;
}

// remove duplicate non-air faces of edge of two adjacent chunks for more performance
void chunkBoundaryCulling(std::vector<Chunk> &visibleChunks, Chunk &target)
{

    int currentChunkX = target.chunkX;
    int currentChunkZ = target.chunkZ;

    Chunk &current = target;

    // Counts must belong to this chunk; each one controls whether its
    // corresponding neighbour iterator is dereferenced below.
    int leftChunkCullings = 0;
    int rightChunkCullings = 0;
    int frontChunkCullings = 0;
    int backChunkCullings = 0;

    // also skip the invisible chunk to the camera
    // if (!current.visible)
    //     return;

    // get neighbours to current chunk
    auto leftNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                      [currentChunkX, currentChunkZ](const Chunk &left)
                                      {
                                          return left.chunkX == currentChunkX - 1 && left.chunkZ == currentChunkZ;
                                      });

    // compare current chunk with the left chunk
    if (leftNeighbour != visibleChunks.end())
    {
        Chunk &leftNeighbourChunk = *leftNeighbour;
        Chunk &currentChunk = target;

        for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
        {
            for (int y = 0; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                // get blocks at the boundary of two chunks
                int leftChunkBlock = getChunkBlock(leftNeighbourChunk,
                                                   DEFAULT_CHUNK_SIZE - 1, y, z);

                int currentChunkBlock = getChunkBlock(currentChunk, 0, y, z);

                // check if two blocks are not solid
                if (leftChunkBlock != BLOCK_AIR && currentChunkBlock != BLOCK_AIR)
                {

                    bool leftFaceRemoved = removeFaceFromChunk(leftNeighbourChunk,
                                                               glm::vec3(DEFAULT_CHUNK_SIZE - 1, y, z), RIGHT_FACE);
                    bool currentFaceRemoved = removeFaceFromChunk(currentChunk,
                                                                  glm::vec3(0, y, z), LEFT_FACE);

                    if (leftFaceRemoved && currentFaceRemoved)
                        leftChunkCullings++;
                }
            }
        }
    }

    auto rightNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                       [currentChunkX, currentChunkZ](const Chunk &left)
                                       {
                                           return left.chunkX == currentChunkX + 1 && left.chunkZ == currentChunkZ;
                                       });

    // compare current chunk with the right chunk
    if (rightNeighbour != visibleChunks.end())
    {
        Chunk &rightNeighbourChunk = *rightNeighbour;
        Chunk &currentChunk = target;

        for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
        {
            for (int y = 0; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                // get blocks at the boundary of two chunks
                int rightChunkBlock = getChunkBlock(rightNeighbourChunk,
                                                    0, y, z);

                int currentChunkBlock = getChunkBlock(currentChunk, DEFAULT_CHUNK_SIZE - 1, y, z);

                // check if neighbouring blocks are not solid
                if (rightChunkBlock != BLOCK_AIR && currentChunkBlock != BLOCK_AIR)
                {
                    bool rightFaceRemoved = removeFaceFromChunk(rightNeighbourChunk,
                                                                glm::vec3(0, y, z), LEFT_FACE);
                    bool currentFaceRemoved = removeFaceFromChunk(currentChunk,
                                                                  glm::vec3(DEFAULT_CHUNK_SIZE - 1, y, z), RIGHT_FACE);

                    if (rightFaceRemoved && currentFaceRemoved)
                        rightChunkCullings++;
                }
            }
        }
    }

    auto frontNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                       [currentChunkX, currentChunkZ](const Chunk &front)
                                       {
                                           return front.chunkX == currentChunkX && front.chunkZ == currentChunkZ + 1;
                                       });

    // compare current chunk with the front chunk
    if (frontNeighbour != visibleChunks.end())
    {
        Chunk &frontNeighbourChunk = *frontNeighbour;
        Chunk &currentChunk = target;

        for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
        {
            for (int y = 0; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                // get blocks at the boundary of two chunks
                int frontChunkBlock = getChunkBlock(frontNeighbourChunk,
                                                    x, y, 0);

                int currentChunkBlock = getChunkBlock(currentChunk, x, y, DEFAULT_CHUNK_SIZE - 1);

                if (currentChunkBlock != BLOCK_AIR && frontChunkBlock != BLOCK_AIR)
                {

                    bool frontFaceRemoved = removeFaceFromChunk(frontNeighbourChunk,
                                                                glm::vec3(x, y, 0), BACK_FACE);
                    bool currentFaceRemoved = removeFaceFromChunk(currentChunk,
                                                                  glm::vec3(x, y, DEFAULT_CHUNK_SIZE - 1), FRONT_FACE);

                    if (frontFaceRemoved && currentFaceRemoved)
                        frontChunkCullings++;
                }
            }
        }
    }

    auto backNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                      [currentChunkX, currentChunkZ](const Chunk &back)
                                      {
                                          return back.chunkX == currentChunkX && back.chunkZ == currentChunkZ - 1;
                                      });

    // compare current chunk with the back chunk
    if (backNeighbour != visibleChunks.end())
    {
        Chunk &backNeighbourChunk = *backNeighbour;
        Chunk &currentChunk = target;

        for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
        {
            for (int y = 0; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                // get blocks at the boundary of two chunks
                int backChunkBlock = getChunkBlock(backNeighbourChunk,
                                                   x, y, DEFAULT_CHUNK_SIZE - 1);

                int currentChunkBlock = getChunkBlock(currentChunk, x, y, 0);

                if (backChunkBlock != BLOCK_AIR && currentChunkBlock != BLOCK_AIR)
                {

                    bool backFaceRemoved = removeFaceFromChunk(backNeighbourChunk,
                                                               glm::vec3(x, y, DEFAULT_CHUNK_SIZE - 1), FRONT_FACE);
                    bool currentFaceRemoved = removeFaceFromChunk(currentChunk,
                                                                  glm::vec3(x, y, 0), BACK_FACE);

                    if (backFaceRemoved && currentFaceRemoved)
                        backChunkCullings++;
                }
            }
        }
    }

    if (backChunkCullings > 0 || frontChunkCullings > 0 || leftChunkCullings > 0 || rightChunkCullings > 0)
    {

        if (backChunkCullings > 0)
        {
            buildChunkMesh(*backNeighbour, false, false);
        }

        if (frontChunkCullings > 0)
        {
            buildChunkMesh(*frontNeighbour, false, false);
        }

        if (leftChunkCullings > 0)
        {
            buildChunkMesh(*leftNeighbour, false, false);
        }

        if (rightChunkCullings > 0)
        {
            buildChunkMesh(*rightNeighbour, false, false);
        }

        buildChunkMesh(current, false, false);
    }
}

void spawnTree(Chunk &chunk, int &x, int &generatedHeight, int &z, int &seed)
{

    // trunk height in number of log blocks
    int trunkHeight = 4.0f + floor(getRandomValue(x * 13 - 300, z * 14 + 445, seed) * 2.0f);

    int trunkBottom = generatedHeight + 1;
    int trunkTop = trunkBottom + trunkHeight;

    // dont spawn tree if it goes above the height limit of the current working chunk
    if (trunkTop >= DEFAULT_CHUNK_HEIGHT)
    {
        return;
    }

    // spawn the trunk
    for (int y = trunkBottom; y < trunkTop; y++)
    {
        setChunkBlock(chunk, x, y, z, BLOCK_OAK_LOG, false);
    }

    // spawn tree canopy
    // 1st 2 layers (5x5) grid each corner has 50% chance of being clipped
    float probability = 0.5f;

    for (int y = 0; y <= 1; y++)
    {
        int leafY = trunkTop - 3 + y;

        for (int X = -2; X <= 2; X++)
        {
            for (int Z = -2; Z <= 2; Z++)
            {
                // discard the bark coordinate
                if (X == Z && X == 0)
                    continue;

                int leafX = x + X;
                int leafZ = z + Z;

                if ((int)abs(X) == (int)abs(Z))
                {
                    float randomValue = getRandomValue(x * 14 - X, z * 10 + 445 - Z, seed + 30);
                    if (randomValue >= probability)
                    {
                        setChunkBlock(chunk, leafX, leafY, leafZ, BLOCK_AIR, false);
                        continue;
                    }
                }

                setChunkBlock(chunk, leafX, leafY, leafZ, BLOCK_LEAVES_FANCY, false);
            }
        }
    }

    // 3rd layer (3x3)

    int leafY = trunkTop - 1;

    for (int X = -1; X <= 1; X++)
    {
        for (int Z = -1; Z <= 1; Z++)
        {
            // discard the bark coordinate
            if (X == Z && X == 0)
                continue;

            int leafX = x + X;
            int leafZ = z + Z;

            if ((int)abs(X) == (int)abs(Z))
            {
                float randomValue = getRandomValue(x * 14 - X, z * 10 + 445 - Z, seed + 30);
                if (randomValue >= probability)
                {
                    setChunkBlock(chunk, leafX, leafY, leafZ, BLOCK_AIR, false);
                    continue;
                }
            }

            setChunkBlock(chunk, leafX, leafY, leafZ, BLOCK_LEAVES_FANCY, false);
        }
    }

    leafY++;
    // very top layer to be a 3x3 cross shape
    setChunkBlock(chunk, x - 1, leafY, z, BLOCK_LEAVES_FANCY, false);
    setChunkBlock(chunk, x + 1, leafY, z, BLOCK_LEAVES_FANCY, false);
    setChunkBlock(chunk, x, leafY, z - 1, BLOCK_LEAVES_FANCY, false);
    setChunkBlock(chunk, x, leafY, z + 1, BLOCK_LEAVES_FANCY, false);
}

float getRandomValue(int x, int z, int seed)
{
    unsigned int n = (unsigned int)seed;

    n ^= (unsigned int)x * 374761393u;
    n ^= (unsigned int)z * 668265263u;

    n = (n ^ (n >> 13)) * 1274126177u;
    n ^= n >> 16;

    return (n & 0x00FFFFFF) / 16777216.0f;
}

void setChunkHeight(Chunk &chunk, int &x, int &z, int &height)
{

    if (x >= DEFAULT_CHUNK_SIZE ||
        z >= DEFAULT_CHUNK_SIZE || x < 0 || z < 0)
    {
        return;
    }

    int index = x * DEFAULT_CHUNK_SIZE + z;
    chunk.heightMap[index] = height;
}

void updateChunkMesh(Chunk &chunk, int seed,
                     const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks,
                     const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks,
                     bool buildMesh)
{

    int &chunkX = chunk.chunkX;
    int &chunkZ = chunk.chunkZ;

    // chunk origin in world coordinates
    int chunkOriginX = chunkX * DEFAULT_CHUNK_SIZE;
    int chunkOriginZ = chunkZ * DEFAULT_CHUNK_SIZE;

    chunk.visible = true;
    chunk.free = false;

    // spawn trees
    FastNoiseLite &treeNoise = noiseMap.treeNoise;

    // spawn caves
    FastNoiseLite &caveNoise = noiseMap.caveNoise;

    // height noise
    FastNoiseLite &heightNoise = noiseMap.heightNoise;

    // map of all local block positions where there are caves
     
    for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
    {
        for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
        {
            int worldX = chunkOriginX + x;
            int worldZ = chunkOriginZ + z;
            // 0, 1

            // maximum height of a solid block at (x,z) local chunk position
            int generatedHeight = generateChunkHeight(worldX, worldZ, seed, heightNoise);
            setChunkHeight(chunk, x, z, generatedHeight);

            // void generateTree(generatedHeight);

            // fill the very bottom layer with bedrock
            for (int y = 0; y < 10; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_BEDROCK, false);
            }

            // fill the bottom layer with stone
            for (int y = 10; y < generatedHeight - 10; y++)
            {
                // generate caves if possible
                float n1 = caveNoise.GetNoise((float)(worldX),
                                              (float)(y), (float)(worldZ));
                float cave = n1;

                // printf("cave = %.2f \n",cave);

                float threshold = 0.15f;

                if (y < generatedHeight - 35)
                {
                    threshold = 0.35f;
                }

                if (cave > threshold)
                {
                    setChunkBlock(chunk, x, y, z, BLOCK_AIR, false);
                }
                else
                {
                    setChunkBlock(chunk, x, y, z, BLOCK_PLAINSTONE, false);
                }
            }

            // fill the middle layer it with dirt
            for (int y = generatedHeight - 10; y < generatedHeight; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_DIRT, false);
            }

            // set top layer to be grass
            setChunkBlock(chunk, x, generatedHeight, z, BLOCK_GRASS, false);

            // first fill the void with air
            for (int y = generatedHeight + 1; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_AIR, false);
            }

            // then fill the air blocks below generated height and minimum gen height with water
            int minWaterY = 65;
            int maxWaterY = 70;

            bool waterSpawned = false;

            int minWaterSpawnY = 99999;
            for (int y = maxWaterY; y >= minWaterY; y--)
            {
                // dont spawn water inside any caves    

                
                if (getChunkBlock(chunk, x, y, z) == BLOCK_AIR)
                {
                    if (!waterSpawned)
                    {
                        waterSpawned = true;
                    }

                    if (y < minWaterSpawnY)
                        minWaterSpawnY = y;

                    setChunkBlock(chunk, x, y, z, BLOCK_WATER, false);
                }
            }

            if (waterSpawned && (minWaterSpawnY >= minWaterY && minWaterSpawnY <= maxWaterY))
            {
                setChunkBlock(chunk, x, minWaterSpawnY - 1, z, BLOCK_DIRT, false);
            }
        }
    }

    int areaSize = 8;
    int noAreas = DEFAULT_CHUNK_SIZE / areaSize;
    for (int areaZ = 0; areaZ < noAreas; areaZ++)
    {
        for (int areaX = 0; areaX < noAreas; areaX++)
        {
            int sampleX = areaX * areaSize + floor(getRandomValue(areaX + 1300, areaX + 1000, seed) * areaSize);
            int sampleZ = areaZ * areaSize + floor(getRandomValue(areaZ - 1000, areaZ - 200, seed) * areaSize);

            int treeWorldX = chunkOriginX + sampleX;
            int treeWorldZ = chunkOriginZ + sampleZ;

            float density = treeNoise.GetNoise((float)(treeWorldX), (float)(treeWorldZ));
            density = (density + 1.0f) * 0.5f;

            // float probability = density * density * 0.25f;
            float probability = 1.0f;

            int sampledGeneratedHeight = getChunkMaximumSolidHeight(chunk, sampleX, sampleZ);

            // block the tree is spawning on top of
            int block = getChunkBlock(chunk, sampleX, sampledGeneratedHeight, sampleZ);

            // ensure neighbour arent wood to prevent trees from spawning next to each other
            int neighbourLeft = getChunkBlock(chunk, sampleX - 1, sampledGeneratedHeight, sampleZ);
            int neighbourRight = getChunkBlock(chunk, sampleX + 1, sampledGeneratedHeight, sampleZ);
            int neighbourFront = getChunkBlock(chunk, sampleX, sampledGeneratedHeight, sampleZ + 1);
            int neighbourBack = getChunkBlock(chunk, sampleX, sampledGeneratedHeight, sampleZ - 1);

            if (neighbourLeft == BLOCK_OAK_LOG || neighbourRight == BLOCK_OAK_LOG ||
                neighbourFront == BLOCK_OAK_LOG || neighbourBack == BLOCK_OAK_LOG)
            {
                continue;
            }

            int minDistX = std::min(abs(treeWorldX - chunkOriginX), abs(treeWorldX - (chunkOriginX + DEFAULT_CHUNK_SIZE)));
            int minDistZ = std::min(abs(treeWorldZ - chunkOriginZ), abs(treeWorldZ - (chunkOriginZ + DEFAULT_CHUNK_SIZE)));

            bool isTreeWithinChunkBoundary = minDistX >= 5 && minDistZ >= 5;

            // (getRandomValue(treeWorldX, treeWorldZ, seed + 2)

            // check if vertical column above tallest solid block is air to prevent
            // trees from spawning on tree

            bool isColumnAir = true;
            for (int i = 0; i < 6; i++)
            {
                if (getChunkBlock(chunk, sampleX, sampledGeneratedHeight + 1 + i, sampleZ) != BLOCK_AIR)
                {
                    isColumnAir = false;
                    break;
                }
            }

            // isTreeWithinChunkBoundary && isColumnAir
            if ((block == BLOCK_GRASS || block == BLOCK_DIRT) )
            {
                spawnTree(chunk, sampleX, sampledGeneratedHeight, sampleZ, seed);
            }
        }
    }

    // printf("airCount: %d, stone count: %d \n", airCount, stoneCount);

    // add the broken/placed blocks the chunj
    for (const auto &[position, block] : placedBlocks)
    {
        // chunk coordinates
        int chunkX = floor((float)position.x / (float)DEFAULT_CHUNK_SIZE);
        int chunkZ = floor((float)position.z / (float)DEFAULT_CHUNK_SIZE);

        if (chunkX != chunk.chunkX || chunkZ != chunk.chunkZ)
        {
            continue;
        }

        // local block coordinates relative to origin of chunk
        int localX = position.x - chunkX * DEFAULT_CHUNK_SIZE;
        int localZ = position.z - chunkZ * DEFAULT_CHUNK_SIZE;

        setChunkBlock(chunk, localX, position.y, localZ, block, false);
    }

    for (const auto &[position, block] : brokenBlocks)
    {

        int chunkX = floor((float)position.x / (float)DEFAULT_CHUNK_SIZE);
        int chunkZ = floor((float)position.z / (float)DEFAULT_CHUNK_SIZE);

        if (chunkX != chunk.chunkX || chunkZ != chunk.chunkZ)
        {
            continue;
        }

        // local block coordinates relative to origin of chunk
        int localX = position.x - chunkX * DEFAULT_CHUNK_SIZE;
        int localZ = position.z - chunkZ * DEFAULT_CHUNK_SIZE;

        setChunkBlock(chunk, localX, position.y, localZ, BLOCK_AIR, false);
    }

    // Build the mesh before uploading it to the GPU.

    if (buildMesh)
    {
        buildChunkMesh(chunk, true, true);
        uploadChunkMesh(chunk);
    }
}

Chunk generateChunkMesh(int chunkX, int chunkZ, int seed,
                        const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks,
                        const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks,
                        bool buildMesh)
{

    float heightOffset = 0.0f;

    Chunk chunk;
    chunk.chunkX = chunkX;
    chunk.chunkZ = chunkZ;
    chunk.vao = 0;
    chunk.vboTex = 0;
    chunk.vboPos = 0;
    chunk.ebo = 0;
    chunk.visible = true;
    chunk.free = false;

    // fill the whole chunk with grass
    int airCount = 0;
    int stoneCount = 0;

    // chunk origin in world coordinates
    int chunkOriginX = chunkX * DEFAULT_CHUNK_SIZE;
    int chunkOriginZ = chunkZ * DEFAULT_CHUNK_SIZE;

    // spawn trees
    FastNoiseLite &treeNoise = noiseMap.treeNoise;

    // spawn caves
    FastNoiseLite &caveNoise = noiseMap.caveNoise;

    // height noise
    FastNoiseLite &heightNoise = noiseMap.heightNoise;

    // map of all local block positions where there are caves
    
    for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
    {
        for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
        {
            int worldX = chunkOriginX + x;
            int worldZ = chunkOriginZ + z;

            // height offset

            // 0, 1

            chunk.heightMap[x * DEFAULT_CHUNK_SIZE + z] = generateChunkHeight(worldX, worldZ, seed, heightNoise);

            // maximum height of a solid block at (x,z) local chunk position
            int generatedHeight = getChunkMaximumSolidHeight(chunk, x, z);

            // void generateTree(generatedHeight);

            // fill the very bottom layer with bedrock
            for (int y = 0; y < 10; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_BEDROCK, false);
            }

            // fill the bottom layer with stone
            for (int y = 10; y < generatedHeight - 10; y++)
            {
                // generate caves if possible
                float n1 = caveNoise.GetNoise((float)(worldX),
                                              (float)(y), (float)(worldZ));
                float cave = n1;

                // printf("cave = %.2f \n",cave);

                float threshold = 0.15f;

                if (y < generatedHeight - 35)
                {
                    threshold = 0.35f;
                }

                if (cave > threshold)
                {
                    setChunkBlock(chunk, x, y, z, BLOCK_AIR, false);
                    airCount++;
                 }
                else
                {
                    setChunkBlock(chunk, x, y, z, BLOCK_PLAINSTONE, false);
                    stoneCount++;
                }
            }

            // fill the middle layer it with dirt
            for (int y = generatedHeight - 10; y < generatedHeight; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_DIRT, false);
            }

            // set top layer to be grass
            setChunkBlock(chunk, x, generatedHeight, z, BLOCK_GRASS, false);

            // first fill the void with air
            for (int y = generatedHeight + 1; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_AIR, false);
            }

            // then fill the air blocks below generated height and minimum gen height with water
            int minWaterY = 65;
            int maxWaterY = 70;

            bool waterSpawned = false;

            int minWaterSpawnY = 99999;
            for (int y = maxWaterY; y >= minWaterY; y--)
            {
                // dont spawn water inside any caves

                
                if (getChunkBlock(chunk, x, y, z) == BLOCK_AIR)
                {
                    if (!waterSpawned)
                    {
                        waterSpawned = true;
                    }

                    if (y < minWaterSpawnY)
                        minWaterSpawnY = y;

                    setChunkBlock(chunk, x, y, z, BLOCK_WATER, false);
                }
            }

            if (waterSpawned && (minWaterSpawnY >= minWaterY && minWaterSpawnY <= maxWaterY))
            {
                setChunkBlock(chunk, x, minWaterSpawnY - 1, z, BLOCK_DIRT, false);
            }
        }
    }

    int areaSize = 8;
    int noAreas = DEFAULT_CHUNK_SIZE / areaSize;
    for (int areaZ = 0; areaZ < noAreas; areaZ++)
    {
        for (int areaX = 0; areaX < noAreas; areaX++)
        {
            int sampleX = areaX * areaSize + floor(getRandomValue(areaX + 1300, areaX + 1000, seed) * areaSize);
            int sampleZ = areaZ * areaSize + floor(getRandomValue(areaZ - 1000, areaZ - 200, seed) * areaSize);

            int treeWorldX = chunkOriginX + sampleX;
            int treeWorldZ = chunkOriginZ + sampleZ;

            float density = treeNoise.GetNoise((float)(treeWorldX), (float)(treeWorldZ));
            density = (density + 1.0f) * 0.5f;

            // float probability = density * density * 0.25f;
            float probability = 1.0f;

            int sampledGeneratedHeight = getChunkMaximumSolidHeight(chunk, sampleX, sampleZ);

            // block the tree is spawning on top of
            int block = getChunkBlock(chunk, sampleX, sampledGeneratedHeight, sampleZ);

            // ensure neighbour arent wood to prevent trees from spawning next to each other
            int neighbourLeft = getChunkBlock(chunk, sampleX - 1, sampledGeneratedHeight, sampleZ);
            int neighbourRight = getChunkBlock(chunk, sampleX + 1, sampledGeneratedHeight, sampleZ);
            int neighbourFront = getChunkBlock(chunk, sampleX, sampledGeneratedHeight, sampleZ + 1);
            int neighbourBack = getChunkBlock(chunk, sampleX, sampledGeneratedHeight, sampleZ - 1);

            if (neighbourLeft == BLOCK_OAK_LOG || neighbourRight == BLOCK_OAK_LOG ||
                neighbourFront == BLOCK_OAK_LOG || neighbourBack == BLOCK_OAK_LOG)
            {
                continue;
            }

            int minDistX = std::min(abs(treeWorldX - chunkOriginX), abs(treeWorldX - (chunkOriginX + DEFAULT_CHUNK_SIZE)));
            int minDistZ = std::min(abs(treeWorldZ - chunkOriginZ), abs(treeWorldZ - (chunkOriginZ + DEFAULT_CHUNK_SIZE)));

            bool isTreeWithinChunkBoundary = minDistX >= 5 && minDistZ >= 5;

            // (getRandomValue(treeWorldX, treeWorldZ, seed + 2)

            // check if vertical column above tallest solid block is air to prevent
            // trees from spawning on tree

            bool isColumnAir = true;
            for (int i = 0; i < 6; i++)
            {
                if (getChunkBlock(chunk, sampleX, sampledGeneratedHeight + 1 + i, sampleZ) != BLOCK_AIR)
                {
                    isColumnAir = false;
                    break;
                }
            }

            if ((block == BLOCK_GRASS || block == BLOCK_DIRT) && isTreeWithinChunkBoundary && isColumnAir)
            {
                spawnTree(chunk, sampleX, sampledGeneratedHeight, sampleZ, seed);
            }
        }
    }

    // printf("airCount: %d, stone count: %d \n", airCount, stoneCount);

    // add the broken/placed blocks the chunj
    for (const auto &[position, block] : placedBlocks)
    {
        // chunk coordinates
        int chunkX = floor((float)position.x / (float)DEFAULT_CHUNK_SIZE);
        int chunkZ = floor((float)position.z / (float)DEFAULT_CHUNK_SIZE);

        if (chunkX != chunk.chunkX || chunkZ != chunk.chunkZ)
        {
            continue;
        }

        // local block coordinates relative to origin of chunk
        int localX = position.x - chunkX * DEFAULT_CHUNK_SIZE;
        int localZ = position.z - chunkZ * DEFAULT_CHUNK_SIZE;

        setChunkBlock(chunk, localX, position.y, localZ, block, false);
    }

    for (const auto &[position, block] : brokenBlocks)
    {

        int chunkX = floor((float)position.x / (float)DEFAULT_CHUNK_SIZE);
        int chunkZ = floor((float)position.z / (float)DEFAULT_CHUNK_SIZE);

        if (chunkX != chunk.chunkX || chunkZ != chunk.chunkZ)
        {
            continue;
        }

        // local block coordinates relative to origin of chunk
        int localX = position.x - chunkX * DEFAULT_CHUNK_SIZE;
        int localZ = position.z - chunkZ * DEFAULT_CHUNK_SIZE;

        setChunkBlock(chunk, localX, position.y, localZ, BLOCK_AIR, false);
    }

    // Build the mesh before uploading it to the GPU.

    if (buildMesh)
    {
        buildChunkMesh(chunk, true, true);
        uploadChunkMesh(chunk);
    }

    return chunk;
}



void uploadChunkMesh(Chunk &chunk)
{
    if (chunk.vao == 0)
        glGenVertexArrays(1, &chunk.vao);
    if (chunk.vboTex == 0)
        glGenBuffers(1, &chunk.vboTex);
    if (chunk.vboPos == 0)
        glGenBuffers(1, &chunk.vboPos);
    if (chunk.ebo == 0)
        glGenBuffers(1, &chunk.ebo);

    glBindVertexArray(chunk.vao);

    glBindBuffer(GL_ARRAY_BUFFER, chunk.vboPos);
    glBufferData(GL_ARRAY_BUFFER, chunk.vertices.size() * sizeof(glm::vec3), chunk.vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, chunk.vboTex);
    glBufferData(GL_ARRAY_BUFFER, chunk.textureCoords.size() * sizeof(glm::vec2), chunk.textureCoords.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, chunk.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, chunk.indices.size() * sizeof(unsigned int), chunk.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);
}

void setChunkBlock(Chunk &chunk, int x, int y, int z, int block, bool rebuildMesh)
{
    if (x >= DEFAULT_CHUNK_SIZE || y >= DEFAULT_CHUNK_HEIGHT ||
        z >= DEFAULT_CHUNK_SIZE || x < 0 || y < 0 || z < 0)
    {
        return;
    }

    int originalBlock = getChunkBlock(chunk, x, y, z);

    int index = x + y * DEFAULT_CHUNK_SIZE + z * (DEFAULT_CHUNK_SIZE * DEFAULT_CHUNK_HEIGHT);
    chunk.blockData[index] = block;

    float defaultHeightOffset = 0.0f;

    setChunkBlockHeightOffset(chunk, x, y, z, defaultHeightOffset);

    if (!rebuildMesh)
        return;

    // clear mesh data
    buildChunkMesh(chunk, true, true);
    uploadChunkMesh(chunk);
}

int getChunkBlock(Chunk &chunk, int x, int y, int z, bool raw)
{
    
    if (x >= DEFAULT_CHUNK_SIZE || y >= DEFAULT_CHUNK_HEIGHT ||
        z >= DEFAULT_CHUNK_SIZE || x < 0 || y < 0 || z < 0)
    {
        return BLOCK_AIR;
    }

    int index = x + y * DEFAULT_CHUNK_SIZE + z * (DEFAULT_CHUNK_SIZE * DEFAULT_CHUNK_HEIGHT);
     
    int block = chunk.blockData[index]; 
    
    if (!raw)
    {
        block %= CULL_BLOCK;
    }

    return block;
}

int getChunkMaximumSolidHeight(Chunk &chunk, int x, int z)
{

    if (x >= DEFAULT_CHUNK_SIZE || z >= DEFAULT_CHUNK_SIZE || x < 0 || z < 0)
    {
        return BLOCK_AIR;
    }

    int height = chunk.heightMap[x * DEFAULT_CHUNK_SIZE + z];

    return height;
}

bool chunkInFrustrum(const Chunk &chunk, const glm::mat4 &viewProjection)
{
    // extract the matrix rows
    glm::vec4 row0(viewProjection[0][0], viewProjection[1][0],
                   viewProjection[2][0], viewProjection[3][0]);

    glm::vec4 row1(viewProjection[0][1], viewProjection[1][1],
                   viewProjection[2][1], viewProjection[3][1]);

    glm::vec4 row2(viewProjection[0][2], viewProjection[1][2],
                   viewProjection[2][2], viewProjection[3][2]);

    glm::vec4 row3(viewProjection[0][3], viewProjection[1][3],
                   viewProjection[2][3], viewProjection[3][3]);

    glm::vec4 planes[6] = {
        row3 + row0, row3 - row0, // left,right
        row3 + row1, row3 - row1, // bottom, top
        row3 + row2, row3 - row2  // near,far
    };

    const float minX = chunk.chunkX * DEFAULT_CHUNK_SIZE;
    const float maxX = (chunk.chunkX + 1) * DEFAULT_CHUNK_SIZE;

    const float minY = 0.0f;
    const float maxY = DEFAULT_CHUNK_HEIGHT;

    const float minZ = chunk.chunkZ * DEFAULT_CHUNK_SIZE;
    const float maxZ = (chunk.chunkZ + 1) * DEFAULT_CHUNK_SIZE;

    for (glm::vec4 plane : planes)
    {
        glm::vec3 positive(
            plane.x >= 0.0f ? maxX : minX,
            plane.y >= 0.0f ? maxY : minY,
            plane.z >= 0.0f ? maxZ : minZ);

        if (glm::dot(glm::vec3(plane), positive) + plane.w < 0.0f)
        {
            return false;
        }
    }

    return true;
}

void drawChunk(int program, Chunk &chunk, glm::mat4 &view, glm::mat4 &projection)
{

    if (!chunk.visible)
        return;

    // calculate block position of chunk in world
    int blockX = chunk.chunkX * DEFAULT_CHUNK_SIZE;
    int blockY = 0;
    int blockZ = chunk.chunkZ * DEFAULT_CHUNK_SIZE;

    // get shaders
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(blockX, blockY, blockZ));

    glBindVertexArray(chunk.vao);

    setUniformMat4(program, "model", model);
    setUniformMat4(program, "view", view);
    setUniformMat4(program, "projection", projection);

    glDrawElements(GL_TRIANGLES, chunk.indices.size(), GL_UNSIGNED_INT, 0);
    
    glBindVertexArray(0);
}

void getChunkNeighbours(std::vector<Chunk> &visibleChunks, Chunk &current,
                        Chunk *&left, Chunk *&right, Chunk *&front, Chunk *&back)
{
    int &currentChunkX = current.chunkX;
    int &currentChunkZ = current.chunkZ;

    // left neighbour
    auto leftNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                      [currentChunkX, currentChunkZ](const Chunk &left)
                                      {
                                          return left.chunkX == currentChunkX - 1 && left.chunkZ == currentChunkZ;
                                      });

    // compare current chunk with the left chunk
    if (leftNeighbour != visibleChunks.end())
    {
        Chunk &c = *leftNeighbour;
        left = &c;
    }

    // right neighnour
    auto rightNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                       [currentChunkX, currentChunkZ](const Chunk &left)
                                       {
                                           return left.chunkX == currentChunkX + 1 && left.chunkZ == currentChunkZ;
                                       });

    // compare current chunk with the right chunk
    if (rightNeighbour != visibleChunks.end())
    {
        Chunk &c = *rightNeighbour;
        right = &c;
    }

    // front neighbour
    auto frontNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                       [currentChunkX, currentChunkZ](const Chunk &front)
                                       {
                                           return front.chunkX == currentChunkX && front.chunkZ == currentChunkZ + 1;
                                       });

    // compare current chunk with the front chunk
    if (frontNeighbour != visibleChunks.end())
    {
        Chunk &c = *frontNeighbour;
        front = &c;
    }

    // back neighbour
    auto backNeighbour = std::find_if(visibleChunks.begin(), visibleChunks.end(),
                                      [currentChunkX, currentChunkZ](const Chunk &front)
                                      {
                                          return front.chunkX == currentChunkX && front.chunkZ == currentChunkZ - 1;
                                      });

    // compare current chunk with the front chunk
    if (backNeighbour != visibleChunks.end())
    {
        Chunk &c = *backNeighbour;
        back = &c;
    }
}

void deleteChunkMesh(Chunk &chunk)
{ 
    glDeleteBuffers(1, &chunk.vboPos);
    glDeleteBuffers(1, &chunk.vboTex);
    glDeleteBuffers(1, &chunk.ebo);
    glDeleteVertexArrays(1, &chunk.vao);
 
    chunk.vboPos = 0;
    chunk.vboTex = 0;
    chunk.ebo = 0;
    chunk.vao = 0;
 
    chunk.vertices.clear();
    chunk.indices.clear();
    chunk.textureCoords.clear();
 
    chunk.visible = false;
    chunk.left = NULL;
    chunk.right = NULL;
    chunk.front = NULL;
    chunk.back = NULL; 
}

void setChunkBlockHeightOffset(Chunk &chunk, int &x, int &y, int &z, float &offset)
{
    if (x >= DEFAULT_CHUNK_SIZE || y >= DEFAULT_CHUNK_HEIGHT || z >= DEFAULT_CHUNK_SIZE ||
        x < 0 || y < 0 || z < 0)
    {
        return;
    }

    int index = x + y * DEFAULT_CHUNK_SIZE + z * (DEFAULT_CHUNK_SIZE * DEFAULT_CHUNK_HEIGHT);

    chunk.heightOffsets[index] = offset;
}

float getChunkBlockHeightOffset(Chunk &chunk, int &x, int &y, int &z)
{
    if (x >= DEFAULT_CHUNK_SIZE || y >= DEFAULT_CHUNK_HEIGHT || z >= DEFAULT_CHUNK_SIZE ||
        x < 0 || y < 0 || z < 0)
    {
        return 0.0f;
    }

    int index = x + y * DEFAULT_CHUNK_SIZE + z * (DEFAULT_CHUNK_SIZE * DEFAULT_CHUNK_HEIGHT);

    return chunk.heightOffsets[index];
}

Chunk* findFirstFreeChunk(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks) {
    
    for (const auto& [position,chunk]:chunks) {
        if (!chunk.free) {
            Chunk& found = (Chunk&) chunk;
            return &found;
        }
    }

    return NULL;
}

bool doesChunkExist(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,glm::ivec2& key,Chunk*& reference) {

    auto it = chunks.find(key);

    // does exist 
    if (it != chunks.end()) {
        reference = &it->second;
        return true;
    }

    reference = NULL;
    return false;
}
