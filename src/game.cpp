#include <stdio.h>
#include "game.h"
#include "shader.h"
#include "camera.h"
#include "block.h"
#include "crosshair.h"
#include "string.h"
#include <cmath>
#include <algorithm>
#include "raycast.h"
#include "chunk.h"
#include "shared_constants.h"
#include "time.h"
#include "level.h"
#include "audio.h"
#include "texture_library.h"
#include <random>
#include "hud.h"
#include "input.h"

#include "crafting.h"

glm::vec3 previousCameraPosition;
glm::vec3 lastOnGroundCameraPosition;

// last block player was looking at
glm::vec3 lastBlockPositionLookedAt;
float progress = 0.0;

// view distances in chunks
int viewDistance = 4;

static bool wasLeftPressed = false;
static bool wasRightPressed = false;
static bool wasUpPressed = false;
static bool wasDownPressed = false;
static bool wasSpacePressed = false;
static bool wasDeveloperPressed = false;

static bool wasEscapePressed = false;

static bool wasQPressed = false;

static bool wasKPressed = false;

static bool wasF11Pressed = false;

static bool wasEPressed = false;

// this should be set to false for user's experience but developer should toggle it for debugging
static bool developerMode = false;

float aspect = (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT;

float jumpBuffer = 0.0f;
bool previousGroundState = false;

float now;
float delta;

bool firstMouse = true;
double lastX = 0;
double lastY = 0;

float gravity = 20.0f;
float fallSpeed = 0.0f;

int inventory = BLOCK_COBBLESTONE;

bool fullScreen = false;

glm::mat4 projection = glm::mat4(1.0f);
glm::mat4 view = glm::mat4(1.0f);
glm::mat4 projectionView = glm::mat4(1.0f);

Block crack;

int seed = rand();

int savedX, savedY, savedWidth, savedHeight;

bool dragging = false;


void scrollCallback(GLFWwindow *window, double xOffset, double yOffset)
{
    Game &game = (*(Game *)glfwGetWindowUserPointer(window));
    Player &player = game.level.player;

    // prevent accidental scrolling or haste scrolling
    float threshold = 0.30f;
    if (abs(yOffset) < threshold)
        return;

    // scroll up
    if (yOffset != 0.0f)
    {
        if (yOffset > 0)
        {
            player.slotIndex += 1;
        }
        else
        {
            // scroll down
            player.slotIndex -= 1;
        }

        if (player.slotIndex < 0)
            player.slotIndex = 8;
        else if (player.slotIndex > 8)
            player.slotIndex = 0;
    }
}

void processMousecallback(GLFWwindow *window, double x, double y)
{
    Game &game = (*(Game *)glfwGetWindowUserPointer(window));
    Level &level = game.level;
    Player &player = level.player;
    Inventory &inventory = *player.inventory;
    bool &doRender = level.doRender;
    Camera &camera = level.camera;
    Menus &menuSystem = game.menuSystem;
    bool inMenu = menuSystem.activeMenu != NO_MENU;

    int &activeMenu = menuSystem.activeMenu;

    if (firstMouse)
    {
        lastX = x;
        lastY = y;
        firstMouse = false;
        return;
    }

    double deltaX = x - lastX;
    double deltaY = y - lastY;

    float epsilon = 1e-5f;

    if (fabs(deltaX) > epsilon || fabs(deltaY) > epsilon)
    {
        doRender = true;
    }

    lastX = x;
    lastY = y;

    if (!inMenu)
    {
        processMouseMovement(camera, deltaX, -deltaY, delta);
    }
}

void framebufferResizeCallback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);

    int frameWidth = 0, frameHeight = 0;
    glfwGetFramebufferSize(window, &frameWidth, &frameHeight);

    // set window aspect ratio to 16:9
    if (frameHeight != 0)
    {
    }

    Game &game = *(Game *)glfwGetWindowUserPointer(window);
    Level &level = game.level;
    Camera &camera = level.camera;
    Menus &menuSystem = game.menuSystem;

    if (frameHeight <= 0 || frameWidth <= 0)
        return;

    float aspect = (float)frameWidth / (float)frameHeight;
    projection = glm::perspective(glm::radians(camera.zoom), aspect, 0.1f, (float)(viewDistance * DEFAULT_CHUNK_SIZE));
    projectionView = projection * view;

    float uiRatio = std::min((float)width / (float)SCREEN_WIDTH,
                             (float)height / (float)SCREEN_HEIGHT);

    updateHud(uiRatio);
    updateAllMenus(menuSystem, uiRatio);
}

void processKeyboardInput(GLFWwindow *window, float dt)
{
    Game &game = *(Game *)glfwGetWindowUserPointer(window);
    Level &level = game.level;
    bool &doRender = level.doRender;
    bool &crouching = level.player.crouching;
    Camera &camera = level.camera;
    Player &player = level.player;
    AudioSystem &audioSystem = game.audioSystem;
    Menus &menuSystem = game.menuSystem;
    auto &chunks = level.chunks;
    TextureLibrary &textureLibrary = game.textureLibrary;
    Inventory &inventory = *player.inventory;
    CraftingTable &craftingTable = menuSystem.craftingTable;

    float oldCameraY = camera.position.y;

    bool inMenu = menuSystem.activeMenu != NO_MENU;

    int &activeMenu = menuSystem.activeMenu;

    glm::vec3 oldCameraPos = camera.position;

    CameraMovement dir = IDLE;

    bool kPressed = glfwGetKey(window, GLFW_KEY_K);
    if (kPressed && !wasKPressed)
    {
        int cursorMode = glfwGetInputMode(window, GLFW_CURSOR);
        if (cursorMode != GLFW_CURSOR_DISABLED)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        else
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
    }

    wasKPressed = kPressed;

    bool F11Pressed = glfwGetKey(window, GLFW_KEY_F11);
    if (F11Pressed && !wasF11Pressed)
    {

        GLFWmonitor *monitor = glfwGetPrimaryMonitor();

        if (!fullScreen)
        {
            const GLFWvidmode *mode = glfwGetVideoMode(monitor);

            if (mode)
            {
                glfwGetWindowPos(window, &savedX, &savedY);
                glfwGetWindowSize(window, &savedWidth, &savedHeight);

                glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);

                fullScreen = true;
            }
        }
        else
        {
            glfwSetWindowMonitor(window, nullptr, savedX, savedY, savedWidth, savedHeight, 0);

            fullScreen = false;
        }
    }

    wasF11Pressed = F11Pressed;

    // key slots
    for (int i = 0; i < 9; i++)
    {
        if (glfwGetKey(window, GLFW_KEY_1 + i) == GLFW_PRESS && !inMenu)
        {
            player.slotIndex = i;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        dir = FORWARD;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        dir = LEFT;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        dir = BACKWARD;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        dir = RIGHT;
    }

    bool escapePressed = glfwGetKey(window, GLFW_KEY_ESCAPE);
    if (escapePressed == GLFW_PRESS && !wasEscapePressed)
    {
        if (!inMenu)
        {
            glfwSetWindowShouldClose(window, true);
        }

        if (activeMenu == CRAFTING_MENU)
        {
            toggleCraftingTable(menuSystem, window, firstMouse,player,textureLibrary,camera);
        }
        else if (activeMenu == INVENTORY_MENU)
        {
            toggleInventory(menuSystem, window, firstMouse,player,textureLibrary,camera);
        }
    }

    wasEscapePressed = escapePressed;

    bool devPressed = glfwGetKey(window, GLFW_KEY_P);
    if (devPressed && !wasDeveloperPressed)
    {
        developerMode = !developerMode;

        if (developerMode)
        {
            camera.speed = 10 * DEFAULT_SPEED;
        }
        else
        {
            camera.speed = DEFAULT_SPEED;
        }
    }

    wasDeveloperPressed = devPressed;

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
    {

        for (auto &[position, chunk] : chunks)
        {
            deleteChunkMesh(chunk);
        }

        level.seed = rand();
        player.seed = level.seed;
        // change seed of noise
        initNoiseSystems(player.seed, false);
        spawnPlayer(player, chunks, level.seed, level.placedBlocks, level.brokenBlocks);
    }

    static bool wasF3Pressed = false;
    bool f3Pressed = glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS;

    if (f3Pressed && !wasF3Pressed)
    {
        toggleDebugWindow();
        doRender = true;
    }

    wasF3Pressed = f3Pressed;

    bool spacePressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
    // space key pressed -> jump
    if (spacePressed && !inMenu)
    {
        jumpBuffer = 0.12f;
    }

    wasSpacePressed = spacePressed;

    bool qPressed = glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS;

    // drop item
    if (qPressed && !wasQPressed)
    {

        glm::vec3 position = camera.position + 2.0f * camera.front;
        glm::vec3 hitPosition = glm::vec3(1.0f);
        glm::vec3 normal = glm::vec3(1.0f);
        int index = 0;

        if (performRayCast(camera, hitPosition, normal, chunks, index) && index != -1)
        {
            float distance = glm::distance(hitPosition, camera.position);

            if (distance < 3.0f && camera.pitch < -45)
            {
                position = camera.position - 4.0f * camera.front;
            }
        }

        auto &droppedItems = level.droppedItems;

        int &heldIndex = player.slotIndex;
        auto &held = inventory.hotbar[heldIndex];

        int itemID = held.itemID;

        if (held.quantity >= 1)
        {

            DroppedItem item = spawnDroppedItem(position, itemID, textureLibrary.terrain, textureLibrary.items, false);

            if (item.ID != BLOCK_AIR)
            {
                droppedItems.insert({item.position, item});
            }

            held.quantity--;

            if (held.quantity <= 0)
            {
                held.empty = true;
                held.quantity = 0;
                held.block = {};
                held.item = {};
                held.itemID = BLOCK_AIR;
            }
        }
    }

    wasQPressed = qPressed;

    double &lastPlayerHit = level.player.lastHit;
    double &elapsedPlayerHit = level.player.elapsedHit;

    bool leftPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT_BRACKET) == GLFW_PRESS;
    bool rightPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_BRACKET) == GLFW_PRESS;

    processInventoryInput(leftPressed,rightPressed,wasLeftPressed,wasRightPressed,
    inventory,textureLibrary,window,doRender,menuSystem,player,camera,dragging);

    processCraftingTableInput(leftPressed,rightPressed,wasLeftPressed,wasRightPressed,
    inventory,craftingTable,textureLibrary,window,doRender,menuSystem,player,camera,dragging);
    
    if (leftPressed && !inMenu)
    {
        int temp = 0;

        if (!wasLeftPressed)
        {
            lastPlayerHit = glfwGetTime();
            elapsedPlayerHit = 0.0f;
            player.hitIndex = generateRandomPlayerAudioIndex(player, chunks, HIT_INDEX, temp, temp, camera);
            player.nextHitSoundTime = 0.3;
        }

        breakBlock(level, dt, audioSystem, game.textureLibrary.terrain, game.textureLibrary.items);
    }

    else if (!leftPressed && !inMenu)
    {
        // cancel breaking once right click released
        progress = 0.0f;
        lastPlayerHit = 0.0;
        elapsedPlayerHit = 0.0;
    }

     // right mouse button -> place block or use a utility device (eg. workbench,furnance,chest)
    if (rightPressed && !wasRightPressed && !inMenu)
    {
        int lookAtBlock = getPlayerLookBlock(player, camera, chunks);

        if (lookAtBlock == BLOCK_CRAFTING_TABLE && window != NULL)
        {
            toggleCraftingTable(menuSystem, window, firstMouse, player, textureLibrary,camera);
        } else {
            placeBlock(level);
        }
    }

    wasLeftPressed = leftPressed;
    wasRightPressed = rightPressed;

    crouching = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
                glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
    // shift pressed so crouch

    float epsilon = 1e-5f;

    if (crouching)
    {

        float delta = fmod((float)camera.position.y, (int)camera.position.y);

        if (fabs(delta - fmod(STANDING_OFFSET, 1.0f)) < epsilon)
        {
            camera.position.y = camera.position.y - STANDING_OFFSET + CROUCHING_OFFSET;
            collisionDetection(game.window);
        }
    }
    else
    {

        float delta = fmod((float)camera.position.y, (int)camera.position.y);

        if (fabs(delta - fmod(CROUCHING_OFFSET, 1.0f)) < epsilon)
        {
            camera.position.y = camera.position.y - CROUCHING_OFFSET + STANDING_OFFSET;
            collisionDetection(game.window);
        }
    }

    // inventory key pressed
    bool ePressed = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;

    if (ePressed && !wasEPressed)
    {
        toggleInventory(game.menuSystem, window, firstMouse,player,textureLibrary,camera);
        doRender = true;
    }

    wasEPressed = ePressed;

    if (!developerMode)
    {
        camera.speed = crouching ? 0.3f * DEFAULT_SPEED : DEFAULT_SPEED;
    }

    previousCameraPosition = camera.position;

    // only allow camera movement when out of menu
    if (!inMenu)
    {
        processCameraMovement(camera, dir, delta, developerMode);
    }

    if (!developerMode)
    {
        camera.position.y = previousCameraPosition.y;
    }

    collisionDetection(game.window);

    // change if the camera's moved
    if (!glm::all(glm::epsilonEqual(oldCameraPos, camera.position, epsilon)))
    {
        doRender = true;
    }
}

void centerWindow(GLFWwindow *window)
{
    // get monitor
    GLFWmonitor *monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode *mode = glfwGetVideoMode(monitor);

    int monitorX, monitorY;

    // get windows position on screen
    glfwGetMonitorPos(monitor, &monitorX, &monitorY);

    // center the window
    int centerX = monitorX + (mode->width - SCREEN_WIDTH) / 2;
    int centerY = monitorY + (mode->height - SCREEN_HEIGHT) / 2;

    glfwSetWindowPos(window, centerX, centerY);
    glfwShowWindow(window);
}

void render(Game &game)
{
    unsigned int &terrainAtlas = game.textureLibrary.terrain;
    unsigned int &iconsTexture = game.textureLibrary.icons;
    unsigned int &guiTexture = game.textureLibrary.gui;
    unsigned int &inventoryTexture = game.textureLibrary.inventory;
    unsigned int &itemsAtlas = game.textureLibrary.items;
    unsigned int &craftingTexture = game.textureLibrary.crafting;

    Level &level = game.level;
    Player &player = level.player;
    bool &doRender = level.doRender;
    Camera &camera = level.camera;
    Menus &menuSystem = game.menuSystem;

    bool inMenu = menuSystem.activeMenu != NO_MENU;

    DebugWindow &debugWindow = game.debugWindow;

    if (!doRender)
        return;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // clear screen
    glClearColor(0.4706f, 0.6549f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    view = getViewMatrix(camera);
    projectionView = projection * view;

    glUseProgram(game.shader);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, terrainAtlas);

    drawLevel(level, camera, viewDistance, projection, view, game.shader, inMenu);

    // draw crosshair and block cracks
    // glClear(GL_DEPTH_BUFFER_BIT);

    glDepthFunc(GL_LEQUAL);

    if (progress > 0.0f && progress < 1.0f)
    {
        drawBlock(crack, camera, game.crackBlockShader, projection);
    }

    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);

    glClear(GL_DEPTH_BUFFER_BIT);

    drawHud(game, guiTexture, iconsTexture, game.guiShader, game.modelShader, game.font, game.fontShader);

    drawCurrentMenu(menuSystem, player, game.guiShader, inventoryTexture,
                    game.modelShader, terrainAtlas, itemsAtlas, game.font, game.fontShader, craftingTexture);

    glDisable(GL_BLEND);

    static double fpsStart = glfwGetTime();
    static int renderedFrames = 0;
    ++renderedFrames;
    double elapsed = glfwGetTime() - fpsStart;
    if (elapsed >= 1.0)
    {
        char title[32];
        sprintf(title, "%d fps", (int)(renderedFrames / elapsed));
        glfwSetWindowTitle(game.window, title);
        fpsStart = glfwGetTime();
        renderedFrames = 0;
    }

    // show debug info
    renderDebugWindow(debugWindow, level);

    glfwSwapBuffers(game.window);
    doRender = false;
}

void init(Game &game)
{
    srand(time(NULL));

    // initialise glfw
    if (!glfwInit())
    {
        printf("failed to initalise glfw \n");
    }

    // set opengl version to 3.3 and profile to core and hide the window
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    glfwWindowHint(GLFW_SAMPLES, 6);

    // create a window centered around screen and show it
    GLFWwindow *window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Minecraft", NULL, NULL);
    centerWindow(window);

    if (!window)
    {
        printf("failed to create glfw window \n");
    }

    // make window current context
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, processMousecallback);
    glfwSetScrollCallback(window, scrollCallback);

    // enable unlimited fps
    glfwSwapInterval(0);

    // access opengl functions
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("failed to load GLAD \n");
    }

    // enable appropriate scaling of drawn objects when window resized
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);

    // initialise debug window
    DebugWindow debugWindow = initDebugWindow(window);

    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);

    glEnable(GL_MULTISAMPLE);
    glEnable(GL_PROGRAM_POINT_SIZE);

    // cross hair width
    glLineWidth(3);

    // load shaders
    const char *scene_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/scene_vs.GLSL";
    const char *scene_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/scene_fs.GLSL";

    const char *crosshair_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crosshair_vs.GLSL";
    const char *crosshair_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crosshair_fs.GLSL";
    const char *crosshair_geom = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crosshair_gs.GLSL";

    const char *crackblock_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crack_vs.GLSL";
    ;
    const char *crackblock_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crack_fs.GLSL";
    ;

    const char *gui_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/gui_vs.GLSL";
    const char *gui_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/gui_fs.GLSL";

    const char *model_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/model_vs.GLSL";
    const char *model_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/model_fs.GLSL";

    const char *font_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/font_vs.GLSL";
    const char *font_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/font_fs.GLSL";

    int shader = createShaderProgram(scene_vert, scene_frag);
    int crosshairShader = createShaderProgram(crosshair_vert, crosshair_frag, crosshair_geom);
    int crackBlockShader = createShaderProgram(crackblock_vert, crackblock_frag);
    int guiShader = createShaderProgram(gui_vert, gui_frag);
    int modelShader = createShaderProgram(model_vert, model_frag);
    int fontShader = createShaderProgram(font_vert, font_frag);

    // load all noise generators for chunk generations
    initNoiseSystems(seed);

    Menus menuSystem = {};
    initAllMenus(menuSystem);

    game.menuSystem = menuSystem;

    // printf("spawnY = %.2f \n",spawnY);
    Level level = generateNewlevel(debugWindow, game.menuSystem.inventory, developerMode);
    initHud();

    Camera &camera = level.camera;

    lastOnGroundCameraPosition = camera.position;

    int framebufferWidth = 0;
    int framebufferHeight = 0;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    aspect = (float)framebufferWidth / (float)framebufferHeight;
    projection = glm::perspective(glm::radians(camera.zoom), aspect,
                                  0.1f, (float)(viewDistance * DEFAULT_CHUNK_SIZE));

    view = getViewMatrix(camera);
    projectionView = projection * view;

    now = glfwGetTime();

    // assign attributes to game class
    game.window = window;
    game.shader = shader;
    game.crosshairShader = crosshairShader;
    game.crackBlockShader = crackBlockShader;
    game.guiShader = guiShader;
    game.modelShader = modelShader;
    game.fontShader = fontShader;
    game.running = true;
    game.level = level;
    game.debugWindow = debugWindow;
    game.menuSystem = menuSystem;

    TextureLibrary texLib = initTextureLibrary();

    unsigned int &terrainAtlas = texLib.terrain;
    crack = createBlock(terrainAtlas, glm::vec3(0.0f, 0.0f, 0.0f));
    changeBlock(crack, BLOCK_CRACK, 0);

    float u = 0.0f;
    float v = 0.0f;
    getBlockFaceTexCoord(BLOCK_WATER, u, v);

    // make game global to functions that dont accept it as parameter (eg. glfw key binding functions)
    glfwSetWindowUserPointer(window, &game);

    game.textureLibrary = texLib;
    game.audioSystem = initAudio();

    game.font = openFont(texLib.font);

    loadCraftingSystem();
}

void collisionDetection(GLFWwindow *window)
{
    if (developerMode)
        return;

    Game &game = (*(Game *)glfwGetWindowUserPointer(window));
    Level &level = game.level;
    auto &chunks = level.chunks;
    bool &onGround = level.player.onGround;
    bool &crouching = level.player.crouching;
    Camera &camera = level.camera;

    glm::vec3 eyePosition = camera.position;

    float eyeHeight = crouching ? 1.54 : 1.62f;
    float bodyHeight = 1.8f;

    float feetY = eyePosition.y - eyeHeight;
    float headY = feetY + bodyHeight;

    float radius = 0.3f;

    float epsilon = 0.0001f;

    // coordinates of the player's cuboid in 3d space
    int minX = floor(eyePosition.x - radius + epsilon);
    int minZ = floor(eyePosition.z - radius + epsilon);

    int maxX = floor(eyePosition.x + radius - epsilon);
    int maxZ = floor(eyePosition.z + radius - epsilon);

    int minY = floor(feetY + epsilon);
    int maxY = floor(headY - epsilon);

    for (int x = minX; x <= maxX; ++x)
    {
        for (int y = minY; y <= maxY; ++y)
        {
            for (int z = minZ; z <= maxZ; ++z)
            {
                int chunkX = x / DEFAULT_CHUNK_SIZE;
                int chunkZ = z / DEFAULT_CHUNK_SIZE;
                if (x < 0 && x % DEFAULT_CHUNK_SIZE != 0)
                    --chunkX;
                if (z < 0 && z % DEFAULT_CHUNK_SIZE != 0)
                    --chunkZ;

                auto it = chunks.find(glm::ivec2(chunkX, chunkZ));

                if (it == chunks.end())
                {
                    camera.position = previousCameraPosition;
                    return;
                }

                int localX = x - chunkX * DEFAULT_CHUNK_SIZE;
                int localZ = z - chunkZ * DEFAULT_CHUNK_SIZE;

                int block = getChunkBlock(it->second, localX, y, localZ);

                if (block != BLOCK_AIR && block != BLOCK_WATER)
                {

                    const bool falling = camera.position.y <
                                             previousCameraPosition.y &&
                                         fallSpeed > 0.0f;

                    if (falling && y == minY)
                    {
                        camera.position.y = y + 1.0f + eyeHeight;
                        fallSpeed = 0.0f;
                        onGround = true;
                    }
                    else
                    {
                        camera.position = previousCameraPosition;
                    }

                    return;
                }
            }
        }
    }

    return;
}

void applyGravity(Game &game, float dt)
{
    if (developerMode)
        return;

    Level &level = game.level;
    Player &player = level.player;
    AudioSystem &audioSystem = game.audioSystem;
    bool &doRender = level.doRender;
    bool &onGround = level.player.onGround;
    bool &crouching = level.player.crouching;
    auto &chunks = level.chunks;
    Camera &camera = level.camera;

    auto &droppedItems = level.droppedItems;

    int worldX = floor(camera.position.x);
    int worldZ = floor(camera.position.z);

    float eyeHeight = crouching ? 1.54 : 1.62f;

    int chunkX = floor((float)worldX / (float)DEFAULT_CHUNK_SIZE);
    int chunkZ = floor((float)worldZ / (float)DEFAULT_CHUNK_SIZE);

    auto it = chunks.find(glm::ivec2(chunkX, chunkZ));

    // chunk not found
    if (it == chunks.end())
        return;

    // ray is in chunk
    Chunk &chunk = it->second;

    float feetY = camera.position.y - eyeHeight;
    // so retrieve's ray block's block coordinates inside chunk
    int X = worldX - chunkX * DEFAULT_CHUNK_SIZE;
    int Y = floor(feetY - 0.001f);
    int Z = worldZ - chunkZ * DEFAULT_CHUNK_SIZE;

    // get the block at which the camera is standing on (ie. block beneath block location of camera)
    int block = getChunkBlock(chunk, X, Y, Z);
    // block the camera's face is in
    int blockAbove = getChunkBlock(chunk, X, Y + 1, Z);
    // block beneath the camera's feet
    int blockBelow = getChunkBlock(chunk, X, Y - 1, Z);

    // layer 60 = grass
    // below is dirt
    // printf("Camera Y is now %d and block Y is %d and is %d \n",Y,Y-1,block);

    // block air is 0

    jumpBuffer = std::max(0.0f, jumpBuffer - dt);

    previousGroundState = onGround;

    if ((block != BLOCK_WATER && blockAbove != BLOCK_WATER && blockBelow != BLOCK_WATER) && player.swimming)
    {
        player.swimming = false;
    }

    // playing landed upon fall
    if (jumpBuffer > 0.0f && (onGround || block == BLOCK_WATER))
    {
        fallSpeed = block != BLOCK_WATER ? -7.0f : -1.5f;
        onGround = false;
        jumpBuffer = 0.0f;
    }

    // falling through air or swimming in water
    if ((block == BLOCK_AIR || block == BLOCK_WATER || fallSpeed < 0.0f) && !crouching)
    {
        // make the player fall faster in air than water
        gravity = block != BLOCK_WATER ? 20.0f : 7.0f;

        if ((block == BLOCK_WATER || blockAbove == BLOCK_WATER) && !player.swimming)
        {
            player.swimming = true;
            player.lastSwimmingTime = glfwGetTime();
        }

        onGround = false;
        fallSpeed += gravity * dt;
        camera.position.y -= fallSpeed * dt;
        doRender = true;
    }

    // player stand on ground
    else
    {
        if ((block == BLOCK_AIR && blockAbove == BLOCK_AIR) && player.swimming)
        {
            player.swimming = false;
        }

        // restrict camera to edge its current standing on to prevent it from
        if (crouching && block == BLOCK_AIR)
        {
            camera.position = lastOnGroundCameraPosition;
        }

        fallSpeed = 0.0f;
        camera.position.y = Y + 1.0f + eyeHeight;
        onGround = true;
    }

    // apply gravity to dropped items
    for (auto &[position, item] : droppedItems)
    {
        glm::vec3 &itemPosition = item.position;
        glm::vec3 &itemVelocity = item.velocity;

        // get the chunk of dropped item
        int chunkX = floor(itemPosition.x / DEFAULT_CHUNK_SIZE);
        int chunkZ = floor(itemPosition.z / DEFAULT_CHUNK_SIZE);

        auto it = chunks.find(glm::ivec2(chunkX, chunkZ));

        // if chunk doesnt exist then do nothing
        if (it == chunks.end())
            continue;

        // retrieve corresponding chunk
        Chunk chunk = it->second;

        // get world position of the item
        int worldX = floor(itemPosition.x);
        int worldY = floor(itemPosition.y);
        int worldZ = floor(itemPosition.z);

        // get block the item is standing on
        int X = worldX - chunkX * DEFAULT_CHUNK_SIZE;
        int Y = worldY;
        int Z = worldZ - chunkZ * DEFAULT_CHUNK_SIZE;

        int block = getChunkBlock(chunk, X, Y, Z);

        // cast to float to pass in correct paramter types to isblock solid

        glm::vec3 hitPosition = glm::vec3(1.0f);
        bool insideSolid = isBlockSolid(chunk, worldX, worldY, worldZ, hitPosition);
        bool restingOnSolid = isBlockSolid(chunk, worldX, worldY - 1, worldZ, hitPosition);

        if (insideSolid || restingOnSolid)
        {
            // stop the item once it lands on the ground
            gravity = 0.0f;
            itemVelocity = glm::vec3(0.0f, 0.0f, 0.0f);

            if (insideSolid)
            {
                itemPosition.y = hitPosition.y + 1.0f;
            }
        }
        else
        {
            // apply gravity
            gravity = block != BLOCK_WATER ? 20.0f : 7.0f;
        }

        item.velocity.y -= gravity * dt;
    }
}

void update(Game &game, float dt)
{
    Level &level = game.level;
    Player &player = level.player;
    bool &onGround = level.player.onGround;
    Camera &camera = level.camera;
    DebugWindow &debugWindow = game.debugWindow;
    AudioSystem &audioSystem = game.audioSystem;

    TextureLibrary &texLib = game.textureLibrary;

    previousCameraPosition = camera.position;
    applyGravity(game, dt);
    collisionDetection(game.window);

    updateLevel(game.level, viewDistance, projectionView, dt, texLib.terrain, texLib.items);

    lastOnGroundCameraPosition = onGround ? camera.position : lastOnGroundCameraPosition;
}

static bool playAvailableVariant(AudioSystem &audioSystem, int first, int last,
                                 int preferred, int lastPlayed, int &playedIndex);

void processAudio(AudioSystem &audioSystem, Level &level, const bool &playBreakSound,
                  const bool &playSplashSound)
{

    if (developerMode)
        return;

    Player &player = level.player;
    Camera &camera = level.camera;
    auto &chunks = level.chunks;

    int empty = 0;

    constexpr double stepInterval = 8.0 / 20.0;
    constexpr double hitInterval = 7.0 / 20.0;
    constexpr double swimInterval = 15.0f / 20.0f;

    // movement sounds
    if (player.elapsedMovementTime >= player.nextStepSoundTime && !player.swimming)
    {
        int lower = 0, upper = 0;
        getAudioOutputIndexBounds(STEP_INDEX, getPlayerStandingBlock(chunks, player), lower, upper);

        int playedIndex = -1;

        if (playAvailableVariant(audioSystem, lower, upper, player.stepIndex,
                                 player.lastStepSoundIndex, playedIndex))
        {
            player.lastStepSoundIndex = playedIndex;
        }

        // go to the next audio for the next tick
        player.stepIndex = generateRandomPlayerAudioIndex(player, chunks, STEP_INDEX, empty, empty, camera);

        player.nextStepSoundTime += stepInterval;
        while (player.nextStepSoundTime <= player.elapsedMovementTime)
        {
            player.nextStepSoundTime += stepInterval;
        }
    }

    // swimming sounds
    if (player.elapsedSwimmingTime >= player.nextSwimSound && player.swimming)
    {
        int lower = INDEX_SPLASH0, upper = INDEX_SPLASH1;

        int preferred = playSplashSound ? INDEX_HEAVY_SPLASH : player.swimIndex;

        if (preferred == INDEX_HEAVY_SPLASH)
        {
            lower = upper = INDEX_HEAVY_SPLASH;
        }

        int playedIndex = -1;
        if (playAvailableVariant(audioSystem, lower, upper, preferred, player.lastSwimSoundIndex, playedIndex))
        {
            player.lastSwimSoundIndex = playedIndex;
        }

        player.swimIndex = randomInt(lower, upper);
        player.nextSwimSound += swimInterval;

        while (player.nextSwimSound <= player.elapsedSwimmingTime)
        {
            player.nextSwimSound += swimInterval;
        }
    }

    // hitting sounds
    if (player.elapsedHit >= player.nextHitSoundTime)
    {
        int lower = 0, upper = 0;
        getAudioOutputIndexBounds(HIT_INDEX, getPlayerLookBlock(player, camera, chunks), lower, upper);

        int preferred = playBreakSound ? lower : player.hitIndex;

        int playedIndex = -1;
        if (playAvailableVariant(audioSystem, lower, upper, preferred,
                                 player.lastHitSoundIndex, playedIndex))
        {
            player.lastHitSoundIndex = playedIndex;
        }

        // only go to next audio for the next tick
        player.hitIndex = generateRandomPlayerAudioIndex(player, chunks, HIT_INDEX, empty, empty, camera);
        player.nextHitSoundTime += hitInterval;
        while (player.nextHitSoundTime <= player.elapsedHit)
        {
            player.nextHitSoundTime += hitInterval;
        }
    }
}

void run(Game &game)
{
    while (!glfwWindowShouldClose(game.window) && game.running)
    {

        delta = glfwGetTime() - now;
        now = glfwGetTime();

        // check for events
        glfwPollEvents();

        // process keyboard input
        processKeyboardInput(game.window, delta);
        collisionDetection(game.window);
        // update game
        update(game, delta);

        processAudio(game.audioSystem, game.level);

        // render game
        render(game);

        // Avoid spinning at full CPU while nothing needs a redraw, while still
        // polling often enough to keep input and simulation responsive.
        Level &level = game.level;
        bool &doRender = level.doRender;
        // if (!doRender)
        // glfwWaitEventsTimeout(0.005);
    }
}

void quit(Game &game)
{
    game.running = false;

    shutdownCraftingSystem();

    shutdownImGui();
    shutdownAudio(game.audioSystem);

    disposeLevelResources(game.level);

    closeHud();
    cleanupAllMenus(game.menuSystem);
    deleteBlock(crack);

    closeFont(game.font);

    cleanupTextureLibrary(game.textureLibrary);

    glDeleteProgram(game.modelShader);
    glDeleteProgram(game.guiShader);
    glDeleteProgram(game.crackBlockShader);
    glDeleteProgram(game.crosshairShader);
    glDeleteProgram(game.shader);
    glDeleteProgram(game.fontShader);

    glfwDestroyWindow(game.window);
}

int main(void)
{
    Game g;
    init(g);
    run(g);
    quit(g);

    return 0;
}

void placeBlock(Level &level)
{
    bool &doRender = level.doRender;
    bool &crouching = level.player.crouching;
    auto &chunks = level.chunks;
    Player &player = level.player;

    Inventory &inventory = *level.player.inventory;
    Slot *hotbar = inventory.hotbar;
    int &heldIndex = level.player.slotIndex;

    GLFWwindow *window = glfwGetCurrentContext();

    std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks = level.placedBlocks;
    std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks = level.brokenBlocks;

    glm::vec3 hitPosition = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f);
    Camera &camera = level.camera;

    int index = -1;

    if (!performRayCast(camera, hitPosition, normal, chunks, index) || index == -1)
    {
        return;
    }

    int worldX = floor(hitPosition.x + normal.x);
    int worldY = floor(hitPosition.y + normal.y);
    int worldZ = floor(hitPosition.z + normal.z);
    int chunkX = worldX / DEFAULT_CHUNK_SIZE;
    int chunkZ = worldZ / DEFAULT_CHUNK_SIZE;
    if (worldX < 0 && worldX % DEFAULT_CHUNK_SIZE != 0)
        --chunkX;
    if (worldZ < 0 && worldZ % DEFAULT_CHUNK_SIZE != 0)
        --chunkZ;
    int X = worldX - chunkX * DEFAULT_CHUNK_SIZE;
    int Z = worldZ - chunkZ * DEFAULT_CHUNK_SIZE;

    auto it = chunks.find(glm::ivec2(chunkX, chunkZ));

    if (it == chunks.end())
        return;
    Chunk &chunk = it->second;

    // block id to be placed
    Slot &held = hotbar[heldIndex];

    int block = held.itemID;

    if (!held.isBlock || block == BLOCK_AIR)
    {
        return;
    }

    const float eyeHeight = crouching ? CROUCHING_OFFSET : STANDING_OFFSET;
    const float feetY = camera.position.y - eyeHeight;
    const float headY = feetY + 1.8f;
    const float playerRadius = 0.3f;
    const bool overlapsPlayerXZ = camera.position.x + playerRadius > worldX &&
                                  camera.position.x - playerRadius < worldX + 1 &&
                                  camera.position.z + playerRadius > worldZ &&
                                  camera.position.z - playerRadius < worldZ + 1;
    const bool overlapsPlayerY = feetY < worldY + 1.0f && headY > worldY;
    // While descending, allow a small contact tolerance so a placement at
    // the feet can catch the player instead of being rejected by the overlap test.
    const bool isUnderFeet = worldY <= feetY + 0.25f && worldY + 1.0f > feetY;

    // Don't create blocks inside the player's body. A block in the feet cell
    // is allowed so the player can pillar upward while jumping.
    if (overlapsPlayerXZ && overlapsPlayerY && !isUnderFeet)
        return;

    // block position in world space
    glm::vec3 blockPosition = glm::vec3(worldX, worldY, worldZ);

    if (brokenBlocks.find(glm::vec3(blockPosition)) != brokenBlocks.end())
    {
        // block exists
        brokenBlocks.erase(blockPosition);
    }

    placedBlocks.insert({blockPosition, block});

    setChunkBlock(chunk, X, worldY, Z, block);

    if (overlapsPlayerXZ && isUnderFeet)
    {
        camera.position.y = worldY + 1.0f + eyeHeight;
        level.player.onGround = true;
        fallSpeed = 0.0f;
    }

    held.quantity--;

    if (held.quantity <= 0)
    {
        held.quantity = 0;
        held.empty = true;
        held.block = {};
        held.item = {};
        held.itemID = BLOCK_AIR;
    }

    doRender = true;
}

void updateBlockBreaking(Chunk &chunk, Player &player, glm::vec3 &currentBlockPosition, int &block, float &dt)
{

    double &lastPlayerHit = player.lastHit;
    double &elapsedPlayerHit = player.elapsedHit;

    // cancel breaking if player looks at a different block
    if (lastBlockPositionLookedAt != currentBlockPosition)
    {
        progress = 0.0f;
    }
    else
    {
        // update the mining progress
        float hardness = getBlockHardness(block);
        float miningSpeed = getMiningSpeed(BARE_HAND);

        // give the developer the privilge of instant mining for every block
        if (developerMode) {
            hardness = getBlockHardness(BLOCK_DIRT);
        }

        float divisor = doesBlockRequireTool(block) ? 150.0f : 30.0f;

        float delta = miningSpeed / (hardness * divisor);
        progress += delta * dt * 20;

        // printf("progress = %.2f \n",progress);

        // complete stop when block is completely destroyed
        if (progress >= 1.0f)
        {
            progress = 1.0f;
            lastBlockPositionLookedAt = currentBlockPosition;
            return;
        }

        // crack position in world space
        int crackX = currentBlockPosition.x;
        int crackY = currentBlockPosition.y;
        int crackZ = currentBlockPosition.z;

        int state = getMiningState(progress);
        changeBlock(crack, BLOCK_CRACK, state);
        crack.position = glm::vec3(crackX, crackY, crackZ);

        // calculate hit time
        float now = glfwGetTime();
        elapsedPlayerHit = now - lastPlayerHit;
    }

    // set block for the next frame to block of this frame
    lastBlockPositionLookedAt = currentBlockPosition;
}

static bool playAvailableVariant(AudioSystem &audioSystem, int first, int last,
                                 int preferred, int lastPlayed, int &playedIndex)
{
    const int count = last - first + 1;
    if (count <= 0)
        return false;

    const int start = ((preferred - first) % count + count) % count;

    // Prefer a different variant from the last sound, but allow it as a
    // fallback if every other source is still busy.
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int i = 0; i < count; ++i)
        {
            const int index = first + (start + i) % count;
            if (pass == 0 && index == lastPlayed)
                continue;

            ALint state = AL_INITIAL;
            alGetSourcei(audioSystem.sources[index], AL_SOURCE_STATE, &state);
            if (state == AL_PLAYING)
                continue;

            unsigned int &source = audioSystem.sources[index];
            alSourceRewind(source);
            playSound(source);
            playedIndex = index;
            return true;
        }
    }

    return false;
}

void breakBlock(Level &level, float dt, AudioSystem &audioSystem,
                unsigned int &textureAtlas, unsigned int &itemAtlas)
{

    bool &doRender = level.doRender;

    auto &chunks = level.chunks;
    std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &placedBlocks = level.placedBlocks;
    std::unordered_map<glm::vec3, int, Vec3Hash, Vec3Equal> &brokenBlocks = level.brokenBlocks;

    glm::vec3 hitPosition = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f);
    Camera &camera = level.camera;
    Player &player = level.player;
    double &lastPlayerHit = player.lastHit;
    double &elapsedPlayerHit = player.elapsedHit;

    auto &droppedItems = level.droppedItems;

    Chunk hitChunk;

    int index = -1;

    if (!performRayCast(camera, hitPosition, normal, chunks, index) || index == -1)
    {
        lastPlayerHit = 0.0f;
        elapsedPlayerHit = 0.0f;
        return;
    }

    int worldX = floor(hitPosition.x);
    int Y = floor(hitPosition.y);
    int worldZ = floor(hitPosition.z);
    int chunkX = worldX / DEFAULT_CHUNK_SIZE;
    int chunkZ = worldZ / DEFAULT_CHUNK_SIZE;
    if (worldX < 0 && worldX % DEFAULT_CHUNK_SIZE != 0)
        --chunkX;
    if (worldZ < 0 && worldZ % DEFAULT_CHUNK_SIZE != 0)
        --chunkZ;
    int X = worldX - chunkX * DEFAULT_CHUNK_SIZE;
    int Z = worldZ - chunkZ * DEFAULT_CHUNK_SIZE;

    Chunk &chunk = chunks.at({glm::ivec2(chunkX, chunkZ)});

    // get removed block id
    int block = getChunkBlock(chunk, X, Y, Z);

    // Bedrock must be rejected before the block data is changed.
    if (block == BLOCK_BEDROCK)
    {
        progress = 0.0f;
        lastBlockPositionLookedAt = hitPosition;
        return;
    }

    updateBlockBreaking(chunk, player, hitPosition, block, dt);

    // actually break the block
    if (progress >= 0.99888f)
    {
        float offset = 1.1f;

        // force the break noise to occur
        double previousNextHit = player.nextHitSoundTime;
        player.nextHitSoundTime = player.elapsedHit - offset;

        // audio of solid block broken
        processAudio(audioSystem, level, true);
        setChunkBlock(chunk, X, Y, Z, BLOCK_AIR);

        player.nextHitSoundTime = previousNextHit;

        // Persist the removal only after this block was actually destroyed.
        glm::vec3 blockPosition = glm::vec3(worldX, Y, worldZ);
        if (placedBlocks.find(blockPosition) != placedBlocks.end())
        {
            placedBlocks.erase(blockPosition);
        }

        brokenBlocks.insert({blockPosition, block});

        // let surrounding water flow into current block if exists
        int leftBlock = getChunkBlock(chunk, X - 1, Y, Z);
        int rightBlock = getChunkBlock(chunk, X + 1, Y, Z);
        int frontBlock = getChunkBlock(chunk, X, Y + 1, Z);
        int backBlock = getChunkBlock(chunk, X, Y - 1, Z);

        if (leftBlock == BLOCK_WATER || rightBlock == BLOCK_WATER ||
            frontBlock == BLOCK_WATER || backBlock == BLOCK_WATER)
        {
            setChunkBlock(chunk, X, Y, Z, BLOCK_WATER);
        }

        // position of broken item
        glm::vec3 position = glm::vec3(worldX, Y, worldZ);
        DroppedItem item = spawnDroppedItem(position, block, textureAtlas, itemAtlas);

        if (item.ID != BLOCK_AIR)
        {
            droppedItems.insert({item.position, item});
        }
    }

    doRender = true;
}

int randomInt(int min, int max)
{
    // 'static' ensures the engine is seeded only once across all function calls
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}
