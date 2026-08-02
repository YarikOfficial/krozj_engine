#version 330 core

in vec2 vUV;

uniform sampler2D uTexture0;
uniform float uTime;

out vec4 color;

uniform vec2 uDirection = vec2(1.0, 0.0);
uniform vec2 uResolution = vec2(640.0, 480.0);

void main() {
    // Gaussian Blur
    vec2 texel = 1.0 / uResolution;

    float weights[17] = float[](
        0.002,
        0.006,
        0.015,
        0.031,
        0.055,
        0.083,
        0.107,
        0.122,
        0.132,
        0.122,
        0.107,
        0.083,
        0.055,
        0.031,
        0.015,
        0.006,
        0.002
    );

    vec4 result = vec4(0.0);

    for (int i = -8; i <= 8; i++)
    {
        result += texture(
            uTexture0,
            vUV + uDirection * texel * float(i)
        ) * weights[i + 8];
    }

    color = result;
}