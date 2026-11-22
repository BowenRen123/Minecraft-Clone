#version 330 core

out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D tex;
uniform sampler2D crack;

uniform bool showCracks;

float gamma = 2.2;

void main() { 
    vec3 TexRGB = texture(tex,TexCoord).rgb;

    if (showCracks) {

    }

    FragColor = vec4(pow(TexRGB,vec3(1.0f/gamma)),1.0);
}