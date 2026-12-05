#pragma once 

#include "dropped_item.h"
#include "shared_constants.h"

void drawItem(DroppedItem& item,Camera& camera,glm::mat4& projection,int& shader);
void drawItem(Item &item, Camera &camera, int programID, const glm::mat4& projection);
void drawItemEx(Item &item, Camera &camera, int programID, const glm::mat4& projection,
float& rotX,float& rotY,float& rotZ,float& scaleX,float& scaleY,float& scaleZ);
void drawItemModelled(Item& item,glm::vec3& location,int& programID,
float& aspectRatio,float& scaleX,float& scaleY,float& scaleZ,
float& rotX,float& rotY,float& rotZ);
Item createItemEx(unsigned int textureID,int itemID,glm::vec3 position=glm::vec3(0.0f));
Item createItem(char *path,glm::vec3 position);
Item createItem(unsigned int textureID,glm::vec3 position=glm::vec3(0.0f));
void deleteItem(Item& item);
void drawItem(Item &item, Camera &camera, int programID, const glm::mat4& projection);
unsigned int loadTextureIt(char* path);
void getItemDataTexCoord(int item, float &u, float &v);
void changeItem(Item& item,int itemID);
int getItemStackSize(int itemID);