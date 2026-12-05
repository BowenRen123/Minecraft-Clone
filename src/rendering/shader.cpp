#include "shader.h"
#include <glad/glad.h>
#include <string.h>

const int SHADER_TYPE_VERTEX = 0;
const int SHADER_TYPE_FRAGMENT = 1;
const int SHADER_TYPE_PROGRAM = 2;
const int SHADER_TYPE_GEOMETRY = 3;



// check for compilation errors for shaders and program
void checkCompilationErrors(int shader,int type) {

    char info[1024];
    int success;

    char typeString[4][64] = {"VERTEX","FRAGMENT","PROGRAM","GEOMETRY"};
    char* shaderType = typeString[type];

    // for the shader program
    if (strcmp(shaderType,"PROGRAM") == 0) {
        glGetProgramiv(shader,GL_LINK_STATUS,&success);
        
        if (!success) {
            glGetProgramInfoLog(shader,1024,NULL,info);
            printf("Shader: %s link error: %s \n",shaderType,info);
        }

        // for individual shaders (vertex,geometry and fragment)
    } else {
        glGetShaderiv(shader,GL_COMPILE_STATUS,&success);
        
        if (!success) {
            glGetShaderInfoLog(shader,1024,NULL,info);
            printf("Shader: %s compile error: %s \n",shaderType,info);
        }
    }

}

// load shaders from disk and store it as an integer 
int createShaderProgram(const char* vertPath,const char* fragPath,
const char* geomPath) {
    char lineBuff[100] = "";
    
    // read the vertex shader
    char vertexShaderSource[1024] = "";
    
    FILE* fileVertexShader = fopen(vertPath,"r");
    
    if (!fileVertexShader) {
        printf("failed to load vertex shader, path: %s \n",vertPath);
    }

    while (fgets(lineBuff,1024,fileVertexShader) != NULL) {
        strcat(vertexShaderSource,lineBuff);
    }

    fclose(fileVertexShader);
    sprintf(lineBuff,"");

    // read the fragment shader
    
    char fragmentShaderSource[1024] = "";
    FILE* fileFragmentShader = fopen(fragPath,"r");
    
    if (!fileFragmentShader) {
        printf("failed to load fragment shader, path: %s \n",fragPath);
    }

    while (fgets(lineBuff,1024,fileFragmentShader) != NULL) {
        strcat(fragmentShaderSource,lineBuff);
    }

    fclose(fileFragmentShader);
    sprintf(lineBuff,"");

    // read geometry shader if needed
    char geometryShaderSource[1024] = "";
    if (geomPath != NULL) {
        
        FILE* fileGeometryShader = fopen(geomPath,"r");

        if (!fileGeometryShader) {
            printf("failed to load geometry shader, path: %s \n",geomPath);
        }

        while (fgets(lineBuff,1024,fileGeometryShader) != NULL) {
            strcat(geometryShaderSource,lineBuff);
        }

        fclose(fileGeometryShader);
    }

    // create shader objects
    
    const GLchar* glVertSource = vertexShaderSource;
    const GLchar* glFragSource = fragmentShaderSource;

    // create vertex shader
    int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex,1,&glVertSource,NULL);
    glCompileShader(vertex);
    checkCompilationErrors(vertex,SHADER_TYPE_VERTEX);

    // create fragment shader
    int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment,1,&glFragSource,NULL);
    glCompileShader(fragment);
    checkCompilationErrors(fragment,SHADER_TYPE_FRAGMENT);

    int geometry;

    // create geometry shader if needed
    if (geomPath != NULL) {
        const GLchar* glGeomSource = geometryShaderSource;
        geometry = glCreateShader(GL_GEOMETRY_SHADER);
        glShaderSource(geometry,1,&glGeomSource,NULL);
        glCompileShader(geometry);
        checkCompilationErrors(geometry,SHADER_TYPE_GEOMETRY);
    }

    // create program and compile it
    int program = glCreateProgram();
    glAttachShader(program,vertex);
    glAttachShader(program,fragment);
    
    // link geometry to program if necessary
    if (geomPath != NULL) {
        glAttachShader(program,geometry);
    }

    glLinkProgram(program);
    checkCompilationErrors(program,SHADER_TYPE_PROGRAM);
 
    if (geomPath != NULL) {
        glDeleteShader(geometry);
    }

    
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

// shader uniforms
void setUniformInt(int programID,char* name,int i) {
    glUniform1i(glGetUniformLocation(programID,name),i);
}

void setUniformFloat(int programID,char* name,float f) {
    glUniform1f(glGetUniformLocation(programID,name),f);
}

void setUniformBool(int programID,char* name,bool b) {
    setUniformInt(programID,name,(int)b);
}

void setUniformVec3(int programID,char* name,glm::vec3 vec) {
    glUniform3fv(glGetUniformLocation(programID,name),1,glm::value_ptr(vec));
}

void setUniformVec3(int programID,char* name,float x,float y,float z) {
    glm::vec3 vec = {x,y,z};
    glUniform3fv(glGetUniformLocation(programID,name),1,glm::value_ptr(vec));
}

void setUniformVec4(int programID,char* name,glm::vec4 vec) {
    glUniform4fv(glGetUniformLocation(programID,name),1,glm::value_ptr(vec));
}

void setUniformVec4(int programID,char* name,float x,float y,float z,float w) {
    glm::vec4 vec = {x,y,z,w};
    glUniform4fv(glGetUniformLocation(programID,name),1,glm::value_ptr(vec));
}

void setUniformMat3(int programID,char* name,glm::mat3 mat) {
    glUniformMatrix3fv(glGetUniformLocation(programID,name),1,GL_FALSE,glm::value_ptr(mat));
}

void setUniformMat4(int programID,char* name,glm::mat4 mat) {
    glUniformMatrix4fv(glGetUniformLocation(programID,name),1,GL_FALSE,glm::value_ptr(mat));
}
