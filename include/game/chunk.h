#pragma once 

#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

#include "shared_constants.h"

#include <unordered_map>

// size of each chunk in blocks
const int DEFAULT_CHUNK_SIZE = 16;
const int DEFAULT_CHUNK_HEIGHT = 128;

struct Chunk {
    
    // mesh data
    std::vector<glm::vec3> vertices = {};    
    std::vector<glm::vec2> textureCoords = {};
    std::vector<unsigned int> indices = {};

    // data of each block inside the chunk in format (x,y,z) 
    int blockData[DEFAULT_CHUNK_SIZE][DEFAULT_CHUNK_HEIGHT][DEFAULT_CHUNK_SIZE];
    // highest elevation of each (x,z) position in chunk
    int heightMap[DEFAULT_CHUNK_SIZE][DEFAULT_CHUNK_SIZE]; 

    // position of chunk in world in chunk coordinates 
    int chunkX = 0;
    int chunkZ = 0;

    unsigned int vao;
    unsigned int vboTex;
    unsigned int vboPos;
    unsigned int ebo;

    bool visible = true;
};

void addBlockToChunk(Chunk& chunk,int block,int x,int y,int z,int axis=CULL_NO_AXES,float u=-1.0f,float v=-1.0f);
void setChunkBlock(Chunk& chunk,int x,int y,int z,int block,bool rebuildMesh=true);
int getChunkBlock(Chunk& chunk,int x,int y,int z,bool raw=false);
Chunk generateChunkMesh(int chunkX,int chunkZ,int seed = 0,
    const std::unordered_map<glm::vec3,int,Vec3Hash,Vec3Equal>& placedBlocks = {},
const std::unordered_map<glm::vec3,int,Vec3Hash,Vec3Equal>& brokenBlocks = {});
void uploadChunkMesh(Chunk& chunk);
void buildChunkMesh(Chunk &chunk, bool generate=true, bool clearMesh=false,int cullAxis = 1000);
void getBlockDataTexCoord(int blockNumber,float& u,float& v);
int isNeighbouringBlockAir(Chunk& chunk,int x,int y,int z,int direction);
void deleteChunkMesh(Chunk& chunk);
void drawChunk(int program,Chunk& chunk,glm::mat4& view,glm::mat4& projection);
int generateChunkHeight(int worldX, int worldZ, int seed);
int getIndexOfChunkVertexPosition(Chunk& chunk,glm::vec3 position);
bool removeFaceFromChunk(Chunk &chunk, glm::vec3 position, int face);
void chunkBoundaryCulling(std::vector<Chunk> &visibleChunks,Chunk& target);
