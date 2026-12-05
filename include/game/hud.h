#pragma once

#include "Game.h"
#include "crosshair.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"


struct HotBarSlot {
    std::vector<glm::vec2> vertices = {};
    std::vector<glm::vec2> texCoords = {};
    std::vector<unsigned int> indices = {};
    unsigned int vao = 0;
    unsigned int vboPos = 0;
    unsigned int vboTex = 0;
    unsigned int ebo = 0;
    glm::mat4 transform = glm::mat4(1.0f);

    // width and height of texture in ndc 
    float width = 0.0f;
    float height = 0.0f;

    bool selected = false;
};

struct Heart {
    int type = FULL_HEART;

    std::vector<glm::vec2> vertices = {};
    std::vector<glm::vec2> texCoords = {};
    std::vector<unsigned int> indices = {};
    unsigned int vao = 0;
    unsigned int vboPos = 0;
    unsigned int vboTex = 0;
    unsigned int ebo = 0;
    glm::mat4 transform = glm::mat4(1.0f);

    // width and height of texture in ndc 
    float width = 0.0f;
    float height = 0.0f;
};

void initHud();
void drawHud(Game& game,unsigned int& guiTexture,unsigned int& iconTexture,int& shader,int& modelShader,Font& font,int& fontShader);
void drawHotBar(int& shader,unsigned int& guiTexture,Player& player,Inventory& inventory,int& modelProgram,
int& modelShader,Font& font,int& fontShader);
void drawHealthBar(int& shader,unsigned int& iconTexture,Player& player);
void closeHud();
void updateHud(float uvRatio=1.0f);

void initSelectedHotBarStrip(bool init=true,float uiRatio = 1.0);
void initUnselectedHotBarStrip(bool init=true,float uiRatio = 1.0);
void initHalfHeart(bool init=true,float uiRatio = 1.0);
void initFullHeart(bool init=true,float uiRatio = 1.0);
void initEmptyHeart(bool init=true,float uiRatio = 1.0);

void cleanHotbarSlot(HotBarSlot& selectedSlot);
void cleanHeart(Heart& heart);

void getHudTexInfo(int ID,float& u,float& v,float& w,float& h);