#version 330 core

in vec4 vColor;
in vec2 vUV;

uniform sampler2D uTexture0;
uniform float uTime;

out vec4 color;

void main() {
    color = texture(uTexture0, vUV) * vColor;
}