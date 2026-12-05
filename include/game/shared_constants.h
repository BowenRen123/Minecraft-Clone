#pragma once

#include "glm/glm.hpp"

struct Vec3Equal
{
    bool operator()(const glm::vec3& a, const glm::vec3& b) const
    {
        return a.x == b.x &&
               a.y == b.y &&
               a.z == b.z;
    }
};

struct Vec3Hash
{
    size_t operator()(const glm::vec3& v) const
    {
        size_t h1 = std::hash<float>{}(v.x);
        size_t h2 = std::hash<float>{}(v.y);
        size_t h3 = std::hash<float>{}(v.z);

        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};


struct Vec2Equal {
    bool operator()(const glm::ivec2& a, const glm::ivec2& b) const {
        return a.x == b.x && a.y == b.y;
    }
};

struct Vec2Hash {
    size_t operator()(const glm::ivec2& v) const {
        size_t h1 = std::hash<int>{}(v.x);
        size_t h2 = std::hash<int>{}(v.y);
        
        return h1 ^ (h2 << 1);
    }
};


const int SCREEN_WIDTH = 854;
const int SCREEN_HEIGHT = 480;

const float ASPECT_RATIO = (float) SCREEN_WIDTH / (float) SCREEN_HEIGHT;

const int BLOCK_AIR = 0;
const int BLOCK_GRASS = 1;
const int BLOCK_DIRT = 2;
const int BLOCK_PLAINSTONE = 3;
const int BLOCK_COBBLESTONE = 4;
const int BLOCK_BEDROCK = 5;
const int BLOCK_GRASS_SIDE = 6;
const int BLOCK_OAK_LOG = 7;
const int BLOCK_OAK_LOG_SIDE = 8;
const int BLOCK_LEAVES_FANCY = 9;
const int BLOCK_LEAVES_FAST = 10;
const int BLOCK_WATER = 11;
const int BLOCK_CRACK = 15;
const int BLOCK_OAK_PLANKS = 16;
const int BLOCK_CRAFTING_TABLE = 17;
const int BLOCK_CRAFTING_TABLE_SIDE1 = 18;
const int BLOCK_CRAFTING_TABLE_SIDE2 = 19;

const int BARE_HAND = 10e3;

const int CULL_BLOCK = 200;

const int ITEM_STICK = 80;

const int ITEM_WOODEN_SWORD = 81;
const int ITEM_WOODEN_SHOVEL = 82;
const int ITEM_WOODEN_PICKAXE = 83;
const int ITEM_WOODEN_AXE = 84;
const int ITEM_WOODEN_HOE = 85;


const int MIN_BLOCK = 0;
const int MAX_BLOCK = 4;

const int LEFT_FACE = 0;
const int RIGHT_FACE = 1;
const int TOP_FACE = 2;
const int BOTTOM_FACE = 3;
const int FRONT_FACE = 4;
const int BACK_FACE = 5;

const int CULL_NO_AXES = 0;
const int CULL_POSITIVE_X_AXES = 1;
const int CULL_NEGATIVE_X_AXES = 2;
const int CULL_POSITIVE_Y_AXES = 4;
const int CULL_NEGATIVE_Y_AXES = 8;
const int CULL_POSITIVE_Z_AXES = 16;
const int CULL_NEGATIVE_Z_AXES = 32;

static constexpr float tileWidth = 0.0625f;
static constexpr float tileHeight = tileWidth;

const int STEP_INDEX = 20012;
const int HIT_INDEX = 20013;

const int EMPTY_PARAMETER = -99999;

const int UNSELECTED_HOTBAR_SLOT = 1102;
const int SELECTED_HOTBAR_SLOT = 1103;
const int EMPTY_HEART = 1104;
const int HALF_HEART = 1105;
const int FULL_HEART = 1106;

const float PLAYER_MAX_HEALTHPOINTS = 10.0f;

const int MAXIMUM_HOTBAR_SLOTS = 9;

const int NO_MENU = 9949; // gameplay
const int INVENTORY_MENU = 9950; // player inventory
const int CRAFTING_MENU = 9951; // crafting table menu


struct Item {
    glm::vec3 position;

    unsigned int vao;
    unsigned int vbo;
    unsigned int ebo;

    unsigned int texture;
};


inline float inventoryScale = 2.5f;

inline float inventoryNumbersScaleWidth = 3.80f / 100.00f;
inline float inventoryNumbersScaleHeight = 3.20f / 100.00f;

const int MAXIMUM_INVENTORY_SLOT_ID = 44;