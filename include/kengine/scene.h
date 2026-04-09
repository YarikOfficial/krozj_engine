
#pragma once

#include "core.h"

#define SCENE_SPRITE_LIMIT 256
#define CAMERA_DEFAULT_WIDTH 1920
#define CAMERA_DEFAULT_HEIGHT 1080

typedef struct {

} ktexture;

typedef struct {

} kcollider;

typedef struct {
    int id;
    vec2 position;
    vec2 size;
    float rotation;
    ktexture texture;
    kcollider collider;
} ksprite;

typedef struct {
    vec2 position;
    vec2 size;
} kcamera;

typedef struct {
    int id;
    ksprite* sprites[SCENE_SPRITE_LIMIT];
    int sprite_count;

    kcamera camera;
    vec2 cursor;
} kscene;

kscene* scene_create();
void scene_delete(kscene *scene);

ksprite* scene_create_sprite(kscene *scene);

void scene_add_sprite(kscene *scene, ksprite *object);
void scene_remove_sprite(kscene *scene, ksprite *object);

void sprite_set_size(ksprite *sprite, float x, float y);
void sprite_set_position(ksprite *sprite, float x, float y);