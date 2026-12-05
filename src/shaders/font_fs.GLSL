#version 330 core

in vec2 TexPos;
out vec4 FragColor;

uniform vec3 fontColor = vec3(1.0);

uniform sampler2D tex;

float gamma = 2.2;


void main() {

    vec4 texel = texture(tex,TexPos);

    if (texel.a == 0) {
        discard;
    }

    vec3 texRGB = texel.rgb * fontColor;

    FragColor = vec4(pow(texRGB,vec3(1.0f/gamma)),texel.a);
}