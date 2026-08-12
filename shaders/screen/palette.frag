#version 330 core

in vec2 vUV;

uniform sampler2D uTexture0;
uniform float uTime;

out vec4 color;

#define PALETTE_SIZE 32

vec3 palette[PALETTE_SIZE] = vec3[](
    vec3(0.010, 0.006, 0.015),
    vec3(0.025, 0.012, 0.025),
    vec3(0.050, 0.018, 0.018),
    vec3(0.085, 0.025, 0.018),

    vec3(0.15, 0.035, 0.025),
    vec3(0.24, 0.045, 0.025),
    vec3(0.35, 0.060, 0.025),
    vec3(0.47, 0.085, 0.025),

    vec3(0.59, 0.14, 0.035),
    vec3(0.70, 0.22, 0.045),
    vec3(0.79, 0.32, 0.070),
    vec3(0.87, 0.44, 0.12),

    vec3(0.95, 0.56, 0.16),
    vec3(0.98, 0.67, 0.22),
    vec3(1.00, 0.77, 0.32),
    vec3(1.00, 0.86, 0.48),

    vec3(0.075, 0.13, 0.27),
    vec3(0.09,  0.21, 0.40),
    vec3(0.12,  0.32, 0.54),
    vec3(0.17,  0.44, 0.66),

    vec3(0.24, 0.54, 0.74),
    vec3(0.32, 0.64, 0.81),
    vec3(0.42, 0.72, 0.87),
    vec3(0.53, 0.79, 0.91),

    vec3(0.60, 0.74, 0.86),
    vec3(0.70, 0.82, 0.91),
    vec3(0.80, 0.89, 0.95),
    vec3(0.89, 0.94, 0.98),

    vec3(0.94, 0.97, 0.99),
    vec3(0.97, 0.985, 1.00),
    vec3(0.99, 0.995, 1.00),
    vec3(1.00, 1.00, 1.00)
);

void main() {
    vec2 uv = vUV;
    vec4 tex = texture(uTexture0, uv);

    float bestDist = 999.0;
    vec3 bestColor = tex.rgb;

    for (int i = 0; i < PALETTE_SIZE; i++) {
        float dist = distance(tex.rgb, palette[i]);

        if (dist < bestDist) {
            bestDist = dist;
            bestColor = palette[i];
        }
    }

    color = vec4(bestColor, tex.w);
}