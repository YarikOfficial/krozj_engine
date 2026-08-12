#pragma once

#include "core.h"
#include "renderer.h"

typedef struct kscene kscene;
typedef struct krenderer krenderer;

typedef enum COLLIDER_TYPE { COLLIDER_CIRCLE, COLLIDER_AABB, COLLIDER_COUNT} COLLIDER_TYPE;

typedef enum PHYSICS_MODE { PHYSICS_DYNAMIC, PHYSICS_KINEMATIC, PHYSICS_STATIC } PHYSICS_MODE;

typedef struct kcollider {
    COLLIDER_TYPE type;
    union {
        struct  {
            vec2 half_size;
        } aabb;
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
    kindex_texture texture;
    kcolor color;

    kindex_shader shader;
    kuniform_manager uniform_manager;
} krender;

typedef kindex kentity;

#define SPARSE_SET_DECLARE(type, name) \
    type *name;\
    uint32_t *name##_to_entity;\
    uint32_t *entity_to_##name;\
    uint32_t name##_capacity;\
    uint32_t name##_count;\

#define SPARSE_SET_FUNCS(type, name)\
    static inline int entity_has_##name(kecs *ecs, kentity e) {\
        return (e < ecs->entity_capacity) && \
               (ecs->entity_to_##name[e] != INVALID_INDEX);\
    }\
    static inline type *entity_get_##name(kecs *ecs, kentity e) {\
        if (!entity_has_##name(ecs, e)) return NULL;\
        return &ecs->name[ecs->entity_to_##name[e]];\
    }\
    static inline void entity_set_##name(kecs *ecs, kentity e, type value) {\
        type *slot = entity_get_##name(ecs, e);\
        if (slot) *slot = value;\
    }\
    static inline void entity_add_##name(kecs *ecs, kentity e, type value) {\
        if (entity_has_##name(ecs, e)) return;\
        if (ecs->name##_count >= ecs->name##_capacity) {\
            ecs->name##_capacity = ecs->name##_capacity ? ecs->name##_capacity * 2 : ENTITY_DEFAULT_CAP; \
            ecs->name = realloc(ecs->name, ecs->name##_capacity * sizeof(type));\
            ecs->name##_to_entity = realloc(ecs->name##_to_entity, ecs->name##_capacity * sizeof(uint32_t)); \
        }\
        ecs->entity_to_##name[e] = ecs->name##_count;\
        ecs->name##_to_entity[ecs->name##_count] = e;\
        ecs->name[ecs->name##_count] = value;\
        ecs->name##_count++;\
    }\
    static inline void entity_remove_##name(kecs *ecs, kentity e) {\
        if (!entity_has_##name(ecs, e)) return;\
        uint32_t com_replace = ecs->name##_count - 1;\
        uint32_t com_remove = ecs->entity_to_##name[e];\
        uint32_t ent_replace = ecs->name##_to_entity[com_replace];\
        ecs->name[com_remove] = ecs->name[com_replace];\
        ecs->name##_to_entity[com_remove] = ent_replace;\
        ecs->entity_to_##name[ent_replace] = com_remove;\
        ecs->entity_to_##name[e] = INVALID_INDEX;\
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

kentity entity_create(kscene *s, krenderer *r, const char *path);
void entity_delete(kscene* s, kentity e);
void entity_move(kscene* s, kentity e, vec2 position, float time);
void entity_teleport(kscene* s, kentity e, vec2 position);
void entity_make_circ(kscene* s, kentity e, float r);
void entity_make_aabb(kscene* s, kentity e, vec2 size);
void entity_set_collider_circ(kscene* s, kentity e, float radius);
void entity_set_collider_aabb(kscene* s, kentity e, vec2 size);

bool entity_is_static(kscene* s, kentity e);
bool entity_is_kinematic(kscene* s, kentity e);
bool entity_is_dynamic(kscene* s, kentity e);
void entity_make_static(kscene* s, kentity e);
void entity_make_kinematic(kscene* s, kentity e);
void entity_make_dynamic(kscene* s, kentity e);
void entity_set_mass(kscene *s, kentity e, float mass);
void entity_set_velocity(kscene *s, kentity e, vec2 velocity);
void entity_set_force(kscene *s, kentity e, vec2 force);

void entity_set_color(kscene* s, kentity e, kcolor color);
void entity_set_shader(krenderer *r,
                       kscene *s, 
                       kentity e,
                       const char *vertex_path,
                       const char *fragment_path);
kindex_shader entity_get_shader(krenderer *r, kscene *s, kentity e);