#pragma once

#include "core.h"
#include "entity.h"

typedef struct {
    kentity *a;
    kentity *b;
    vec2 normal;
    float penetration;
    float accumulatedImpulse;
} kcollision;

bool check_collide(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b);

kcollision* generate_collision_circ(kentity *a, kentity *b);

void collider_resolve(kcollision *collision);