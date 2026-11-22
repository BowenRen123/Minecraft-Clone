#pragma once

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


const int SCREEN_WIDTH = 854;
const int SCREEN_HEIGHT = 480;

const int BLOCK_AIR = 0;
const int BLOCK_GRASS = 1;
const int BLOCK_DIRT = 2;
const int BLOCK_PLAINSTONE = 3;
const int BLOCK_COBBLESTONE = 4;
const int BLOCK_BEDROCK = 5;
const int BLOCK_GRASS_SIDE = 6;

const int BLOCK_CRACK = 15;

const int BARE_HAND = 10e3;

const int CULL_BLOCK = 200;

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