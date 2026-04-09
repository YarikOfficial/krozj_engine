
#pragma once

#include "core.h"

#define SCENE_SPRITE_LIMIT 256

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
    ksprite* sprites[SCENE_SPRITE_LIMIT];
    int sprite_count;
} kscene;

kscene* scene_create();
void scene_delete(kscene *scene);

ksprite* scene_create_sprite(kscene *scene);
void scene_delete_sprite(kscene *scene, ksprite *object); // При нескольких владельцах объекта сломается

void scene_add_sprite(kscene *scene, ksprite *object);
void scene_remove_sprite(kscene *scene, ksprite *object);