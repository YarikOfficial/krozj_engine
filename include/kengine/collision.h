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

typedef struct kcell_map_bucket {
    uint32_t *array;
    uint32_t count;
    uint32_t capacity;
} kcell_map_bucket;

typedef struct kpair {
    uint32_t a;
    uint32_t b;
} kpair;

typedef struct kpair_map_bucket {
    kpair *array;
    uint32_t count;
    uint32_t capacity;
} kpair_map_bucket;


bool collision_check(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b);

void collision_generate(kcollision *collision);

void collision_solve_impulse(kcollision *collision);
void collision_solve_positon(kcollision *collision);
void collider_resolve(kcollision *collision);

void cell_map_bucket_add(kcell_map_bucket *bucket, uint32_t transform);
void cell_map_build(kcell_map_bucket *cell_map, kecs *ecs);

void pair_map_bucket_add(kpair_map_bucket *bucket, kpair pair);
bool pair_map_bucket_check(kpair_map_bucket *bucket, kpair pair);

static inline uint32_t cell_map_get_hash(int32_t cell_x, int32_t cell_y) {
    return ((uint32_t)((uint32_t)cell_x * 73856093u) ^ (uint32_t)((uint32_t)cell_y * 19349663u)) % CELL_MAP_LIMIT;
}

static inline uint32_t kpair_map_get_hash(int32_t a, int32_t b) {
    return ((uint32_t)((uint32_t)a * 73856093u) ^ (uint32_t)((uint32_t)b * 19349663u)) % KPAIR_MAP_LIMIT;
}