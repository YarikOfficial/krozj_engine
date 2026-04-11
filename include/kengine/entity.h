#pragma once

#include "core.h"

#define ENTITY_DEFAULT_WIDTH 256
#define ENTITY_DEFAULT_HEIGHT 256

typedef enum { COLLIDER_CIRCLE, COLLIDER_RECTANGLE, COLLIDER_COUNT} COLLIDER_TYPE;

typedef struct {
    COLLIDER_TYPE type;
    union {
        struct  {
            vec2 half_size;
        } rect;
        struct {
            float radius;
        } circle;
    };
} kcollider;

typedef struct ktransform {
    vec2 size;
    vec2 position;
    float depth;
    float rotation;
} ktransform;

typedef struct kmaterial {
    float restitution;
    float friction;
} kmaterial;

typedef struct kphysics {
    kcollider collider;
    kmaterial material;
    vec2 velocity;
    vec2 force;
    float mass;
    bool is_static;
} kphysics;

typedef struct krender {
    GLuint texture;
    kcolor color;
} krender;

typedef struct kentity {
    char *tag;
    ktransform transform;
    kphysics physics;
    krender render;
} kentity;