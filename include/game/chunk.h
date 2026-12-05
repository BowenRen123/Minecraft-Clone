#pragma once 

#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

#include "shared_constants.h"

#include <unordered_map>
#include "FastNoiseLite.h"
#include "unordered_map"

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include "GLFW/glfw3.h"

#include "unordered_set"

// size of each chunk in blocks
const int DEFAULT_CHUNK_SIZE = 16;
const int DEFAULT_CHUNK_HEIGHT = 128;

struct NoiseMap {
    FastNoiseLite treeNoise = {};
    FastNoiseLite heightNoise = {};
    FastNoiseLite caveNoise = {};
};

struct Chunk {
    
    // mesh data
    std::vector<glm::vec3> vertices = {};    
    std::vector<glm::vec2> textureCoords = {};
    std::vector<unsigned int> indices = {};

    // chunk neighbours for fast chunk culling 
    Chunk* left = NULL;
    Chunk* right = NULL;
    Chunk* front = NULL;
    Chunk* back = NULL;

    // enable some blocks to have a continous height position inside its own chunk
    float heightOffsets[DEFAULT_CHUNK_SIZE * DEFAULT_CHUNK_HEIGHT * DEFAULT_CHUNK_SIZE];
    
    // data of each block inside the chunk in format (x,y,z) 
    // int blockData[DEFAULT_CHUNK_SIZE][DEFAULT_CHUNK_HEIGHT][DEFAULT_CHUNK_SIZE];
    int blockData[DEFAULT_CHUNK_SIZE * DEFAULT_CHUNK_HEIGHT * DEFAULT_CHUNK_SIZE];

    // highest elevation of each (x,z) position in chunk
    // int heightMap[DEFAULT_CHUNK_SIZE][DEFAULT_CHUNK_SIZE]; 
    int heightMap[DEFAULT_CHUNK_HEIGHT*DEFAULT_CHUNK_SIZE];
    
    // position of chunk in world in chunk coordinates 
    int chunkX = 0;
    int chunkZ = 0;

    unsigned int vao = 0;
    unsigned int vboTex = 0;
    unsigned int vboPos = 0;
    unsigned int ebo = 0;

    bool visible = true;
    bool free = false;
    bool drawn = false;
};

void addBlockToChunk(Chunk& chunk,int block,int x,int y,int z,int axis=CULL_NO_AXES,float u=-1.0f,float v=-1.0f);
void setChunkBlock(Chunk& chunk,int x,int y,int z,int block,bool rebuildMesh=true);
int getChunkBlock(Chunk& chunk,int x,int y,int z,bool raw=false);
Chunk generateChunkMesh(int chunkX,int chunkZ,int seed = 0,
    const std::unordered_map<glm::vec3,int,Vec3Hash,Vec3Equal>& placedBlocks = {},
const std::unordered_map<glm::vec3,int,Vec3Hash,Vec3Equal>& brokenBlocks = {},
bool buildMesh = true);
void uploadChunkMesh(Chunk& chunk);
void buildChunkMesh(Chunk &chunk, bool generate=true, bool clearMesh=false,int cullAxis = 1000);
int getNeighbourBlock(Chunk &chunk, int x, int y, int z, int direction);
void getBlockFaceTexCoord(int blockNumber,float& u,float& v);
void getBlockCompleteTexCoord(int blockNumber,
float& uTop,float& vTop,float& uBottom,float& vBottom,float& uLeft,float& vLeft,float& uRight,float& vRight,
float& uFront,float& vFront,float& uBack,float& vBack);
int isNeighbouringBlockAir(Chunk& chunk,int x,int y,int z,int direction);
int isNeighbouringBlockWater(Chunk &chunk, int x, int y, int z, int direction);
void deleteChunkMesh(Chunk& chunk);
void drawChunk(int program,Chunk& chunk,glm::mat4& view,glm::mat4& projection);
int generateChunkHeight(int worldX, int worldZ, int seed,FastNoiseLite& noise);
int getIndexOfChunkVertexPosition(Chunk& chunk,glm::vec3 position);
bool removeFaceFromChunk(Chunk &chunk, glm::vec3 position, int face);
void chunkBoundaryCulling(std::vector<Chunk> &visibleChunks,Chunk& target);
void spawnTree(Chunk& chunk,int& x,int& generatedHeight,int& z,int& seed);
float getRandomValue(int x, int z, int seed);
int getChunkMaximumSolidHeight(Chunk& chunk,int x,int z);
void getChunkNeighbours(std::vector<Chunk> &visibleChunks, Chunk &current,
Chunk*& left,Chunk*& right,Chunk*& front,Chunk*& back);
void initNoiseSystems(int seed = 0,bool load=true);
bool chunkInFrustrum(const Chunk &chunk, const glm::mat4 &viewProjection);
void updateChunkMesh(Chunk& chunk, int seed,
                        const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks,
                        const std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks,
                        bool buildMesh);

void setChunkHeight(Chunk& chunk,int& x,int& y,int& z,int& height);
void setChunkBlockHeightOffset(Chunk& chunk,int& x,int& y,int& z,float& offset);
float getChunkBlockHeightOffset(Chunk& chunk,int& x,int& y,int &z);

bool doesChunkExist(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks,glm::ivec2& key,Chunk*& reference);
Chunk* findFirstFreeChunk(std::unordered_map<glm::ivec2,Chunk,Vec2Hash,Vec2Equal>& chunks);