#version 330 core

in vec2 vUV;

uniform sampler2D uTexture0;
uniform float uTime;

out vec4 color;

void main() {
    vec2 uv = vUV;
    vec4 tex = texture(uTexture0, uv);
    color = tex;
}