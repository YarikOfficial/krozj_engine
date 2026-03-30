#pragma once

#include <stdint.h>

#define OP_SUCCES 1
#define OP_FAILURE 0

typedef struct {
    float x;
    float y;
} vec2;

typedef struct framebuff {
    uint32_t* pixels;
    int width;
    int height;
} framebuff;