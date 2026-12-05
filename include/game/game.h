#pragma once
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include "level.h"

#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "stb_image.h"
 
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "audio.h"

#include <stdio.h>
#include <stdbool.h>

#include "debug.h"
#include "texture_library.h"

#include "menu.h"
#include "font.h"

#include "input.h"

#include "inventory.h"


struct Game {
    GLFWwindow* window = NULL;
    int shader = 0;
    int crosshairShader = 0;
    int crackBlockShader = 0;
    int modelShader = 0;
    int guiShader = 0;
    int fontShader = 0;
    bool running = 0;
    Level level = {};
    AudioSystem audioSystem = {}; 
    DebugWindow debugWindow = {};

    TextureLibrary textureLibrary = {};
    Menus menuSystem = {};
    Font font = {};
};

void init(Game& game);
void run(Game& game);
void quit(Game& game);
void render(Game& game);
void update(Game& game,float dt);
void processAudio(AudioSystem& audioSystem,Level& player,const bool& playBreakSound=false,
const bool& playSplashSound=false);

// IO
void centerWindow(GLFWwindow* window);
void framebufferResizeCallback(GLFWwindow* window,int width,int height);
void processKeyboardInput(GLFWwindow* window,float dt);
void processMousecallback(GLFWwindow* window,double x,double y);


void placeBlock(Level& level);
void breakBlock(Level& level,float dt,AudioSystem& audioSystem,unsigned int& textureAtlas,unsigned int& itemAtlas);
void updateBlockBreaking(Chunk& chunk,Player& player,glm::vec3& currentBlockPosition,int& block,float& dt);
void applyGravity(Game& game,float dt);
void collisionDetection(GLFWwindow* window);
void updateAllChunks(Game& game);
int randomInt(int min, int max);
 
void scrollCallback(GLFWwindow* window,double xOffset,double yOffset);

unsigned int loadTexture(char* path);
bool playAvailableVariant(AudioSystem& audioSystem,int first,int last,int preferred);


#define PRINT_UNIQUE_MSG(x) printf("%s %d\n",x,(int) glfwGetTime());
