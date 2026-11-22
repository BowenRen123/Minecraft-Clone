#version 330 core

layout (points) in;
layout (line_strip, max_vertices=4) out;

float delta = 0.05f;
uniform float aspect;

void main() {
    // vertical line
    gl_Position = gl_in[0].gl_Position + vec4(0.0f,delta,0.0f,0.0f);
    EmitVertex();
    
    gl_Position = gl_in[0].gl_Position + vec4(0.0f,-delta,0.0f,0.0f);
    EmitVertex();    

    EndPrimitive();

    // horizontal line
    gl_Position = gl_in[0].gl_Position + vec4(delta/aspect,0.0f,0.0f,0.0f);
    EmitVertex();

    gl_Position = gl_in[0].gl_Position + vec4(-delta/aspect,0.0f,0.0f,0.0f);
    EmitVertex();    

    EndPrimitive();

}
