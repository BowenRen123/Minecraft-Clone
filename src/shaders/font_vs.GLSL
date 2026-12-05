#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexPos;

uniform mat4 model;

uniform float aspectRatio;

void main() {
    TexPos = aTexCoord;

    vec4 position = model * vec4(aPos,0.0,1.0);
    position.x /= aspectRatio;

    gl_Position = position;
}
