#version 330 core 

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 model = mat4(1.0f);

out vec2 TexPos;

uniform float aspectRatio;

void main() {
    TexPos = aTexCoord;

    vec4 position = model * vec4(aPos,1.0);
    position.x /= aspectRatio;
    
    gl_Position = position;
}
