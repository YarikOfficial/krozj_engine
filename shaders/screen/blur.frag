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

    float weights[9] = float[](
        0.028,
        0.066,
        0.124,
        0.180,
        0.204,
        0.180,
        0.124,
        0.066,
        0.028
    );

    vec4 result = vec4(0.0);

    for (int i = -4; i <= 4; i++)
    {
        result += texture(
            uTexture0,
            vUV + uDirection * texel * float(i)
        ) * weights[i + 4];
    }

    color = result;
}