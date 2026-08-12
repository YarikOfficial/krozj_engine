#pragma once

#include "profiler.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#define CIMGUI_DEFINE_ENUMS_AND_STRUCTS
#include "cimgui.h"
#include "cimgui_impl.h"

#define USE_MATH_DEFINES

#define OPENGL_VER_MAJ 3
#define OPENGL_VER_MIN 3
#define OPENGL_CLEAR_COLOR 0.02f, 0.015f, 0.01f, 1.0f

#define KE_COLLISIONS_LIMIT 1048576

#define KE_EPSILON 1e-6f
#define KE_CONST_g 9.80665f
#define KE_CONST_G 6.67430e-11f
#define KE_CONST_PI 3.1415f

#define KE_PHYSICS_PER_FRAME 30.0f
#define KE_PHYSICS_DELTA (1.0f / KE_PHYSICS_PER_FRAME)
#define KE_ACCUMULATOR_THRESHOLD KE_EPSILON
#define KE_PHYSICS_ITERATION_LIMIT 128
#define KE_PHYSICS_SUBSTEPS 4
#define KE_IMPULSE_ITERATIONS 8

#define RENDERER_TEXTURE_LIMIT 1024
#define RENDERER_SHADER_LIMIT 1024
#define RENDERER_POST_PASS_LIMIT 128
#define RENDERER_POST_PASS_INPUT_LIMIT 4
#define RENDERER_POST_PASS_OUTPUT_LIMIT 4
#define RENDERER_UNIFORM_LIMIT 16
#define RENDERER_UNIFORM_NAME_LIMIT 32

#define CAMERA_DEFAULT_WIDTH 64
#define CAMERA_DEFAULT_HEIGHT 64

#define ENTITY_DEFAULT_WIDTH 1
#define ENTITY_DEFAULT_HEIGHT 1
#define ENTITY_DEFAULT_CAP 256
#define INVALID_INDEX UINT32_MAX

#define COLLISION_FACTOR 0.95f
#define COLLISION_SLOP 0.01f

#define CELL_MAP_LIMIT 65536
#define CELL_MAP_BUCKET_DEFAULT_CAP 64
#define CELL_SIZE 16

#define KPAIR_MAP_LIMIT 65536
#define KPAIR_MAP_BUCKET_DEFAULT_CAP 64

typedef uint32_t kindex;

// Renderer
typedef kindex kindex_pass;
typedef kindex kindex_shader;
typedef kindex kindex_texture;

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