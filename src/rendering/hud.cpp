#include "hud.h"
#include "shared_constants.h"
#include "shader.h"
#include "algorithm"

CrossHair crossHair = {};
HotBarSlot unselectedSlot = {.selected = false};
HotBarSlot selectedSlot = {.selected = true};
Heart fullHeart = {};
Heart halfHeart = {};
Heart emptyHeart = {};

float unselectedSlotScale = 2.05882353f;

float heartScale = 2.0f;
float halfAndEmptyHeartScale = heartScale * 0.85f;

// init the selected and unselected hotbar strips
void initUnselectedHotBarStrip(bool init, float uiRatio)
{

    GLFWwindow *window = glfwGetCurrentContext();
    int screenWidth = 0;
    int screenHeight = 0;
    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);

    if (screenWidth <= 0 || screenHeight <= 0)
        return;

    if (!init)
    {
        unselectedSlot.vertices.clear();
        unselectedSlot.texCoords.clear();
        unselectedSlot.indices.clear();
    }

    float scale = unselectedSlotScale * uiRatio;

    float u = 0.0f, v = 0.0f, w = 0.0f, h = 0.0f;
    getHudTexInfo(UNSELECTED_HOTBAR_SLOT, u, v, w, h);

    float wNdc = (float)(w * 256.0f / (float)screenWidth) * 2.0f;
    float hNdc = (float)(h * 256.0f / (float)screenHeight) * 2.0f;

    float minX = -(wNdc * scale) / 2.0f;
    float maxX = (wNdc * scale) / 2.0f;
    float minY = -0.999f + (float)(hNdc * scale);
    float maxY = -0.999f;

    // top-left
    unselectedSlot.vertices.push_back(glm::vec2(minX, minY));
    unselectedSlot.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    unselectedSlot.vertices.push_back(glm::vec2(maxX, minY));
    unselectedSlot.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    unselectedSlot.vertices.push_back(glm::vec2(minX, maxY));
    unselectedSlot.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    unselectedSlot.vertices.push_back(glm::vec2(maxX, maxY));
    unselectedSlot.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    unselectedSlot.indices.push_back(0);
    unselectedSlot.indices.push_back(1);
    unselectedSlot.indices.push_back(2);

    unselectedSlot.indices.push_back(2);
    unselectedSlot.indices.push_back(1);
    unselectedSlot.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(unselectedSlot.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, unselectedSlot.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, unselectedSlot.vertices.size() * sizeof(glm::vec2),
                 unselectedSlot.vertices.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(0);
    }

    if (init)
    {
        glGenBuffers(1, &vboTex);
        glBindBuffer(GL_ARRAY_BUFFER, vboTex);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, unselectedSlot.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, unselectedSlot.texCoords.size() * sizeof(glm::vec2),
                 unselectedSlot.texCoords.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, unselectedSlot.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, unselectedSlot.indices.size() * sizeof(unsigned int),
                 unselectedSlot.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        unselectedSlot.vao = vao;
        unselectedSlot.vboTex = vboTex;
        unselectedSlot.vboPos = vboPos;
        unselectedSlot.ebo = ebo;
    }

    unselectedSlot.width = wNdc * scale;
    unselectedSlot.height = hNdc * scale;
}

void initSelectedHotBarStrip(bool init, float uiRatio)
{

    if (!init)
    {
        selectedSlot.vertices.clear();
        selectedSlot.texCoords.clear();
        selectedSlot.indices.clear();
    }

    GLFWwindow *window = glfwGetCurrentContext();
    int screenWidth = 0;
    int screenHeight = 0;
    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);

    if (screenWidth <= 0 || screenHeight <= 0)
        return;

    float scale = unselectedSlotScale * uiRatio;

    float u = 0.0f, v = 0.0f, w = 0.0f, h = 0.0f;
    getHudTexInfo(SELECTED_HOTBAR_SLOT, u, v, w, h);

    float wNdc = (float)(w * 256.0f / (float)screenWidth) * 2.0f;
    float hNdc = (float)(h * 256.0f / (float)screenHeight) * 2.0f;

    float minX = -(wNdc * scale) / 2.0f;
    float maxX = (wNdc * scale) / 2.0f;
    float minY = -0.999f + (float)(hNdc * scale);
    float maxY = -0.999f;

    // top-left
    selectedSlot.vertices.push_back(glm::vec2(minX, minY));
    selectedSlot.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    selectedSlot.vertices.push_back(glm::vec2(maxX, minY));
    selectedSlot.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    selectedSlot.vertices.push_back(glm::vec2(minX, maxY));
    selectedSlot.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    selectedSlot.vertices.push_back(glm::vec2(maxX, maxY));
    selectedSlot.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    selectedSlot.indices.push_back(0);
    selectedSlot.indices.push_back(1);
    selectedSlot.indices.push_back(2);

    selectedSlot.indices.push_back(2);
    selectedSlot.indices.push_back(1);
    selectedSlot.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(selectedSlot.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, selectedSlot.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, selectedSlot.vertices.size() * sizeof(glm::vec2),
                 selectedSlot.vertices.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(0);
    }

    if (init)
    {
        glGenBuffers(1, &vboTex);
        glBindBuffer(GL_ARRAY_BUFFER, vboTex);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, selectedSlot.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, selectedSlot.texCoords.size() * sizeof(glm::vec2),
                 selectedSlot.texCoords.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, selectedSlot.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, selectedSlot.indices.size() * sizeof(unsigned int),
                 selectedSlot.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        selectedSlot.vao = vao;
        selectedSlot.vboTex = vboTex;
        selectedSlot.vboPos = vboPos;
        selectedSlot.ebo = ebo;
    }

    selectedSlot.width = wNdc * scale;
    selectedSlot.height = hNdc * scale;
}

void initHalfHeart(bool init, float uiRatio)
{

    GLFWwindow *window = glfwGetCurrentContext();
    int screenWidth = 0;
    int screenHeight = 0;
    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);

    if (screenWidth <= 0 || screenHeight <= 0)
        return;

    if (!init)
    {
        halfHeart.vertices.clear();
        halfHeart.texCoords.clear();
        halfHeart.indices.clear();
    }

    float scale = halfAndEmptyHeartScale * uiRatio;

    float u = 0.0f, v = 0.0f, w = 0.0f, h = 0.0f;
    getHudTexInfo(HALF_HEART, u, v, w, h);

    float wNdc = (float)(w * 256.0f / (float)screenWidth) * 2.0f;
    float hNdc = (float)(h * 256.0f / (float)screenHeight) * 2.0f;

    float minX = -(wNdc * scale) / 2.0f;
    float maxX = (wNdc * scale) / 2.0f;

    float minY = -0.999f + unselectedSlot.height + (hNdc * scale);
    float maxY = -0.999f + unselectedSlot.height;

    // top-left
    halfHeart.vertices.push_back(glm::vec2(minX, minY));
    halfHeart.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    halfHeart.vertices.push_back(glm::vec2(maxX, minY));
    halfHeart.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    halfHeart.vertices.push_back(glm::vec2(minX, maxY));
    halfHeart.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    halfHeart.vertices.push_back(glm::vec2(maxX, maxY));
    halfHeart.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    halfHeart.indices.push_back(0);
    halfHeart.indices.push_back(1);
    halfHeart.indices.push_back(2);

    halfHeart.indices.push_back(2);
    halfHeart.indices.push_back(1);
    halfHeart.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(halfHeart.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, halfHeart.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, halfHeart.vertices.size() * sizeof(glm::vec2),
                 halfHeart.vertices.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(0);
    }

    if (init)
    {
        glGenBuffers(1, &vboTex);
        glBindBuffer(GL_ARRAY_BUFFER, vboTex);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, halfHeart.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, halfHeart.texCoords.size() * sizeof(glm::vec2),
                 halfHeart.texCoords.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, halfHeart.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, halfHeart.indices.size() * sizeof(unsigned int),
                 halfHeart.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        halfHeart.vao = vao;
        halfHeart.vboTex = vboTex;
        halfHeart.vboPos = vboPos;
        halfHeart.ebo = ebo;
    }

    halfHeart.width = wNdc * scale;
    halfHeart.height = hNdc * scale;
}

void initFullHeart(bool init, float uiRatio)
{
    GLFWwindow *window = glfwGetCurrentContext();
    int screenWidth = 0;
    int screenHeight = 0;
    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);

    if (screenWidth <= 0 || screenHeight <= 0)
        return;

    if (!init)
    {
        fullHeart.vertices.clear();
        fullHeart.texCoords.clear();
        fullHeart.indices.clear();
    }

    float scale = heartScale * uiRatio;

    float u = 0.0f, v = 0.0f, w = 0.0f, h = 0.0f;
    getHudTexInfo(FULL_HEART, u, v, w, h);

    float wNdc = (float)(w * 256.0f / (float)screenWidth) * 2.0f;
    float hNdc = (float)(h * 256.0f / (float)screenHeight) * 2.0f;

    float minX = -(wNdc * scale) / 2.0f;
    float maxX = (wNdc * scale) / 2.0f;

    float minY = -0.999f + unselectedSlot.height + (hNdc * scale);
    float maxY = -0.999f + unselectedSlot.height;

    // top-left
    fullHeart.vertices.push_back(glm::vec2(minX, minY));
    fullHeart.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    fullHeart.vertices.push_back(glm::vec2(maxX, minY));
    fullHeart.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    fullHeart.vertices.push_back(glm::vec2(minX, maxY));
    fullHeart.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    fullHeart.vertices.push_back(glm::vec2(maxX, maxY));
    fullHeart.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    fullHeart.indices.push_back(0);
    fullHeart.indices.push_back(1);
    fullHeart.indices.push_back(2);

    fullHeart.indices.push_back(2);
    fullHeart.indices.push_back(1);
    fullHeart.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(fullHeart.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, fullHeart.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, fullHeart.vertices.size() * sizeof(glm::vec2),
                 fullHeart.vertices.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(0);
    }

    if (init)
    {
        glGenBuffers(1, &vboTex);
        glBindBuffer(GL_ARRAY_BUFFER, vboTex);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, fullHeart.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, fullHeart.texCoords.size() * sizeof(glm::vec2),
                 fullHeart.texCoords.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, fullHeart.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, fullHeart.indices.size() * sizeof(unsigned int),
                 fullHeart.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        fullHeart.vao = vao;
        fullHeart.vboTex = vboTex;
        fullHeart.vboPos = vboPos;
        fullHeart.ebo = ebo;
    }

    fullHeart.width = wNdc * scale;
    fullHeart.height = hNdc * scale;
}

void initEmptyHeart(bool init, float uiRatio)
{

    GLFWwindow *window = glfwGetCurrentContext();
    int screenWidth = 0;
    int screenHeight = 0;
    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);

    if (screenWidth <= 0 || screenHeight <= 0)
        return;

    if (!init)
    {
        emptyHeart.vertices.clear();
        emptyHeart.texCoords.clear();
        emptyHeart.indices.clear();
    }

    float scale = halfAndEmptyHeartScale * uiRatio;

    float u = 0.0f, v = 0.0f, w = 0.0f, h = 0.0f;
    getHudTexInfo(EMPTY_HEART, u, v, w, h);

    float wNdc = (float)(w * 256.0f / (float)screenWidth) * 2.0f;
    float hNdc = (float)(h * 256.0f / (float)screenHeight) * 2.0f;

    float minX = -(wNdc * scale) / 2.0f;
    float maxX = (wNdc * scale) / 2.0f;

    float minY = -0.999f + unselectedSlot.height + (hNdc * scale);
    float maxY = -0.999f + unselectedSlot.height;

    // top-left
    emptyHeart.vertices.push_back(glm::vec2(minX, minY));
    emptyHeart.texCoords.push_back(glm::vec2(u, v + h));

    // top-right
    emptyHeart.vertices.push_back(glm::vec2(maxX, minY));
    emptyHeart.texCoords.push_back(glm::vec2(u + w, v + h));

    // bottom-left
    emptyHeart.vertices.push_back(glm::vec2(minX, maxY));
    emptyHeart.texCoords.push_back(glm::vec2(u, v));

    // bottom-right
    emptyHeart.vertices.push_back(glm::vec2(maxX, maxY));
    emptyHeart.texCoords.push_back(glm::vec2(u + w, v));

    // triangle winding and indices
    emptyHeart.indices.push_back(0);
    emptyHeart.indices.push_back(1);
    emptyHeart.indices.push_back(2);

    emptyHeart.indices.push_back(2);
    emptyHeart.indices.push_back(1);
    emptyHeart.indices.push_back(3);

    unsigned int vao, vboTex, vboPos, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(emptyHeart.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vboPos);
        glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, emptyHeart.vboPos);
    }

    glBufferData(GL_ARRAY_BUFFER, emptyHeart.vertices.size() * sizeof(glm::vec2),
                 emptyHeart.vertices.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(0);
    }

    if (init)
    {
        glGenBuffers(1, &vboTex);
        glBindBuffer(GL_ARRAY_BUFFER, vboTex);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, emptyHeart.vboTex);
    }

    glBufferData(GL_ARRAY_BUFFER, emptyHeart.texCoords.size() * sizeof(glm::vec2),
                 emptyHeart.texCoords.data(), GL_STATIC_DRAW);

    if (init)
    {
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void *)0);
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, emptyHeart.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, emptyHeart.indices.size() * sizeof(unsigned int),
                 emptyHeart.indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        emptyHeart.vao = vao;
        emptyHeart.vboTex = vboTex;
        emptyHeart.vboPos = vboPos;
        emptyHeart.ebo = ebo;
    }

    emptyHeart.width = wNdc * scale;
    emptyHeart.height = hNdc * scale;
}

void initHud()
{
    crossHair = buildCrosshair();

    initSelectedHotBarStrip();
    initUnselectedHotBarStrip();

    initHalfHeart();
    initFullHeart();
    initEmptyHeart();
}

void drawHotBar(int &shader, unsigned int &guiTexture, Player &player, Inventory &inventory,
                int &modelProgram,Font& font,int& fontShader)
{

    GLFWwindow *window = glfwGetCurrentContext();

    if (!window)
        return;

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);

    float aspectRatio = (float)width / (float)height;
    Slot *hotbars = inventory.hotbar;

    int slots = MAXIMUM_HOTBAR_SLOTS;
    int halfSlots = slots / 2;

    float rotX = 30.0f;
    float rotY = 225.0f;
    float rotZ = 0.0f;

    bool drawHotbarItems = hotbars != NULL;
    float uniformScale = (12.0f / 160.0f);

    float slotWidthNDC = 16.0f / 176.0f * unselectedSlot.width * slots;
    float slotHeightNDC = 16.0f / 160.0f * unselectedSlot.height * slots;

    float rotatedScaleX = (cos(glm::radians(rotX)) + cos(glm::radians(90 - rotX))) * uniformScale;
    float slotWidthOffset = abs(slotWidthNDC - rotatedScaleX) * 0.5f;

    float itemScale = 1.5f * uniformScale;

    float hotbarLeft = -unselectedSlot.width / 2.0f - 0.81f * halfSlots * unselectedSlot.width;
    float hotbarBottom = -0.999f + slotWidthNDC / 2.0f + 0.005;

    // draw unselected slot bars
    glUseProgram(shader);
    setUniformInt(shader, "tex", 0);

    glm::mat4 model = glm::mat4(1.0f);

    // draw hotbar strips
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, guiTexture);
    glBindVertexArray(unselectedSlot.vao);

    for (int i = 0; i < slots; i++)
    {
        int index = (float)(i - halfSlots);
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(unselectedSlot.width * index, 0.0f, 0.0f));
        setUniformMat4(shader, "model", model);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    
    glBindVertexArray(selectedSlot.vao);

    // slots are indexed (0) from the first slot
    int &slotIndex = player.slotIndex;

    // draw selected slot bar

    int index = (float)(slotIndex - halfSlots);
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(selectedSlot.width * index, 0.0f, 0.0f));
    setUniformMat4(shader, "model", model);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    float slotCenterX = 0.0f;
    float slotCenterY = 0.0f;

    float zero = 0.0f;

    float captionX = 0.0f;
    float captionY = 0.0f;

    float captionOffsetX = 0.010f;
    float captionOffsetY = 0.016f;

    glm::vec3 white = glm::vec3(1.0f);

    glEnable(GL_DEPTH_TEST);

    // draw hotbar items
    for (int i = 0; i < slots; i++)
    {

        int index = i;

        // slotCenterX = inventoryLeft + i * (slotWidthNDC * 1.125f) + slotWidthOffset / aspectRatio;
        slotCenterX = hotbarLeft + i * (unselectedSlot.width) + slotWidthOffset / aspectRatio;
        slotCenterY = hotbarBottom;

        Slot &itemSlot = hotbars[i];

        if (itemSlot.empty || itemSlot.quantity == 0) continue;

        if (itemSlot.isBlock)
        {
            Block &block = itemSlot.block;
            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawBlockModelled(block, position, modelProgram, aspectRatio,
                              uniformScale, uniformScale, uniformScale, rotX, rotY, rotZ);
        }
        else
        {
            slotCenterX = hotbarLeft + i * (unselectedSlot.width) - 0.71 * uniformScale;
            slotCenterY -= 0.25f * uniformScale;

            Item &item = itemSlot.item;
            glm::vec3 position = glm::vec3(slotCenterX * aspectRatio, slotCenterY, 0.5f);

            drawItemModelled(item, position, modelProgram, aspectRatio,
                             itemScale, itemScale, itemScale, rotX, rotY, rotZ);
        }

        if (itemSlot.quantity > 1)
        {
            int &quantity = itemSlot.quantity;

            char itemCount[3] = "";
            snprintf(itemCount, sizeof(itemCount), "%d", quantity);

            int digits = strlen(itemCount);

            slotCenterX = hotbarLeft + i * (unselectedSlot.width) + slotWidthOffset / aspectRatio;
            slotCenterY = hotbarBottom + 0.005;

            captionX = slotCenterX - inventoryNumbersScaleWidth * (digits - 1) + captionOffsetX;
            captionY = slotCenterY - captionOffsetY;

            glm::vec2 textPosition = glm::vec2(captionX * aspectRatio, captionY);

            drawText(fontShader, font, textPosition, inventoryNumbersScaleWidth, inventoryNumbersScaleHeight,
                     white, itemCount, aspectRatio);
        }
    }

    glUseProgram(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_DEPTH_TEST);
}

void drawHealthBar(int &shader, unsigned int &iconTexture, Player &player)
{

    // draw the left heart at the left corner x of the hotbar
    int slots = MAXIMUM_HOTBAR_SLOTS;
    int halfSlots = slots / 2;

    glUseProgram(shader);
    glm::mat4 model = glm::mat4(1.0f);

    // computes number of each variant of heart to be drawn
    float wholeHearts = floor(player.health);
    float halfHearts = (int)(player.health * 2.0f) % 2 == 1 ? 1.0f : 0.0f;
    float emptyHearts = (float)(PLAYER_MAX_HEALTHPOINTS - ceil(player.health));

    setUniformMat4(shader, "model", model);

    // draw whole hearts
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, iconTexture);
    glBindVertexArray(fullHeart.vao);

    // flag to draw the hearts consequtively
    float correction = 0.0055f;

    // bottom left corner position of health bar (x,y)
    glm::vec2 bottomLeft = glm::vec2(-halfSlots * unselectedSlot.width - fullHeart.width / 1.55f);

    int i = 0;
    for (i = 0; i < wholeHearts; i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(
                                          bottomLeft.x + (fullHeart.width - correction) * i, 0.0f, 0.0f));
        setUniformMat4(shader, "model", model);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    // draw half hearts
    float xOffset = abs(fullHeart.width - emptyHeart.width);
    bottomLeft.x += i * (fullHeart.width - correction);
    i = 0;

    if (halfHearts > 0)
    {

        // empty heart
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(
                                          bottomLeft.x + (emptyHeart.width + xOffset - correction) * i, 0.0f, 0.0f));
        setUniformMat4(shader, "model", model);

        glBindVertexArray(emptyHeart.vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindVertexArray(halfHeart.vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        bottomLeft.x += (emptyHeart.width + xOffset - correction);
    }

    glBindVertexArray(emptyHeart.vao);
    // draw empty hearts
    for (i = 0; i < emptyHearts; i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(
                                          bottomLeft.x + (emptyHeart.width + xOffset - correction) * i, 0.0f, 0.0f));
        setUniformMat4(shader, "model", model);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}

void updateHud(float uvRatio)
{
    initSelectedHotBarStrip(false, uvRatio);
    initUnselectedHotBarStrip(false, uvRatio);

    initHalfHeart(false, uvRatio);
    initFullHeart(false, uvRatio);
    initEmptyHeart(false, uvRatio);
}

void drawHud(Game &game, unsigned int &guiTexture, unsigned int &iconTexture,
             int &shader, int &modelShader,Font& font,int& fontShader)
{

    Level &level = game.level;
    Player &player = level.player;
    Inventory &inventory = *player.inventory;

    drawCrosshair(crossHair, game.crosshairShader);
    drawHotBar(shader, guiTexture, player, inventory, modelShader,font,fontShader);
    drawHealthBar(shader, iconTexture, player);

    glUseProgram(0);
}

void cleanHotbarSlot(HotBarSlot &selectedSlot)
{
    glDeleteBuffers(1, &selectedSlot.ebo);
    glDeleteBuffers(1, &selectedSlot.vboTex);
    glDeleteBuffers(1, &selectedSlot.vboPos);
    glDeleteVertexArrays(1, &selectedSlot.vao);

    selectedSlot.vertices.clear();
    selectedSlot.texCoords.clear();
    selectedSlot.indices.clear();
}

void cleanHeart(Heart &heart)
{
    glDeleteBuffers(1, &heart.ebo);
    glDeleteBuffers(1, &heart.vboTex);
    glDeleteBuffers(1, &heart.vboPos);
    glDeleteVertexArrays(1, &heart.vao);

    heart.vertices.clear();
    heart.texCoords.clear();
    heart.indices.clear();
}

void closeHud()
{
    cleanHotbarSlot(selectedSlot);
    cleanHotbarSlot(unselectedSlot);
    deleteCrosshair(crossHair);

    cleanHeart(fullHeart);
    cleanHeart(halfHeart);
    cleanHeart(emptyHeart);
}

// get the texture bottom leftcoordinates and
// width and height of the preferred hud component from its u and v
void getHudTexInfo(int ID, float &u, float &v, float &w, float &h)
{
    if (ID == UNSELECTED_HOTBAR_SLOT)
    {
        u = 0.0035;
        v = 0.918;
        w = 20.0f / 256.0f;
        h = 20.0f / 256.0f;
    }
    else if (ID == SELECTED_HOTBAR_SLOT)
    {
        u = 0.0035;
        v = 0.827f;
        w = 20.0f / 256.0f;
        h = 20.5f / 256.0f;
    }
    else if (ID == EMPTY_HEART)
    {
        u = 0.0625;
        v = 0.9648;
        w = 9.0f / 256.0f;
        h = 9.0f / 256.0f;
    }
    else if (ID == HALF_HEART)
    {
        u = 0.2383;
        v = 0.9648;
        w = 9.0f / 256.0f;
        h = 9.0f / 256.0f;
    }
    else if (ID == FULL_HEART)
    {
        u = 0.2031;
        v = 0.9648;
        w = 9.0f / 256.0f;
        h = 9.0f / 256.0f;
    }
}
