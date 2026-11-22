#pragma once


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include "GLFW/glfw3.h"
#include "chunk.h"

#include "debug.h"

struct Player {
    glm::vec3 position = glm::vec3(0.0f,0.0f,0.0f);
    glm::vec3 positionLastFrame = position;

    bool crouching = false;
    bool onGround = true;

    // for strafing
    double lastMovementTime = 0;
    double elapsedMovementTime = 0;

    glm::vec3 previousVelocity = glm::vec3(0.0f);

    // breaking blocks
    double lastHit = 0;
    double elapsedHit = 0;

    DebugWindow debugWindow = {};

    // used to render the correct sequence of stepping audio
    int stepIndex = 0;
    int hitIndex = 0;
};

bool isPlayerMoving(Player& player);
void updatePlayer(Player& player,Camera& camera,bool& doRender,std::vector<Chunk>& visibleChunks);
int randomIntPlayer(int min, int max);
int getPlayerStandingBlock(std::vector<Chunk>& visibleChunks,Player& player);
int generateRandomPlayerAudioIndex(Player &player, std::vector<Chunk> &chunks, int type,
                                    int &upperBound, int &lowerBound);
void getAudioOutputIndexBounds(int type, int block, int &lower, int &upper);