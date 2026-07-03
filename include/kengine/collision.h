#pragma once

#include "core.h"
#include "entity.h"

#define COLLISION_FACTOR 0.95f
#define COLLISION_SLOP 0.01f

typedef struct {
    kecs *ecs;
    kentity a;
    kentity b;
    vec2 normal;
    float penetration;
    float accumulatedImpulse;
} kcollision;

bool check_collide(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b);

void generate_collision(kcollision *collision);

void collision_solve_impulse(kcollision *collision);
void collision_solve_positon(kcollision *collision);
void collider_resolve(kcollision *collision);