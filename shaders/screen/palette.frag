#version 330 core

in vec2 vUV;

uniform sampler2D uTexture0;
uniform float uTime;

out vec4 color;

#define PALETTE_SIZE 37

vec3 palette[PALETTE_SIZE] = vec3[](
    // Warm
    vec3(0.008, 0.004, 0.003),
    vec3(0.018, 0.007, 0.005),
    vec3(0.035, 0.012, 0.009),
    vec3(0.055, 0.020, 0.016),
    vec3(0.11,  0.045, 0.038),
    vec3(0.18,  0.065, 0.052),
    vec3(0.27,  0.095, 0.070),
    vec3(0.39,  0.14,  0.095),
    vec3(0.52,  0.21, 0.13),
    vec3(0.64, 0.29, 0.17),
    vec3(0.74, 0.38, 0.21),
    vec3(0.83, 0.48, 0.26),
    vec3(0.89, 0.58, 0.32),
    vec3(0.93, 0.66, 0.39),
    vec3(0.96, 0.73, 0.47),
    vec3(0.98, 0.80, 0.57),
    vec3(1.00, 0.86, 0.67),
    vec3(1.00, 0.92, 0.78),
    vec3(1.00, 0.97, 0.89),

    // Cool
    vec3(0.002, 0.004, 0.012),
    vec3(0.006, 0.012, 0.030),
    vec3(0.012, 0.025, 0.065),
    vec3(0.025, 0.055, 0.13),
    vec3(0.035, 0.10,  0.22),
    vec3(0.05,  0.17,  0.33),
    vec3(0.075, 0.25, 0.44),
    vec3(0.11,  0.34, 0.55),
    vec3(0.16,  0.44, 0.65),
    vec3(0.22, 0.53, 0.74),
    vec3(0.30, 0.62, 0.81),
    vec3(0.39, 0.70, 0.87),
    vec3(0.48, 0.78, 0.91),
    vec3(0.57, 0.84, 0.94),
    vec3(0.66, 0.89, 0.97),
    vec3(0.75, 0.93, 0.98),
    vec3(0.85, 0.97, 1.00),
    vec3(0.94, 0.99, 1.00)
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