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

struct Game {
    GLFWwindow* window;
    int shader;
    int crosshairShader;
    int crackBlockShader;
    bool running;
    Level level;
    AudioSystem audioSystem;
    DebugWindow debugWindow;
};

void init(Game& game);
void run(Game& game);
void quit(Game& game);
void render(Game& game);
void update(Game& game,float dt);
void processAudio(AudioSystem& audioSystem,Level& player,const bool& playBreakSound=false);

// IO
void centerWindow(GLFWwindow* window);
void frameBufferSizeCallback(GLFWwindow* window,int width,int height);
void processKeyboardInput(GLFWwindow* window,float dt);
void processMousecallback(GLFWwindow* window,double x,double y);

void placeBlock(Level& level);
void breakBlock(Level& level,float dt,AudioSystem& audioSystem);
void updateBlockBreaking(Chunk& chunk,Player& player,glm::vec3& currentBlockPosition,int& block,float& dt);
void applyGravity(Game& game,float dt);
void collisionDetection(GLFWwindow* window);
void updateAllChunks(Game& game);
int randomInt(int min, int max);


unsigned int loadTexture(char* path);
void runChunkThread(bool& running);

#define PRINT_UNIQUE_MSG(x) printf("%s %d\n",x,glfwGetTime());
