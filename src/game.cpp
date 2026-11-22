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
#include <random> 

glm::vec3 previousCameraPosition;
glm::vec3 lastOnGroundCameraPosition;

// last block player was looking at
glm::vec3 lastBlockPositionLookedAt;
float progress = 0.0;

static bool wasLeftPressed = false;
static bool wasRightPressed = false;
static bool wasUpPressed = false;
static bool wasDownPressed = false;
static bool wasSpacePressed = false;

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

CrossHair crossHair;

int inventory = BLOCK_COBBLESTONE;
unsigned int terrainAtlas = 0;

glm::mat4 projection = glm::mat4(1.0f);
glm::mat4 view = glm::mat4(1.0f);

Block crack;

int seed = rand();

void processMousecallback(GLFWwindow *window, double x, double y)
{
    Game& game = (*(Game*) glfwGetWindowUserPointer(window));
    Level& level = game.level;
    bool& doRender = level.doRender;
    Camera& camera = level.camera;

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

    processMouseMovement(camera, deltaX, -deltaY, delta);
}

void frameBufferSizeCallback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processKeyboardInput(GLFWwindow *window,float dt)
{
    Game& game = *(Game*) glfwGetWindowUserPointer(window);
    Level& level = game.level;
    bool& doRender = level.doRender;
    bool& crouching = level.player.crouching;
    Camera& camera = level.camera;
    Player& player = level.player;
    AudioSystem& audioSystem = game.audioSystem;

    float oldCameraY = camera.position.y;

    glm::vec3 oldCameraPos = camera.position;

    CameraMovement dir = IDLE;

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

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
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
    if (spacePressed && !wasSpacePressed)
    {
        jumpBuffer = 0.12f;
    }

    wasSpacePressed = spacePressed;

    // up arrow pressed -> cycle up inventory
    bool upPressed = glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS;

    if (upPressed && !wasUpPressed)
    {
        inventory++;

        if (inventory > MAX_BLOCK)
        {
            inventory = 1;
        }
    }

    wasUpPressed = upPressed;

    // down arrow pressed -> cycle down inventory
    bool downPressed = glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS;

    if (downPressed && !wasDownPressed)
    {
        inventory--;

        if (inventory <= 0)
        {
            inventory = MAX_BLOCK;
        }
    }

    wasDownPressed = downPressed;

    // left mouse button -> break block
    bool leftPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS;

    double& lastPlayerHit = level.player.lastHit;
    double& elapsedPlayerHit = level.player.elapsedHit;

    if (leftPressed)
    {

        if (!wasLeftPressed) {
            lastPlayerHit = glfwGetTime();
            elapsedPlayerHit = 0.0f;
            player.hitIndex = randomInt(INDEX_GRAVEL_DIG0,INDEX_GRAVEL_DIG3);
        }

        breakBlock(level,dt,audioSystem);
    } else {
        // cancel breaking once right click released 
        progress = 0.0f;
        lastPlayerHit = 0.0;
        elapsedPlayerHit = 0.0;
    }

    wasLeftPressed = leftPressed;

    bool rightPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS;

    // right mouse button -> place block
    if (rightPressed && !wasRightPressed)
    {
        placeBlock(level);
    }

    wasRightPressed = rightPressed;

    crouching = glfwGetKey(window,GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || 
    glfwGetKey(window,GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
    // shift pressed so crouch
    
    float epsilon = 1e-5f;
    
    if (crouching) {
         
        float delta = fmod((float)camera.position.y,(int)camera.position.y);

        if (fabs(delta - fmod(STANDING_OFFSET,1.0f)) < epsilon) {
            camera.position.y = camera.position.y - STANDING_OFFSET + CROUCHING_OFFSET;
            collisionDetection(game.window);
        }

    } else { 
        
        float delta = fmod((float)camera.position.y,(int)camera.position.y);
        
        if (fabs(delta - fmod(CROUCHING_OFFSET,1.0f)) < epsilon) {
            camera.position.y = camera.position.y - CROUCHING_OFFSET + STANDING_OFFSET;
            collisionDetection(game.window);
        }

    }

    camera.speed = crouching ? 0.3f * DEFAULT_SPEED : DEFAULT_SPEED;
 
    previousCameraPosition = camera.position;

    processCameraMovement(camera, dir, delta);
    camera.position.y = previousCameraPosition.y;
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
    
    Level& level = game.level;
    bool& doRender = level.doRender;
    Camera& camera = level.camera;
    DebugWindow& debugWindow = game.debugWindow;

    if (!doRender)
        return;

    // clear screen
    glClearColor(0.4706f, 0.6549f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    view = getViewMatrix(camera);

    glUseProgram(game.shader);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,terrainAtlas);

    {
        for (Chunk &chunk : level.chunks)
        {
            // draw chunk
            drawChunk(game.shader, chunk, view, projection);
            
        }
    }
    

    // draw crosshair and block cracks
    // glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glDepthFunc(GL_LEQUAL);
    
    if (progress > 0.0335f && progress < 0.995f) {
        drawBlock(crack,camera,game.crackBlockShader);
    }

    drawCrosshair(crossHair, game.crosshairShader);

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

    glDisable(GL_BLEND);

    // show debug info
    renderDebugWindow(debugWindow,level);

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
   

    // enable unlimited fps
    glfwSwapInterval(0);

    // access opengl functions
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("failed to load GLAD \n");
    }

    // enable appropriate scaling of drawn objects when window resized
    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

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

    const char* crackblock_vert = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crack_vs.GLSL";;
    const char* crackblock_frag = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/src/shaders/crack_fs.GLSL";;
    
    int shader = createShaderProgram(scene_vert, scene_frag);
    int crosshairShader = createShaderProgram(crosshair_vert, crosshair_frag, crosshair_geom);
    int crackBlockShader = createShaderProgram(crackblock_vert,crackblock_frag);
    
    // printf("spawnY = %.2f \n",spawnY);
    Level level = generateNewlevel(debugWindow);
    crossHair = buildCrosshair();

    Camera& camera = level.camera;

    lastOnGroundCameraPosition = camera.position;

    projection = glm::perspective(glm::radians(camera.zoom), (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,
                                  0.1f, 100.0f);
    view = getViewMatrix(camera);

    now = glfwGetTime();

    // assign attributes to game class
    game.window = window;
    game.shader = shader;
    game.crosshairShader = crosshairShader;
    game.crackBlockShader = crackBlockShader;
    game.running = true;
    game.level = level;
    game.debugWindow = debugWindow;

    char *terrain_tex = "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/assets/textures/terrain.png";

    terrainAtlas = loadTexture(terrain_tex);
    crack = createBlock(terrain_tex,glm::vec3(0.0f,0.0f,0.0f));
    changeBlock(crack,BLOCK_CRACK,0);

    glActiveTexture(0);
    glBindTexture(GL_TEXTURE_2D, terrainAtlas);
    
    // make game global to functions that dont accept it as parameter (eg. glfw key binding functions)
    glfwSetWindowUserPointer(window,&game);

    game.audioSystem = initAudio();
}

void collisionDetection(GLFWwindow* window)
{
    Game& game = (*(Game*) glfwGetWindowUserPointer(window));
    Level& level = game.level; 
    std::vector<Chunk>& chunks = level.chunks;
    bool& onGround = level.player.onGround;
    bool& crouching = level.player.crouching;
    Camera& camera = level.camera;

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

                auto it = std::find_if(chunks.begin(), chunks.end(),
                                       [chunkX, chunkZ](const Chunk &chunk)
                                       {
                                           return chunk.chunkX == chunkX && chunk.chunkZ == chunkZ;
                                       });

                if (it == chunks.end())
                {
                    camera.position = previousCameraPosition;
                    return;
                }

                int localX = x - chunkX * DEFAULT_CHUNK_SIZE;
                int localZ = z - chunkZ * DEFAULT_CHUNK_SIZE;

                int block = getChunkBlock(*it, localX, y, localZ);

                if (block != BLOCK_AIR)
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

void applyGravity(Game& game,float dt)
{
    Level& level = game.level;
    bool& doRender = level.doRender;
    bool& onGround = level.player.onGround;
    bool& crouching = level.player.crouching;
    std::vector<Chunk>& chunks = level.chunks;
    Camera& camera = level.camera;

    int worldX = floor(camera.position.x);
    int worldZ = floor(camera.position.z);

    float eyeHeight = crouching ? 1.54 : 1.62f;

    int chunkX = floor((float)worldX / (float)DEFAULT_CHUNK_SIZE);
    int chunkZ = floor((float)worldZ / (float)DEFAULT_CHUNK_SIZE);

    auto it = std::find_if(chunks.begin(), chunks.end(), [chunkX, chunkZ](const Chunk &chunk)
                           { return chunk.chunkX == chunkX && chunk.chunkZ == chunkZ; });

    // chunk not found
    if (it == chunks.end())
        return;

    // ray is in chunk
    Chunk &chunk = *it;

    float feetY = camera.position.y - eyeHeight;
    // so retrieve's ray block's block coordinates inside chunk
    int X = worldX - chunkX * DEFAULT_CHUNK_SIZE;
    int Y = floor(feetY - 0.001f);
    int Z = worldZ - chunkZ * DEFAULT_CHUNK_SIZE;

    // get the block at which the camera is standing on (ie. block beneath block location of camera)
    int block = getChunkBlock(chunk, X, Y, Z);

    // layer 60 = grass
    // below is dirt
    // printf("Camera Y is now %d and block Y is %d and is %d \n",Y,Y-1,block);

    // block air is 0

    jumpBuffer = std::max(0.0f, jumpBuffer - dt);

    previousGroundState = onGround;
    
    // playing landed upon fall
    if (jumpBuffer > 0.0f && onGround)
    {
        fallSpeed = -7.0f;
        onGround = false;
        jumpBuffer = 0.0f;
    }

    // falling through air
    if ((block == BLOCK_AIR || fallSpeed < 0.0f) && !crouching)
    { 
        onGround = false;
        fallSpeed += gravity * dt;
        camera.position.y -= fallSpeed * dt;
        doRender = true;
    } 

    // player stand on ground
    else
    {
        // restrict camera to edge its current standing on to prevent it from
        if (crouching && block == BLOCK_AIR) {
            camera.position = lastOnGroundCameraPosition;
        }

        fallSpeed = 0.0f;
        camera.position.y = Y + 1.0f + eyeHeight;
        onGround = true;
    }


}

void update(Game &game, float dt)
{
    Level& level = game.level;
    Player& player = level.player;
    bool& onGround = level.player.onGround;
    Camera& camera = level.camera;
    DebugWindow& debugWindow = game.debugWindow;
    AudioSystem& audioSystem = game.audioSystem;

    previousCameraPosition = camera.position;
    applyGravity(game,dt);
    collisionDetection(game.window);

    updateLevel(game.level);

    lastOnGroundCameraPosition = onGround ? camera.position : lastOnGroundCameraPosition;
}

void processAudio(AudioSystem& audioSystem,Level& level,const bool& playBreakSound) {
    Player& player = level.player;
    std::vector<Chunk>& chunks = level.chunks;

    int empty = 0;

    float TPS = 20.0f;
    // sound frequency = 4 ticks
    float soundFrequency = 4.0f / TPS;
    float epsilon = 10e-5;

    // movement sounds
    if (player.elapsedMovementTime >= 0.001f && fmod(player.elapsedMovementTime,soundFrequency) > epsilon) {
        unsigned int& strollSource = audioSystem.sources[player.stepIndex];

        // get the state of current audio
        int state;
        alGetSourcei(strollSource,AL_SOURCE_STATE,&state);

        // force the current audio to play once 
        if (state != AL_PLAYING && state != AL_STOPPED) {
            playSound(strollSource);
        } else if (state == AL_STOPPED) {
            alSourceRewind(strollSource);
            // only go to next audio once the current one finishes
            player.stepIndex = generateRandomPlayerAudioIndex(player,chunks,STEP_INDEX,empty,empty);
        }

    } 

    // hitting sounds
    if (player.elapsedHit >= 0.001f && fmod(player.elapsedHit,soundFrequency) > epsilon) {
        int lower = 0;
        getAudioOutputIndexBounds(HIT_INDEX,getPlayerStandingBlock(chunks,player),lower,empty);
        unsigned int& hitSource = audioSystem.sources[player.hitIndex];

        if (playBreakSound) {
            hitSource = audioSystem.sources[lower];
        }

         // get the state of current audio
        int state;
        alGetSourcei(hitSource,AL_SOURCE_STATE,&state);

        // force the current audio to play once 
        if (state != AL_PLAYING && state != AL_STOPPED) {
            playSound(hitSource);
        } else if (state == AL_STOPPED) {
            alSourceRewind(hitSource);
            // only go to next audio once the current one finishes
            player.hitIndex = generateRandomPlayerAudioIndex(player,chunks,HIT_INDEX,empty,empty);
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
        processKeyboardInput(game.window,delta);
        // collisionDetection();
        // update game
        update(game, delta);

        processAudio(game.audioSystem,game.level);

        // render game
        render(game);

        // Avoid spinning at full CPU while nothing needs a redraw, while still
        // polling often enough to keep input and simulation responsive.
        Level& level = game.level;
        bool& doRender = level.doRender;
        if (!doRender)
            glfwWaitEventsTimeout(0.005);

    }
}

void quit(Game &game)
{
    game.running = false;

    shutdownImGui();
    shutdownAudio(game.audioSystem);

    disposeLevelResources(game.level);

    deleteCrosshair(crossHair);
    deleteBlock(crack);

    glDeleteTextures(1,&terrainAtlas);

    glDeleteProgram(game.crackBlockShader);
    glDeleteProgram(game.crosshairShader);
    glDeleteProgram(game.shader);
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

void placeBlock(Level& level)
{
    bool& doRender = level.doRender;
    bool& crouching = level.player.crouching;
    std::vector<Chunk>& chunks = level.chunks;
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal>& placedBlocks = level.placedBlocks;
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal>& brokenBlocks = level.brokenBlocks;

    glm::vec3 hitPosition = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f);
    Camera& camera = level.camera;

    int index = -1;

    if (!performRayCast(camera, hitPosition, normal, chunks, index) || index == -1) { 
        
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

    auto it = std::find_if(chunks.begin(), chunks.end(),
                           [chunkX, chunkZ](const Chunk &chunk)
                           {
                               return chunk.chunkX == chunkX && chunk.chunkZ == chunkZ;
                           });
    if (it == chunks.end())
        return;
    Chunk &chunk = *it;

    // block id to be placed
    int block = BLOCK_DIRT;

    if (worldY >= 11 && worldY <= 50)
    {
        block = BLOCK_PLAINSTONE;
    }

    else if (worldY >= 51 && worldY <= 59)
    {
        block = BLOCK_DIRT;
    }

    else if (worldY == 60)
    {
        block = BLOCK_GRASS;
    }
    else
    {
        block = BLOCK_COBBLESTONE;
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
    glm::vec3 blockPosition = glm::vec3(worldX,worldY,worldZ);


    if (brokenBlocks.find(glm::vec3(blockPosition)) != brokenBlocks.end()) {
        // block exists
        brokenBlocks.erase(blockPosition);
    }

    placedBlocks.insert({blockPosition,block});
 
    setChunkBlock(chunk, X, worldY, Z, block);

    if (overlapsPlayerXZ && isUnderFeet)
    {
        camera.position.y = worldY + 1.0f + eyeHeight;
        level.player.onGround = true;
        fallSpeed = 0.0f;
    }

    doRender = true;
}

void updateBlockBreaking(Chunk& chunk,Player& player,glm::vec3& currentBlockPosition,int& block,float& dt) {

    double& lastPlayerHit = player.lastHit;
    double& elapsedPlayerHit = player.elapsedHit;

// cancel breaking if player looks at a different block
    if (lastBlockPositionLookedAt != currentBlockPosition) {
        progress = 0.0f;        
    } else {
        // update the mining progress
        float hardness = getBlockHardness(block);
        float miningSpeed = getMiningSpeed(BARE_HAND);
        
        float divisor = doesBlockRequireTool(block) ? 150.0f : 30.0f;

        float delta = miningSpeed / (hardness * divisor);
        progress += delta * dt * 20;

        // printf("progress = %.2f \n",progress);
        
        // complete stop when block is completely destroyed
        if (progress >= 1.0f) {
            progress = 1.0f;
            lastBlockPositionLookedAt = currentBlockPosition;
            return;
        }

        // crack position in world space
        int crackX = currentBlockPosition.x;
        int crackY = currentBlockPosition.y;
        int crackZ = currentBlockPosition.z;
            
        int state = getMiningState(progress);
        changeBlock(crack,BLOCK_CRACK,state);
        crack.position = glm::vec3(crackX,crackY,crackZ);

        // calculate hit time
        float now = glfwGetTime();
        elapsedPlayerHit = now - lastPlayerHit;
    }   

    // set block for the next frame to block of this frame
    lastBlockPositionLookedAt = currentBlockPosition;

}

void breakBlock(Level& level,float dt,AudioSystem& audioSystem)
{
    bool& doRender = level.doRender;
    
    std::vector<Chunk>& chunks = level.chunks;
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal>& placedBlocks = level.placedBlocks;
    std::unordered_map<glm::vec3,int,Vec3Hash, Vec3Equal>& brokenBlocks = level.brokenBlocks;

    glm::vec3 hitPosition = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f);
    Camera& camera = level.camera;
    Player& player = level.player;
    double& lastPlayerHit = player.lastHit;
    double& elapsedPlayerHit = player.elapsedHit;

    Chunk hitChunk;

    int index = -1;

    if (!performRayCast(camera, hitPosition, normal, chunks, index) || index == -1) {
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

    Chunk &chunk = chunks.at(index);

    // get removed block id
    int block = getChunkBlock(chunk, X, Y, Z);

    updateBlockBreaking(chunk,player,hitPosition,block,dt);

    if (progress >= 0.99888f) {
        setChunkBlock(chunk, X, Y, Z, BLOCK_AIR);
        processAudio(audioSystem,level,true);
    }

    if (block == BLOCK_BEDROCK)
        return;

    // block position in world space
    glm::vec3 blockPosition = glm::vec3(worldX,Y,worldZ);

     if (placedBlocks.find(glm::vec3(blockPosition)) != placedBlocks.end()) {
        // block exists
        placedBlocks.erase(blockPosition);
    }

    brokenBlocks.insert({blockPosition,block});

    doRender = true;

}

int randomInt(int min, int max) {
    // 'static' ensures the engine is seeded only once across all function calls
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}