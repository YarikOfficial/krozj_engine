
#pragma once

#include "core.h"

#define SCENE_OBJECT_LIMIT 256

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
} kobject;

typedef struct {
    kobject* objects[SCENE_OBJECT_LIMIT];
    int object_count;
} kscene;

kscene* scene_create_scene();
void scene_delete_scene(kscene *scene);

kobject* scene_create_object(kscene *scene);
void scene_delete_object(kscene *scene, kobject *object); // При нескольких владельцах объекта сломается

void scene_add_object(kscene *scene, kobject *object);
void scene_remove_object(kscene *scene, kobject *object);