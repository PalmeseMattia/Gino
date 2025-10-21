#version 330 core

in vec2 textCoord;
out vec4 FragColor;

uniform sampler2D ourTexture;
uniform float time;

vec3 rainbow(float t) {
    float r = 0.5 + 0.5 * sin(6.2831 * (t + 0.0/3.0));
    float g = 0.5 + 0.5 * sin(6.2831 * (t + 1.0/3.0));
    float b = 0.5 + 0.5 * sin(6.2831 * (t + 2.0/3.0));
    return vec3(r, g, b);
}

void main() {
    float shift = textCoord.x + time * 0.2;
    vec3 color = rainbow(shift);
    FragColor = texture(ourTexture, textCoord) * vec4(color, 1.0);
}
