#pragma once

#include "core.h"

typedef struct kscene kscene;
typedef struct kwindow kwindow;

typedef enum COLLIDER_TYPE { COLLIDER_CIRCLE, COLLIDER_RECTANGLE, COLLIDER_COUNT} COLLIDER_TYPE;

typedef enum PHYSICS_MODE { PHYSICS_DYNAMIC, PHYSICS_KINEMATIC, PHYSICS_STATIC } PHYSICS_MODE;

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
    vec2 half_size;
    vec2 position;
    vec2 position_previous;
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
    float dt;
    PHYSICS_MODE mode;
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
    uint32_t name##_count;\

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
    static inline void entity_add_##name(kecs *ecs, kentity entity, type value) {\
        if (entity_has_##name(ecs, entity)) return;\
        if (ecs->name##_count >= ecs->name##_capacity) {\
            ecs->name##_capacity = ecs->name##_capacity ? ecs->name##_capacity * 2 : ENTITY_DEFAULT_CAPACITY; \
            ecs->name = realloc(ecs->name, ecs->name##_capacity * sizeof(type));\
            ecs->name##_to_entity = realloc(ecs->name##_to_entity, ecs->name##_capacity * sizeof(uint32_t)); \
        }\
        ecs->entity_to_##name[entity] = ecs->name##_count;\
        ecs->name##_to_entity[ecs->name##_count] = entity;\
        ecs->name[ecs->name##_count] = value;\
        ecs->name##_count++;\
    }\
    static inline void entity_remove_##name(kecs *ecs, kentity entity) {\
        if (!entity_has_##name(ecs, entity)) return;\
        uint32_t com_replace = ecs->name##_count - 1;\
        uint32_t com_remove = ecs->entity_to_##name[entity];\
        uint32_t ent_replace = ecs->name##_to_entity[com_replace];\
        ecs->name[com_remove] = ecs->name[com_replace];\
        ecs->name##_to_entity[com_remove] = ent_replace;\
        ecs->entity_to_##name[ent_replace] = com_remove;\
        ecs->entity_to_##name[entity] = INVALID_INDEX;\
        ecs->name##_count--;\
    }\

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

SPARSE_SET_FUNCS(ktransform, transform)
SPARSE_SET_FUNCS(kcollider, collider)
SPARSE_SET_FUNCS(kmaterial, material)
SPARSE_SET_FUNCS(kphysics, physics)
SPARSE_SET_FUNCS(krender, render)

kentity entity_create(kwindow *window, const char *path);
void entity_delete(kwindow *window, kentity entity);
void entity_move(kwindow *window, kentity entity, vec2 position);
void entity_teleport(kwindow *window, kentity entity, vec2 position);
void entity_make_circ(kwindow *window, kentity entity, float r);
void entity_make_rect(kwindow *window, kentity entity, vec2 size);
void entity_set_collider_circ(kwindow *window, kentity entity, float radius);
void entity_set_collider_rect(kwindow *window, kentity entity, vec2 size);

bool entity_is_static(kwindow *window, kentity entity);
bool entity_is_kinematic(kwindow *window, kentity entity);
bool entity_is_dynamic(kwindow *window, kentity entity);
void entity_make_static(kwindow *window, kentity entity);
void entity_make_kinematic(kwindow *window, kentity entity);
void entity_make_dynamic(kwindow *window, kentity entity);

void entity_set_color(kwindow *window, kentity entity, kcolor color);