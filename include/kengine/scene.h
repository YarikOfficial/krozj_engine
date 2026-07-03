#pragma once

#include "core.h"
#include "entity.h"
#include "window.h"

#define CAMERA_DEFAULT_WIDTH 1920
#define CAMERA_DEFAULT_HEIGHT 1080

typedef struct kcamera {
    vec3 position;
    vec2 size;
    float far;
    float near;
} kcamera;

typedef struct kscene {
    char *tag;

    kecs ecs;

    kcamera camera;
    vec2 cursor;

    void (*update)(kwindow *window, float dt);
    double update_time;
    double physics_time;
    double physics_accumulator;
} kscene;

kscene* scene_create(const char *tag, void (*update)(kwindow *window, float dt));
void scene_delete(kscene *scene);

kentity scene_create_entity(kscene *scene, const char *tag);
void scene_delete_entity(kscene *scene, kentity entity);

void entity_set_circ_radius(kentity entity, float x, float y);
void entity_set_position(kwindow *window, kentity entity, float x, float y, float z);
void entity_make_circ(kwindow *window, kentity entity, float r);
void entity_make_rect(kwindow *window, kentity entity, float x, float y);
void entity_set_collider_circ(kwindow *window, kentity entity, float radius);
void entity_set_collider_rect(kwindow *window, kentity entity, float width, float height);

bool scene_has_tag(kscene *scene, const char *tag);