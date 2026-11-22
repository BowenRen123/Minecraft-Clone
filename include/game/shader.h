#pragma once

#include <stdio.h>

#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"

// load shaders from disk and store it as an integer 
int createShaderProgram(const char* vertPath,const char* fragPath,const char* geomPath=NULL);


// check for compilation errors 
void checkCompilationErrors(int shader,int type);


// shader uniforms
void setUniformInt(int programID,char* name,int i);
void setUniformFloat(int programID,char* name,float f);
void setUniformBool(int programID,char* name,bool b);
void setUniformVec3(int programID,char* name,glm::vec3 vec);
void setUniformVec3(int programID,char* name,float x,float y,float z);
void setUniformVec4(int programID,char* name,glm::vec4 vec);
void setUniformVec4(int programID,char* name,float x,float y,float z,float w);
void setUniformMat3(int programID,char* name,glm::mat3 mat);
void setUniformMat4(int programID,char* name,glm::mat4 mat);
