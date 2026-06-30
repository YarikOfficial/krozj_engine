#pragma once

#include "core.h"

#define ENTITY_DEFAULT_WIDTH 256
#define ENTITY_DEFAULT_HEIGHT 256
#define ENTITY_DEFAULT_CAPACITY 256
#define INVALID_INDEX UINT32_MAX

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
    SPARSE_SET_DECLARE(ktransform, transform)
    SPARSE_SET_DECLARE(kcollider, collider)
    SPARSE_SET_DECLARE(kmaterial, material)
    SPARSE_SET_DECLARE(kphysics, physics)
    SPARSE_SET_DECLARE(krender, render)
} kecs;

#define SPARSE_SET_FUNCS(type, name)\
    static inline int entity_has_##name(kecs *ecs, kentity entity) {\
        return (entity < ecs->entity_capacity) && \
               (ecs->entity_to_##name[entity] != INVALID_INDEX);\
    }\
    static inline type *entity_get_##name(kecs *ecs, kentity entity) {\
        if (!entity_has_##name(ecs, entity)) return NULL;\
        return &ecs->name[ecs->entity_to_##name[entity]];\
    }\
    static inline void entity_set_##name(kecs *ecs, kentity entity, type value) {\
        type *slot = entity_get_##name(ecs, entity);\
        if (slot) *slot = value;\
    }\

SPARSE_SET_FUNCS(ktransform, transform)
SPARSE_SET_FUNCS(kcollider, collider)
SPARSE_SET_FUNCS(kmaterial, material)
SPARSE_SET_FUNCS(kphysics, physics)
SPARSE_SET_FUNCS(krender, render)