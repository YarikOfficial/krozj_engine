#pragma once

#include "core.h"

#define ENTITY_DEFAULT_WIDTH 256
#define ENTITY_DEFAULT_HEIGHT 256
#define ENTITY_DEFAULT_CAPACITY 256

typedef enum { COLLIDER_CIRCLE, COLLIDER_RECTANGLE, COLLIDER_COUNT} COLLIDER_TYPE;

typedef struct kcollider {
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
    vec2 velocity;
    vec2 force;
    float mass;
    bool is_static;
} kphysics;

typedef struct krender {
    GLuint texture;
    kcolor color;
} krender;

typedef uint32_t kentity;

#define SPARSE_SET_DECLARE(type, name) \
    type *name;\
    uint32_t *name##_to_entity;\
    uint32_t *entity_to_##name;\
    uint32_t name##_capacity;\
    uint32_t name##_count;

typedef struct kecs {
    uint32_t entity_count;
    uint32_t entity_capacity;

    // components
    SPARSE_SET_DECLARE(ktransform, transform);
    SPARSE_SET_DECLARE(kcollider, collider);
    SPARSE_SET_DECLARE(kmaterial, material);
    SPARSE_SET_DECLARE(kphysics, physics);
    SPARSE_SET_DECLARE(krender, render);
} kecs;
