#version 330 core

layout (location = 0) in vec3 aPos;       // posizione del vertice
layout (location = 1) in vec3 aColor;     // colore del vertice
layout (location = 2) in vec2 aTextCoord; // coordinate vertici texture

out vec3 vColor;       // passato al fragment shader
out vec2 textCoord;

void main()
{
    gl_Position = vec4(aPos, 1.0);
    vColor = aColor;
    textCoord = aTextCoord;
}