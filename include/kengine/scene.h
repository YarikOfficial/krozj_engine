#pragma once

#include "core.h"
#include "entity.h"

typedef struct kcontext kcontext;

typedef struct kcamera {
    vec3 position;
    vec2 size;
    float far;
    float near;
} kcamera;

typedef struct kscene {
    kecs ecs;

    kcamera camera;
    vec2 cursor;

    void (*update)(kcontext *ctx);
    double update_time;
    double update_dt;
    double physics_time;
    double physics_accumulator;
} kscene;

kscene* scene_create(void (*update)(kcontext *ctx));
void scene_delete(kscene *scene);