#pragma once


struct CrossHair {
    unsigned int vao,vbo;
};

CrossHair buildCrosshair();
void drawCrosshair(CrossHair& cross,int shaderID);
void deleteCrosshair(CrossHair& cross);