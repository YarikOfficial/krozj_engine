#version 330 core

in vec4 vColor;
in vec2 vUV;

uniform sampler2D uTexture;
uniform float uTime;

out vec4 color;

void main() {
    color = texture(uTexture, vUV) * vColor;
}