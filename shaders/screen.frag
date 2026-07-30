#version 330 core

in vec2 vUV;

uniform sampler2D uTexture;
uniform float uTime;

out vec4 color;

void main() {
    vec2 uv = vUV;
    vec4 tex = texture(uTexture, uv);
    // vec3 glow = vec3(0);

    // for(float x=-2; x<=2; x++)
    // for(float y=-2; y<=2; y++)
    // {
    //     glow += texture(
    //         uTexture,
    //         vUV + vec2(x,y)*0.002
    //     ).rgb;
    // }

    // color = vec4(tex.rgb + glow*0.02, 1.0);
    color = tex;
}