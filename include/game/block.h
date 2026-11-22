#pragma once 
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "camera.h"
#include "chunk.h"

struct Block {
    glm::vec3 position; // position in scene
    unsigned int texture;

    uint32_t vao;
    uint32_t ebo;
    uint32_t vbo;
}; 

Block createBlock(char *path,glm::vec3 position);
void deleteBlock(Block& block);
void drawBlock(Block &block, Camera &camera, int programID);
unsigned int loadTexture(char* path);
float getBlockHardness(int block);
float getMiningSpeed(int tool);
float getMiningState(float progress);
void getDestroyStageUV(int state,float& u,float& v);
void changeBlock(Block& block,int blockID,int stage = 0);
float doesBlockRequireTool(int blockID);