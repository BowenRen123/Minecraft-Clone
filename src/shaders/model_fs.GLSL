#version 330 core

in vec2 TexPos;
out vec4 FragColor;

uniform sampler2D tex;

float gamma = 2.2;

void main() {
    
    vec4 texel = texture(tex,TexPos);

    if (texel.a == 0) {
        discard;
    }

    vec3 TexRGB = texel.rgb;

    FragColor = vec4(pow(TexRGB,vec3(1.0f/gamma)),texel.a);
}

