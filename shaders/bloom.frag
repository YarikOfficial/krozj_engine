#version 330 core

in vec4 vColor;
in vec2 vUV;

uniform sampler2D uTexture;
uniform float uTime;

out vec4 color;

// custom
uniform float br = 1.0;
uniform float bd = 0.05;
uniform float dissolve = 0.2;

float random(vec2 st)
{
    return fract(sin(dot(st, vec2(12.9898, 78.233))) * 43758.5453);
}

void main() {
    vec2 uv = vUV;
    vec4 tex = texture(uTexture, uv);

    vec3 glow = vec3(0);

    for(float x=-2; x<=2; x++)
    for(float y=-2; y<=2; y++)
    {
        glow += texture(
            uTexture,
            vUV + vec2(x,y)*0.002
        ).rgb;
    }

    color = vec4(tex.rgb + glow*0.02, 1.0);
    // dissolve
    vec2 cell = floor(vUV * 100.0);
    float noise = random(cell);
    if (noise < mod(uTime / 5.0, 1))
        discard;

    // vec3 col = vec3(tex);
    // float pulse = (1 + sin(uTime * 2)) / 2;

    // // uv
    // uv.x += sin(uv.y * 20.0 + uTime * 3.0) * 0.02; // waves

    // // pixel
    // vec4 pix = texture(uTexture, vec2(ivec2(uv * 100)) / 100);
    // col = vec3(pix);

    // // color
    // float r = distance(vUV, vec2(0.5, 0.5));
    // col *= clamp(1 - r, 0.5, 1);
    // color = vec4(col, tex.w);

    // // border
    // if (uv.x > 1 - bd || uv.x < bd ||
    //     uv.y > 1 - bd || uv.y < bd)
    //     color = vec4(0, 0, 0, 1);
    // color = tex * vColor;
}