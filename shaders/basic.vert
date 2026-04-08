#version 330 core
layout(location = 0) in vec2 pos;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec3 color;

uniform mat4 uProjection;

void main() {
    gl_Position = uProjection * vec4(pos, 0.0, 1.0);
}