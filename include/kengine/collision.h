#pragma once

#include "core.h"
#include "entity.h"

typedef struct {
    kecs *ecs;
    kentity a;
    kentity b;
    vec2 normal;
    float penetration;
    float accumulatedImpulse;
} kcollision;

typedef struct kbucket {
    uint32_t *transform_array;
    uint32_t count;
    uint32_t capacity;
} kbucket;

typedef struct kmap {
    kbucket table[COLLISION_MAP_LIMIT];
} kmap;

static inline uint32_t collision_get_hash(int32_t cell_x, int32_t cell_y) {
    return ((uint32_t)(cell_x * 73856093u) ^ (uint32_t)(cell_y * 19349663u)) % COLLISION_MAP_LIMIT;
}

bool collision_check(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b);

void collision_generate(kcollision *collision);

void collision_solve_impulse(kcollision *collision);
void collision_solve_positon(kcollision *collision);
void collider_resolve(kcollision *collision);

void collision_build_cell_map(kecs *ecs, kmap *cell_map);