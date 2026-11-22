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

// gets the neighbour of the block with block coordinates x,y relative to chunk
// with a specific direction
int isNeighbouringBlockAir(Chunk &chunk, int x, int y, int z, int direction)
{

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

    if (direction == DIR_FORWARD)
    {
        dz = 1;
    }
    else if (direction == DIR_BACKWARD)
    {
        dz = -1;
    }

    if (x + dx >= DEFAULT_CHUNK_SIZE || y + dy >= DEFAULT_CHUNK_HEIGHT ||
        z + dz >= DEFAULT_CHUNK_SIZE || x + dx < 0 || y + dy < 0 || z + dz < 0)
    {
        return true;
    }

    int block = chunk.blockData[x + dx][y + dy][z + dz];

    return block == BLOCK_AIR;
}

// get the bottom left u,v code of texture inside its terrain atlas based on block code number
void getBlockDataTexCoord(int blockNumber, float &u, float &v)
{

    if (blockNumber == BLOCK_AIR)
    {
        u = 1.0f;
        v = 1.0f;
        return;
    }

    else if (blockNumber == BLOCK_DIRT)
    {
        u = 0.1250f;
        v = 0.9375f;
        return;
    }

    else if (blockNumber == BLOCK_PLAINSTONE)
    {
        u = 0.0625f;
        v = 0.9375f;
        return;
    }

    else if (blockNumber == BLOCK_COBBLESTONE)
    {
        u = 0.0000f;
        v = 0.8750f;
        return;
    }

    else if (blockNumber == BLOCK_BEDROCK)
    {
        u = 0.0625f;
        v = 0.8750f;

        return;
    }

    else if (blockNumber == BLOCK_GRASS_SIDE)
    {
        u = 0.1875f;
        v = 0.9375f;
        return;
    }

    switch (blockNumber)
    {
    case BLOCK_GRASS:
        u = 0.0f;
        v = 0.9375f;
        break;
    }
}

void addBlockToChunk(Chunk &chunk, int block, int x, int y, int z, int axis, float u, float v)
{
    float uCubeTop = 0.0f, vCubeTop = 0.0f;
    float uCubeSides = 0.0f, vCubeSides = 0.0f;
    float uCubeBottom = 0.0f, vCubeBottom = 0.0f;

    if (u != -1.0 && v != -1.0)
    {
        uCubeTop = u, vCubeTop = v;
        uCubeSides = u, vCubeSides = v;
        uCubeBottom = u, vCubeBottom = v;
    }

    // float additional u,v just to multiple textures onto one block eg. grass
    bool forceBlockCull = getChunkBlock(chunk, x, y, z, true) > CULL_BLOCK;

    // make each face of block have same texture
    getBlockDataTexCoord(block, uCubeTop, vCubeTop);
    uCubeSides = uCubeTop;
    vCubeSides = vCubeTop;
    uCubeBottom = uCubeSides;
    vCubeBottom = vCubeSides;

    // load dirt + sides of grass to render whole grass block
    if (block == BLOCK_GRASS)
    {
        getBlockDataTexCoord(BLOCK_GRASS_SIDE, uCubeSides, vCubeSides);
        getBlockDataTexCoord(BLOCK_DIRT, uCubeBottom, vCubeBottom);
    }

    // left neighbour
    if (isNeighbouringBlockAir(chunk, x, y, z, DIR_LEFT) &&
        (((axis & CULL_NEGATIVE_X_AXES) != CULL_NEGATIVE_X_AXES) || !forceBlockCull))
    {
        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x, y, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x, y, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x, y + 1.0f, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides + tileHeight));

        chunk.vertices.push_back(glm::vec3(x, y + 1.0f, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides + tileHeight));

        chunk.indices.push_back(baseIndex);
        chunk.indices.push_back(baseIndex + 1);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 3);
        chunk.indices.push_back(baseIndex);
    }

    // right neighbour block
    if (isNeighbouringBlockAir(chunk, x, y, z, DIR_RIGHT) && (((axis & CULL_POSITIVE_X_AXES) != CULL_POSITIVE_X_AXES) || !forceBlockCull))
    {
        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + 1.0f, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides + tileHeight));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + 1.0f, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides + tileHeight));

        chunk.indices.push_back(baseIndex);
        chunk.indices.push_back(baseIndex + 1);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 3);
        chunk.indices.push_back(baseIndex);
    }

    // forward neighbour block
    if (isNeighbouringBlockAir(chunk, x, y, z, DIR_FORWARD) && (((axis & CULL_POSITIVE_Z_AXES) != CULL_POSITIVE_Z_AXES) || !forceBlockCull))
    {
        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x, y, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + 1.0f, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides + tileHeight));

        chunk.vertices.push_back(glm::vec3(x, y + 1.0f, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides + tileHeight));

        chunk.indices.push_back(baseIndex + 0);
        chunk.indices.push_back(baseIndex + 1);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 3);
        chunk.indices.push_back(baseIndex + 0);
    }

    // backward neighbour block
    if (isNeighbouringBlockAir(chunk, x, y, z, DIR_BACKWARD) && (((axis & CULL_NEGATIVE_Z_AXES) != CULL_NEGATIVE_Z_AXES) || !forceBlockCull))
    {
        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x, y, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides));

        chunk.vertices.push_back(glm::vec3(x, y + 1.0f, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides, vCubeSides + tileHeight));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + 1.0f, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides + tileHeight));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeSides + tileWidth, vCubeSides));

        chunk.indices.push_back(baseIndex);
        chunk.indices.push_back(baseIndex + 1);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 3);
        chunk.indices.push_back(baseIndex);
    }

    // top neighbour block
    if (isNeighbouringBlockAir(chunk, x, y, z, DIR_UP) && (((axis & CULL_POSITIVE_Y_AXES) != CULL_POSITIVE_Y_AXES) || !forceBlockCull))
    {

        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x, y + 1.0f, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeTop, vCubeTop));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + 1.0f, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeTop + tileWidth, vCubeTop));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y + 1.0f, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeTop + tileWidth, vCubeTop + tileHeight));

        chunk.vertices.push_back(glm::vec3(x, y + 1.0f, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeTop, vCubeTop + tileHeight));

        chunk.indices.push_back(baseIndex);
        chunk.indices.push_back(baseIndex + 1);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 2);
        chunk.indices.push_back(baseIndex + 3);
        chunk.indices.push_back(baseIndex);
    }

    // bottom neighbour block
    if (isNeighbouringBlockAir(chunk, x, y, z, DIR_DOWN) && (((axis & CULL_NEGATIVE_Y_AXES) != CULL_NEGATIVE_Y_AXES) || !forceBlockCull))
    {

        unsigned int baseIndex = chunk.vertices.size();

        chunk.vertices.push_back(glm::vec3(x, y, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom, vCubeBottom));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y, z));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom + tileWidth, vCubeBottom));

        chunk.vertices.push_back(glm::vec3(x + 1.0f, y, z + 1.0f));
        chunk.textureCoords.push_back(glm::vec2(uCubeBottom + tileWidth, vCubeBottom + tileHeight));

        chunk.vertices.push_back(glm::vec3(x, y, z + 1.0f));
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
int generateChunkHeight(int worldX, int worldZ, int seed)
{
    float scale = 0.3f; // smoothen out the terrain generated

    FastNoiseLite noise;
    noise.SetSeed(seed);
    noise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    noise.SetFractalOctaves(16.0f);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);
    noise.SetFractalLacunarity(2.0f);
    noise.SetFractalGain(0.5f);

    // get the noise value and generate the height from that
    float lowNoise = 0.0f;
    float highNoise = 0.0f;

    float value = 0.0f;

    // generate mountains and plains terrain
    for (int octave = 1; octave <= 16; octave++)
    {
        noise.SetFractalOctaves(octave);
        lowNoise += noise.GetNoise((seed + worldX) * scale, (seed + worldZ) * scale);
        highNoise += noise.GetNoise((seed + 10000 + worldX) * scale, (seed + 10000 + worldZ) * scale);
    }

    lowNoise /= 16.0f;
    highNoise /= 16.0f;

    float select = noise.GetNoise((seed + 20000 + worldX) * scale, (seed + 20000 + worldZ) * scale);
    select = fabs(select);

    value = std::max(highNoise, lowNoise) * select + (1 - select) * std::min(highNoise, lowNoise);
    value = 1.0f - fmod(value, 0.1f);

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

Chunk generateChunkMesh(int chunkX, int chunkZ, int seed,
                        const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks,
                        const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks)
{
    Chunk chunk;
    chunk.chunkX = chunkX;
    chunk.chunkZ = chunkZ;
    chunk.vao = 0;
    chunk.vboTex = 0;
    chunk.vboPos = 0;
    chunk.ebo = 0;
    chunk.visible = true;

    // fill the whole chunk with grass
    int airCount = 0;
    int stoneCount = 0;

    for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
    {
        for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
        {
            int worldX = chunkX * DEFAULT_CHUNK_SIZE + x;
            int worldZ = chunkZ * DEFAULT_CHUNK_SIZE + z;
            // 0, 1

            chunk.heightMap[x][z] = generateChunkHeight(worldX, worldZ, seed);
            int generatedHeight = chunk.heightMap[x][z];

            FastNoiseLite caveNoise;
            caveNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);

            // first fill the void with air
            for (int y = generatedHeight - 1; y < DEFAULT_CHUNK_HEIGHT; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_AIR, false);
            }

            // set top layer to be grass
            setChunkBlock(chunk, x, generatedHeight, z, BLOCK_GRASS, false);

            // fill the middle layer it with dirt
            for (int y = generatedHeight - 10; y < generatedHeight; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_DIRT, false);
            }

            // fill the bottom layer with stone
            for (int y = 10; y < generatedHeight - 10; y++)
            {
                // generate caves if possible
                caveNoise.SetSeed(seed);
                caveNoise.SetFrequency(0.08f);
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

            // fill the very bottom layer with bedrock
            for (int y = 0; y < 10; y++)
            {
                setChunkBlock(chunk, x, y, z, BLOCK_BEDROCK, false);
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
    buildChunkMesh(chunk, true, true);
    uploadChunkMesh(chunk);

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

    chunk.blockData[x][y][z] = block;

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

    int block = chunk.blockData[x][y][z];

    if (!raw)
    {
        block %= CULL_BLOCK;
    }

    return block;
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

    for (int y = 0; y < DEFAULT_CHUNK_HEIGHT; y++)
    {
        for (int x = 0; x < DEFAULT_CHUNK_SIZE; x++)
        {
            for (int z = 0; z < DEFAULT_CHUNK_SIZE; z++)
            {
                chunk.blockData[x][y][z] = BLOCK_AIR;
            }
        }
    }

    chunk.visible = false;
}
