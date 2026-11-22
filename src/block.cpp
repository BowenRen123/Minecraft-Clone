#include "block.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <glad/glad.h>
#include "shader.h"
#include "shared_constants.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "camera.h"


// bottom left corner tile coord in texture space
float u = 0.0;
float v = 0.0;

float vertices[] = {

    // FRONT (+Z)
    // 0, 1, 2, 3
    // Bottom-left, bottom-right, top-right, top-left
    0.0f, 0.0f,  1.0f, u,            v,
     1.0f, 0.0f,  1.0f, u+tileWidth, v,
     1.0f,  1.0f,  1.0f, u+tileWidth, v+tileHeight,
    0.0f,  1.0f,  1.0f, u,            v+tileHeight,

    // BACK (-Z)
    // 4, 5, 6, 7
    0.0f, 0.0f, 0.0f, u,            v,
    0.0f,  1.0f, 0.0f, u,            v+tileHeight,
     1.0f,  1.0f, 0.0f, u+tileWidth, v+tileHeight,
     1.0f, 0.0f, 0.0f, u+tileWidth, v,

    // LEFT (-X)
    // 8, 9, 10, 11
    0.0f, 0.0f, 0.0f, u,            v,
    0.0f, 0.0f,  1.0f, u+tileWidth, v,
    0.0f,  1.0f,  1.0f, u+tileWidth, v+tileHeight,
    0.0f,  1.0f, 0.0f, u,            v+tileHeight,

    // RIGHT (+X)
    // 12, 13, 14, 15
     1.0f, 0.0f,  1.0f, u,            v,
     1.0f, 0.0f, 0.0f, u+tileWidth, v,
     1.0f,  1.0f, 0.0f, u+tileWidth, v+tileHeight,
     1.0f,  1.0f,  1.0f, u,            v+tileHeight,

    // TOP (+Y)
    // 16, 17, 18, 19
    0.0f,  1.0f,  1.0f, u,            v,
     1.0f,  1.0f,  1.0f, u+tileWidth, v,
     1.0f,  1.0f, 0.0f, u+tileWidth, v+tileHeight,
    0.0f,  1.0f, 0.0f, u,            v+tileHeight,

    // BOTTOM (-Y)
    // 20, 21, 22, 23
    0.0f, 0.0f, 0.0f, u,            v,
     1.0f, 0.0f, 0.0f, u+tileWidth, v,
     1.0f, 0.0f,  1.0f, u+tileWidth, v+tileHeight,
    0.0f, 0.0f,  1.0f, u,            v+tileHeight
};

unsigned int indices[] = {

    // FRONT (+Z)
    0, 1, 2,
    2, 3, 0,

    // BACK (-Z)
    4, 5, 6,
    6, 7, 4,

    // LEFT (-X)
    8, 9, 10,
    10, 11, 8,

    // RIGHT (+X)
    12, 13, 14,
    14, 15, 12,

    // TOP (+Y)
    16, 17, 18,
    18, 19, 16,

    // BOTTOM (-Y)
    20, 21, 22,
    22, 23, 20
};


// texture coords for block crack based on its breaking state
void getDestroyStageUV(int state,float& u,float& v) {
    u = 0.0f;
    v = 0.0f;

    if (state < 0 || state > 9) return;
    u = state * tileWidth;
}

float getMiningState(float progress) {

    // no broken stage / dont apply cracks here
    if (progress <= 0.0f) return -1;
    
    // breaking stages / apply crakes 
    int stage = (int)(progress * 10);
    return std::min(stage,9);
}

// check if a particular block require a tool to mine it
float doesBlockRequireTool(int blockID) {
    return !(blockID == BLOCK_GRASS || blockID == BLOCK_DIRT);
}

float getMiningSpeed(int tool) {
    switch (tool) {
        case BARE_HAND: 
            return 1.0f;
    }

    return 0.0001f;
}

// for block breaking transition
float getBlockHardness(int block) {

    switch (block) {
        case BLOCK_DIRT:
            return 0.5f;
        case BLOCK_GRASS:
            return 0.5f;
        case BLOCK_PLAINSTONE:
            return 2.0f;
        case BLOCK_COBBLESTONE:
            return 2.0f;
        case BLOCK_BEDROCK:
            return -1.0f;
    }

    return 1000000.0f;
}

void changeBlock(Block& block,int blockID,int stage) {
    float u = 0.0f,v = 0.0f;

    if (blockID != BLOCK_CRACK) {
        getBlockDataTexCoord(blockID,u,v);
    } else {
        getDestroyStageUV(stage,u,v);
    }

    //  0.0f, 0.0f,  1.0f, u,            v,
    //  1.0f, 0.0f,  1.0f, u+tileWidth, v,
    //  1.0f,  1.0f,  1.0f, u+tileWidth, v+tileHeight,
    // 0.0f,  1.0f,  1.0f, u,            v+tileHeight,

    float bottomLeft[] = {u,v};
    float bottomRight[] = {u+tileWidth,v};
    float topRight[] = {u+tileWidth,v+tileHeight};
    float topLeft[] = {u,v+tileHeight};

    glBindVertexArray(block.vao);
    glBindBuffer(GL_ARRAY_BUFFER,block.vbo);

    for (int i = 0;i < 6;i++) {
        int delta = 20 * i;
        glBufferSubData(GL_ARRAY_BUFFER,(3+delta)*sizeof(float),2*sizeof(float),bottomLeft);
        glBufferSubData(GL_ARRAY_BUFFER,(8+delta)*sizeof(float),2*sizeof(float),bottomRight);
        glBufferSubData(GL_ARRAY_BUFFER,(13+delta)*sizeof(float),2*sizeof(float),topRight);
        glBufferSubData(GL_ARRAY_BUFFER,(18+delta)*sizeof(float),2*sizeof(float),topLeft);
    }

    glBindVertexArray(0);
}

unsigned int loadTexture(char* path) {
 
    stbi_set_flip_vertically_on_load(true);

    int width, height, nrChannels;

    unsigned char *pixels = stbi_load(path, &width, &height, &nrChannels, 0);

    if (!pixels)
    {
        printf("stbi failed to load texture from path: %s \n", path);
    }

    // create texture and configure it
    uint32_t texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    GLenum format;
    GLenum internalFormat;

    if (nrChannels == 1)
    {
        format = GL_RED;
        internalFormat = GL_RED;
    }
    else if (nrChannels == 3)
    {
        format = GL_RGB;
        internalFormat = GL_SRGB;
    }
    else if (nrChannels == 4)
    {
        format = GL_RGBA;
        internalFormat = GL_SRGB_ALPHA;
    }

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(pixels);

    return texture;
}

Block createBlock(char *path,glm::vec3 position=glm::vec3(0.0f))
{

    Block b;

    uint32_t vao, vbo, ebo;

    glGenVertexArrays(1,&vao);
    glGenBuffers(1,&vbo);
    glGenBuffers(1,&ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices),indices,GL_STATIC_DRAW);

    glBindVertexArray(0);

    b.vao = vao;
    b.vbo = vbo;
    b.ebo = ebo;
    b.texture = loadTexture(path);
    b.position = position;

    return b;
}

void drawBlock(Block &block, Camera &camera, int programID)
{

    // do matrix calculations
    glm::mat4 projection = glm::perspective(glm::radians(camera.zoom),
                                            (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT, 0.1f, 100.0f);
    glm::mat4 view = getViewMatrix(camera);
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, block.position);

    glUseProgram(programID);
    // set uniforms 
    setUniformMat4(programID, "projection", projection);
    setUniformMat4(programID, "view", view);
    setUniformMat4(programID, "model", model);
    setUniformInt(programID, "tex", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(block.vao);
    glBindTexture(GL_TEXTURE_2D, block.texture);

    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D,0);
}

void deleteBlock(Block &block)
{
    glDeleteTextures(1, &block.texture);
    glDeleteBuffers(1, &block.vbo);
    glDeleteBuffers(1, &block.ebo);
    glDeleteVertexArrays(1, &block.vao);
}
