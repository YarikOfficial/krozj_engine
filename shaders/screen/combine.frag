#version 330 core

in vec2 vUV;

uniform sampler2D uTexture0;
uniform sampler2D uTexture1;
uniform float uTime;

out vec4 color;

uniform float intensity = 1.5;

void main() {
    vec3 scene = texture(uTexture0, vUV).rgb;
    vec3 bloom = texture(uTexture1, vUV).rgb;

    color = vec4(scene + bloom * intensity, 1.0);
}