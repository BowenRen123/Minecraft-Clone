#include "debug.h"
#include "level.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "cstdarg"

namespace {
bool debugWindowVisible = false;
}

void addDebugText(DebugWindow& window,char* format,...) {
    char buffer[256];

    va_list args;
    va_start(args, format);

    vsnprintf(buffer, sizeof(buffer), format, args);

    va_end(args);

    window.texts.push_back(std::string(buffer));
}

DebugWindow initDebugWindow(GLFWwindow* window,char* title) {
    IMGUI_CHECKVERSION();
    
    ImGui::CreateContext();

   
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init("#version 330");

    ImGui::StyleColorsDark();

    DebugWindow dbgWindow = {};
    dbgWindow.title = title;

    return dbgWindow;
}

void toggleDebugWindow() {
    debugWindowVisible = !debugWindowVisible;
}

void renderDebugWindow(DebugWindow& debugWindow,Level& level) {
    
    Player& player = level.player;
    glm::vec3 lastPlayerPos = player.previousVelocity;

    if (!debugWindowVisible)
        return; 

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();

    ImGui::NewFrame();

    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(
        ImVec2(io.DisplaySize.x - 10.0f, 10.0f),
        ImGuiCond_Always,
        ImVec2(1.0f, 0.0f));

    ImGui::Begin(debugWindow.title,nullptr,ImGuiWindowFlags_AlwaysAutoResize);

    // // show player position
    // ImGui::Text("Current Position x:%.2f y:%.2f z:%.2f ",
    //     player.position.x,player.position.y,player.position.z);
    // // position of last frame
    // ImGui::Text("Previous Position x:%.2f y:%.2f z:%.2f ",
    //     player.positionLastFrame.x,player.positionLastFrame.y,player.positionLastFrame.z);

    // // previous speed
    // ImGui::Text("Previous Velocity x:%.2f y:%.2f z:%.2f ",
    // player.previousVelocity.x,player.previousVelocity.y,player.previousVelocity.z);

    DebugWindow& playerDebugWindow = player.debugWindow;
    for (const std::string& text : playerDebugWindow.texts) {
        ImGui::TextUnformatted(text.c_str());
    }

    ImGui::End();   


    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    
    playerDebugWindow.texts.clear();
}

 

void shutdownImGui() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();
}
