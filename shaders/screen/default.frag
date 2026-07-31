#version 330 core

in vec2 vUV;

uniform sampler2D uTexture;
uniform float uTime;

out vec4 color;

void main() {
    vec2 uv = vUV;
    vec4 tex = texture(uTexture, uv);
    color = tex;
}