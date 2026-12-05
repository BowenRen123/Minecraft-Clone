#pragma once

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <vector>

#include "shader.h"

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include "GLFW/glfw3.h"

struct Font {
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int ebo = 0;

    float width = 0;
    float height = 0;

    unsigned int fontAtlas = 0;
};  

// scaleX and scaleY are the proportion of the window's width and height between 0.0f and 1.0f

// draw the text fonts at ndc position on screen scaled with size
void drawText(int& fontShader,Font& font,glm::vec2& position,float& scaleX,float& scaleY,glm::vec3& color,char* text,float aspectRatio);
void drawText(int& fontShader,Font& font,glm::vec2& position,float& scaleX,float& scaleY,float r,float g,float b,char* text,float aspectRatio);

void changeFontUV(Font& font,char& ch);

void getFontUV(char& ch,float& u,float& v);

// initialise all the font
Font openFont(unsigned int& fontTexture,bool init=true);
void closeFont(Font& font);
