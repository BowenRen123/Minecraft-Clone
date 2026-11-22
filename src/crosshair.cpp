#include "crosshair.h"
#include "glad/glad.h"
#include "shader.h"
#include "shared_constants.h"

 
float vertex[] = {
    0.0f,0.0f
};
 
CrossHair buildCrosshair() {

    CrossHair c;

    unsigned int vao, vbo;

    glGenVertexArrays(1,&vao);
    glGenBuffers(1,&vbo);
    
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertex),vertex,GL_STATIC_DRAW);

    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    
    glBindVertexArray(0);

    c.vao = vao;
    c.vbo = vbo;
    
    return c;
}

void drawCrosshair(CrossHair& cross,int shaderID) {
   
    glUseProgram(shaderID);
    glBindVertexArray(cross.vao);

    setUniformFloat(shaderID,"aspect",(float)SCREEN_WIDTH/(float)SCREEN_HEIGHT);
    glDrawArrays(GL_POINTS,0,1);
    
    glBindVertexArray(0);
}

void deleteCrosshair(CrossHair& cross) {
    glDeleteVertexArrays(1,&cross.vao);
    glDeleteBuffers(1,&cross.vbo);
}