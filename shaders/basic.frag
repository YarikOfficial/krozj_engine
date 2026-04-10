#version 330 core

in vec4 vColor;
in vec2 vUV;

uniform sampler2D uTexture;

out vec4 color;

void main() {
    vec4 tex = texture(uTexture, vUV);
    color = tex * vColor;
}