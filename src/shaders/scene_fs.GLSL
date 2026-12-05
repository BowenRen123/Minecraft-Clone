#version 330 core

out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D tex;
uniform sampler2D crack;

uniform bool showCracks;

uniform float gamma = 2.2;

uniform float darkness = 0.75f;
uniform bool inventoryOpen = false;

uniform bool debug = false;

void main() { 
    vec4 texel = texture(tex, TexCoord);

    if (texel.a == 0) {
        discard;
    }

    vec3 TexRGB = texel.rgb;

    bool isDarkGray = abs(texel.r - texel.b) < 0.01 && texel.r < 0.08;
    bool isOverlayAlpha = texel.a > 0.74 && texel.a < 0.83;

    if (inventoryOpen) {
        vec3 overlayColor = vec3(0.063);
        TexRGB = mix(TexRGB,overlayColor,darkness);
    }

    if (debug) {
        TexRGB = vec3(0.5f,0.0f,0.0f);
    }

    FragColor = vec4(pow(TexRGB,vec3(1.0f/gamma)), texel.a);
}
