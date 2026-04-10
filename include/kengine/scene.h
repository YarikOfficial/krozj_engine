#pragma once

#include "core.h"

#define SCENE_SPRITE_LIMIT 256
#define CAMERA_DEFAULT_WIDTH 1920
#define CAMERA_DEFAULT_HEIGHT 1080

typedef struct {

} kcollider;

typedef struct {
    char *tag;
    vec3 position;
    vec2 size;
    float rotation;
    GLuint texture;
    kcollider collider;
    kcolor color;
} ksprite;

typedef struct {
    vec3 position;
    vec2 size;
    float far;
    float near;
} kcamera;

typedef struct {
    char *tag;
    ksprite sprites[SCENE_SPRITE_LIMIT];
    int sprite_count;

    kcamera camera;
    vec3 cursor;
} kscene;

kscene* scene_create(const char *tag);
void scene_delete(kscene *scene);

ksprite* scene_create_sprite(kscene *scene, const char *tag);
void scene_delete_sprite(kscene *scene, ksprite *sprite);

void sprite_set_size(ksprite *sprite, float x, float y);
void sprite_set_position(ksprite *sprite, float x, float y, float z);

bool scene_has_tag(kscene *scene, const char *tag);
bool sprite_has_tag(ksprite *sprite, const char *tag);