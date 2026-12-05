 

#include "item.h"
#include <stdio.h>
#include "stb_image.h"
#include "shader.h"

#ifndef GLM_ENABLE_EXPERIMENTAL
#define GLM_ENABLE_EXPERIMENTAL
#endif

#include "glm/gtx/euler_angles.hpp"

// bottom left corner tile coord in texture space
float U = 0.0;
float V = 0.0;

float Vertices[] = {

    // FRONT (+Z)
    // 0, 1, 2, 3
    // Bottom-left, bottom-right, top-right, top-left
    0.0f, 0.0f,  1.0f, U,            V,
     1.0f, 0.0f,  1.0f, U+tileWidth, V,
     1.0f,  1.0f,  1.0f, U+tileWidth, V+tileHeight,
    0.0f,  1.0f,  1.0f, U,            V+tileHeight,
};

unsigned int Indices[] = {

    // FRONT (+Z)
    0, 1, 2,
    2, 3, 0,
};


int getItemStackSize(int itemID) {
    
    if (itemID == ITEM_STICK || 
        itemID == BLOCK_AIR || 
        itemID == BLOCK_DIRT || 
        itemID == BLOCK_OAK_LOG || 
        itemID == BLOCK_OAK_PLANKS ||
        itemID == BLOCK_COBBLESTONE || 
        itemID == BLOCK_CRAFTING_TABLE) {
        return 64;
    }

    return 0;
}

bool cullFaceEnable = true;

void drawItem(DroppedItem& dropped,Camera& camera,glm::mat4& projection,int& shader) {
    
    float uniformScale = 0.25f;
    
    if (dropped.isBlock) {
        glEnable(GL_CULL_FACE);
        drawBlockEx(dropped.block,camera,shader,projection,
            dropped.rotX,dropped.rotY,dropped.rotZ,uniformScale,uniformScale,uniformScale);
    } else {
        glDisable(GL_CULL_FACE);
        drawItemEx(dropped.item,camera,shader,projection,
            dropped.rotX,dropped.rotY,dropped.rotZ,uniformScale,uniformScale,uniformScale);
    }

}


void drawItemModelled(Item& item,glm::vec3& location,int& programID,
float& aspectRatio,float& scaleX,float& scaleY,float& scaleZ,
float& rotX,float& rotY,float& rotZ) {
     // do matrix calculations

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, location);
    model = glm::scale(model,glm::vec3(scaleX,scaleY,scaleZ));
    
    glUseProgram(programID);
    // set uniforms 
    
    setUniformMat4(programID, "model", model);
    setUniformInt(programID, "tex", 0);
    setUniformFloat(programID,"aspectRatio",aspectRatio);

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(item.vao);
    glBindTexture(GL_TEXTURE_2D, item.texture);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D,0);
}


void drawItemEx(Item &item, Camera &camera, int programID, const glm::mat4& projection,
float& rotX,float& rotY,float& rotZ,float& scaleX,float& scaleY,float& scaleZ) {
     // do matrix calculations
    glm::mat4 view = getViewMatrix(camera);
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, item.position);
    model = glm::scale(model,glm::vec3(scaleX,scaleY,scaleZ));
    
    glm::mat4 rotation = glm::eulerAngleXYZ(
        glm::radians(rotX),
        glm::radians(rotY),
        glm::radians(rotZ)
    );

    model *= rotation;

    glUseProgram(programID);
    // set uniforms 
    setUniformMat4(programID, "projection", projection);
    setUniformMat4(programID, "view", view);
    setUniformMat4(programID, "model", model);
    setUniformInt(programID, "tex", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(item.vao);
    glBindTexture(GL_TEXTURE_2D, item.texture);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D,0);
}


Item createItem(char *path,glm::vec3 position) {
    
    Item item = {};

    uint32_t vao, vbo, ebo;

    glGenVertexArrays(1,&vao);
    glGenBuffers(1,&vbo);
    glGenBuffers(1,&ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(Vertices),Vertices,GL_STATIC_DRAW);


    // vertex positions
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    
    // texture positions
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(Indices),Indices,GL_STATIC_DRAW);

    glBindVertexArray(0);

    item.vao = vao;
    item.vbo = vbo;
    item.ebo = ebo;
    item.texture = loadTexture(path);
    item.position = position;

    return item;
}

Item createItemEx(unsigned int textureID,int itemID,glm::vec3 position) {
    Item item = createItem(textureID,position);
    changeItem(item,itemID);
    
    return item;
}

// pass item atlas to this function
Item createItem(unsigned int textureID,glm::vec3 position) {
    Item item = {};

    uint32_t vao, vbo, ebo;

    glGenVertexArrays(1,&vao);
    glGenBuffers(1,&vbo);
    glGenBuffers(1,&ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(Vertices),Vertices,GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(Indices),Indices,GL_STATIC_DRAW);

    glBindVertexArray(0);

    item.vao = vao;
    item.vbo = vbo;
    item.ebo = ebo;
    item.texture = textureID;
    item.position = position;

    return item;
}

void deleteItem(Item& item) {
    glDeleteTextures(1, &item.texture);
    glDeleteBuffers(1, &item.vbo);
    glDeleteBuffers(1, &item.ebo);
    glDeleteVertexArrays(1, &item.vao);
}

// get the bottom left u,v code of texture inside its terrain atlas based on block code number
void getItemDataTexCoord(int item, float &u, float &v)
{
    if (item == ITEM_STICK) {
        u = 0.3125;
        v = 0.7500;
    }

}

void changeItem(Item& item,int itemID) {
    float u = 0.0f;
    float v = 0.0f;

    getItemDataTexCoord(itemID,u,v);

    //  0.0f, 0.0f,  1.0f, u,            v,
    //  1.0f, 0.0f,  1.0f, u+tileWidth, v,
    //  1.0f,  1.0f,  1.0f, u+tileWidth, v+tileHeight,
    // 0.0f,  1.0f,  1.0f, u,            v+tileHeight,

    float bottomLeft[] = {u,v};
    float bottomRight[] = {u+tileWidth,v};
    float topRight[] = {u+tileWidth,v+tileHeight};
    float topLeft[] = {u,v+tileHeight};

    glBindVertexArray(item.vao);
    glBindBuffer(GL_ARRAY_BUFFER,item.vbo);

     
    glBufferSubData(GL_ARRAY_BUFFER,3*sizeof(float),2*sizeof(float),bottomLeft);
    glBufferSubData(GL_ARRAY_BUFFER,8*sizeof(float),2*sizeof(float),bottomRight);
    glBufferSubData(GL_ARRAY_BUFFER,13*sizeof(float),2*sizeof(float),topRight);
    glBufferSubData(GL_ARRAY_BUFFER,18*sizeof(float),2*sizeof(float),topLeft);

    glBindVertexArray(0);
}


void drawItem(Item &item, Camera &camera, int programID, const glm::mat4& projection) {
    
    // do matrix calculations
    glm::mat4 view = getViewMatrix(camera);
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, item.position);

    glUseProgram(programID);
    // set uniforms 
    setUniformMat4(programID, "projection", projection);
    setUniformMat4(programID, "view", view);
    setUniformMat4(programID, "model", model);
    setUniformInt(programID, "tex", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(item.vao);
    glBindTexture(GL_TEXTURE_2D, item.texture);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D,0);
}

unsigned int loadTextureIt(char* path) {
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
