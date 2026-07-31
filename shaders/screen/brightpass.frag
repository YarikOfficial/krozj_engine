#version 330 core

in vec2 vUV;

uniform sampler2D uTexture0;
uniform float uTime;

out vec4 color;

uniform float threshold_lower = 0.3;
uniform float threshold_upper = 0.8;

void main() {
    vec2 uv = vUV;
    vec4 tex = texture(uTexture0, uv);

    float brightness = dot(tex.rgb, vec3(0.2126, 0.7152, 0.0722));

    float factor = smoothstep(
        threshold_lower,
        threshold_upper,
        brightness
    );

    color = vec4(tex.rgb * factor, 1.0);
}