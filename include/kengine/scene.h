#pragma once

#include "core.h"
#include <kengine/entity.h>

typedef struct kwindow kwindow;
typedef struct kecs kecs;

#define CAMERA_DEFAULT_WIDTH 1920
#define CAMERA_DEFAULT_HEIGHT 1080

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

    void (*update)(kwindow *window, float dt);
    double update_time;
    double physics_time;
    double physics_accumulator;
} kscene;

kscene* scene_create(void (*update)(kwindow *window, float dt));
void scene_delete(kscene *scene);