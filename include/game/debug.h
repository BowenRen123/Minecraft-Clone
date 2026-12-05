#pragma once

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include "GLFW/glfw3.h"
#include "vector"
#include <iostream>

struct Level;

#define MAXIMUM_TEXTS 16

struct DebugWindow {
    char* title;
    std::vector<std::string> texts = {};    
};

DebugWindow initDebugWindow(GLFWwindow* window,char* title="Debug Window");
void shutdownImGui();
void toggleDebugWindow();
void renderDebugWindow(DebugWindow& debugWindow,Level& level);
void addDebugText(DebugWindow& window,char* format,...);
