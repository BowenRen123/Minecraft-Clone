#pragma once 
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "camera.h"
#include "chunk.h"

struct Block {
    glm::vec3 position; // position in scene (world coordinates)
    unsigned int texture;

    uint32_t vao;
    uint32_t ebo;
    uint32_t vbo;
}; 

Block createBlock(char *path,glm::vec3 position);
Block createBlockEx(unsigned int textureID,int ID,glm::vec3 position=glm::vec3(0.0f));
Block createBlock(unsigned int textureID,glm::vec3 position=glm::vec3(0.0f));
void deleteBlock(Block& block);
void drawBlock(Block &block, Camera &camera, int programID, const glm::mat4& projection);
void drawBlockModelled(Block& block,glm::vec3& location,int& modelProgram,float& aspectRatio,
float& scaleX,float& scaleY,float& scaleZ,float& rotX,float& rotY,float& rotZ);
unsigned int loadTexture(char* path);
float getBlockHardness(int block);
float getMiningSpeed(int tool);
float getMiningState(float progress);
void getDestroyStageUV(int state,float& u,float& v);
void changeBlock(Block& block,int blockID,int stage = 0);
float doesBlockRequireTool(int blockID);
void drawBlockEx(Block &block, Camera &camera, int programID, const glm::mat4& projection,
float& rotX,float& rotY,float& rotZ,float& scaleX,float& scaleY,float& scaleZ);

