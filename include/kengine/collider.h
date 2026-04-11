#pragma once

#include "core.h"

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

bool check_collide(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b);

void collider_resolve(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b);