#pragma once

#include "core.h"
#include "collider.h"

#define SCENE_ENTITY_LIMIT 256
#define CAMERA_DEFAULT_WIDTH 1920
#define CAMERA_DEFAULT_HEIGHT 1080

#define ENTITY_DEFAULT_WIDTH 256
#define ENTITY_DEFAULT_HEIGHT 256

typedef struct {
    vec2 size;
    vec2 position;
    float depth;
    float rotation;
} ktransform;

typedef struct {
    kcollider collider;
    vec2 velocity;
    vec2 force;
    float mass;
    bool is_static;
} kphysics;

typedef struct {
    GLuint texture;
    kcolor color;
} krender;

typedef struct {
    char *tag;
    ktransform transform;
    kphysics physics;
    krender render;
} kentity;

typedef struct {
    vec3 position;
    vec2 size;
    float far;
    float near;
} kcamera;

typedef struct {
    char *tag;
    kentity entities[SCENE_ENTITY_LIMIT];
    int entity_count;

    kcamera camera;
    vec2 cursor;
} kscene;

kscene* scene_create(const char *tag);
void scene_delete(kscene *scene);

kentity* scene_create_entity(kscene *scene, const char *tag);
void scene_delete_entity(kscene *scene, kentity *entity);

void entity_set_circ_radius(kentity *entity, float x, float y);
void entity_set_position(kentity *entity, float x, float y, float z);
void entity_make_circ(kentity *entity, float r);
void entity_make_rect(kentity *entity, float x, float y);
void entity_set_collider_circ(kentity *entity, float radius);
void entity_set_collider_rect(kentity *entity, float width, float height);

bool scene_has_tag(kscene *scene, const char *tag);
bool entity_has_tag(kentity *entity, const char *tag);