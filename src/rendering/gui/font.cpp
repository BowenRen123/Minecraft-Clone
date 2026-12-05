#include "font.h"
#include "shared_constants.h"
#include "glad/glad.h"

#include <string.h>

float fontU = 0.0;
float fontV = 0.0;

float fontVertices[] = {

    // FRONT (+Z)
    // 0, 1, 2, 3
    // Bottom-left, bottom-right, top-right, top-left
    -1.0f, -1.0f, fontU,            fontV,
     1.0f, -1.0f, fontU+tileWidth, fontV,
     1.0f,  1.0f, fontU+tileWidth, fontV+tileHeight,
    -1.0f,  1.0f, fontU,            fontV+tileHeight,
};

unsigned int fontIndices[] = {

    // FRONT (+Z)
    0, 1, 2,
    2, 3, 0,
};

Font openFont(unsigned int& fontTexture,bool init) {

    Font font = {};
    font.fontAtlas = fontTexture;

    unsigned int vao, vbo, ebo;

    if (init)
    {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
    }
    else
    {
        glBindVertexArray(font.vao);
    }

    if (init)
    {
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
    }
    else
    {
        glBindBuffer(GL_ARRAY_BUFFER, font.vbo);
    }

    glBufferData(GL_ARRAY_BUFFER, sizeof(fontVertices),
                 fontVertices, GL_STATIC_DRAW);

    if (init)
    {
        // position
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void *)0);
        glEnableVertexAttribArray(0);
    
        // texture coordinate
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void *)(2*sizeof(float)));
        glEnableVertexAttribArray(1);
    }

    if (init)
    {
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    }
    else
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, font.ebo);
    }

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(fontIndices),
                 fontIndices, GL_STATIC_DRAW);

    glBindVertexArray(0);

    if (init)
    {
        font.vao = vao;
        font.vbo = vbo;
        font.ebo = ebo;
    }

    return font;
}

void getFontUV(char& ch,float& u,float& v) {

    if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) {
 
        int index = ch;

        int column = index % 16;
        int row = index / 16;

        u = column * tileWidth;
        v = (15 - row) * tileHeight;

    }

}   

void changeFontUV(Font& font,char& ch) {

    float u = 0.0f;
    float v = 0.0f;

    getFontUV(ch,u,v);

    glBindBuffer(GL_ARRAY_BUFFER,font.vbo);

    // Bottom-left, bottom-right, top-right, top-left
    float bottomLeft[] = {u,v};
    float bottomRight[] = {u+tileWidth,v};
    float topRight[] = {u+tileWidth, v+tileHeight};
    float topLeft[] = {u, v+tileHeight};

    glBufferSubData(GL_ARRAY_BUFFER,2*sizeof(float),2*sizeof(float),bottomLeft);
    glBufferSubData(GL_ARRAY_BUFFER,6*sizeof(float),2*sizeof(float),bottomRight);
    glBufferSubData(GL_ARRAY_BUFFER,10*sizeof(float),2*sizeof(float),topRight);
    glBufferSubData(GL_ARRAY_BUFFER,14*sizeof(float),2*sizeof(float),topLeft);
    
}

void drawText(int& fontShader,Font& font,glm::vec2& position,float& scaleX,float& scaleY,glm::vec3& color,
char* text,float aspectRatio) {
    glUseProgram(fontShader);

    glBindVertexArray(font.vao);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,font.fontAtlas);

    glm::mat4 model = glm::mat4(1.0f);

    // position of the first character of text 
    float startX = position.x;
    float startY = position.y;

    // position of working character of text
    float x = startX;
    float y = startY;
    
    float spacingOffset = 1.5f;

    setUniformFloat(fontShader,"aspectRatio",aspectRatio);
    setUniformVec3(fontShader,"fontColor",color);

    for (int i = 0;i < strlen(text);i++) {
        char& ch = text[i];

        model = glm::mat4(1.0f);
        model = glm::translate(model,glm::vec3(x,y,0));
        model = glm::scale(model,glm::vec3(scaleX,scaleY,1));

        changeFontUV(font,ch);
        
        setUniformMat4(fontShader,"model",model);

        glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);    

        x += spacingOffset * scaleX;

        if (x >= 1.0f) {
            x = startX;
            y += spacingOffset * scaleY;
        }
    }

    
    glUseProgram(0);
    glBindVertexArray(0);
}

void drawText(int& fontShader,Font& font,glm::vec2& position,float& scaleX,float& scaleY,float r,float g,float b,
char* text,float aspectRatio) {
    glm::vec3 color = glm::vec3(r,g,b);
    drawText(fontShader,font,position,scaleX,scaleY,color,text,aspectRatio);
}

void closeFont(Font& font) {

    glDeleteVertexArrays(1,&font.vao);
    glDeleteBuffers(1,&font.vbo);
    glDeleteBuffers(1,&font.ebo);

}

