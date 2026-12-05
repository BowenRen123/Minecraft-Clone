#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D tex;
 

void main() {
    float gray = texture(tex,TexCoord).r;
    float alpha = smoothstep(0.02,0.08,abs(gray-0.2122));
    
    if (alpha < 0.05)
        discard;

    FragColor = vec4(vec3(0.248f),alpha);
}