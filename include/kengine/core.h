#pragma once

#define _USE_MATH_DEFINES

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

// В этом файле хранятся все общие объекты, 
// А так же ключевые библиотеки

typedef struct vec2 {
    float x;
    float y;
} vec2;

typedef struct vec3 {
    float x;
    float y;
    float z;
} vec3;

static inline vec2 vec2_add(vec2 a, vec2 b) {
    return (vec2){ a.x + b.x, a.y + b.y};
}
static inline vec2 vec2_sub(vec2 a, vec2 b) {
    return (vec2){ a.x - b.x, a.y - b.y};
}
static inline float vec2_dot(vec2 a, vec2 b) {
    return a.x * b.x + a.y * b.y;
}
static inline vec2 vec2_mul(vec2 a, float b) {
    return (vec2){ a.x * b, a.y * b };
}
static inline vec2 vec2_normalize(vec2 a) {
    float len = sqrt(a.x * a.x + a.y * a.y);
    if (len == 0) return (vec2){0, 0};

    return (vec2){ a.x / len, a.y / len }; 
}
static inline float vec2_module(vec2 a) {
    return sqrt(a.x * a.x + a.y * a.y);
}

static inline vec2 vec3_to_vec2(vec3 from) {
    return (vec2){from.x, from.y};
}


typedef struct {
    float r;
    float g;
    float b;
    float a;
} kcolor;

#define COLOR_WHITE     ((kcolor){1.0f, 1.0f, 1.0f, 1.0f})
#define COLOR_BLACK     ((kcolor){0.0f, 0.0f, 0.0f, 1.0f})
#define COLOR_RED       ((kcolor){1.0f, 0.0f, 0.0f, 1.0f})
#define COLOR_YELLOW    ((kcolor){1.0f, 1.0f, 0.0f, 1.0f})
#define COLOR_GREEN     ((kcolor){0.0f, 1.0f, 0.0f, 1.0f})
#define COLOR_CYAN      ((kcolor){0.0f, 1.0f, 1.0f, 1.0f})
#define COLOR_BLUE      ((kcolor){0.0f, 0.0f, 1.0f, 1.0f})
#define COLOR_VIOLET    ((kcolor){1.0f, 0.0f, 1.0f, 1.0f})

#define COLOR_NONE      ((kcolor){0.0f, 0.0f, 0.0f, 0.0f})