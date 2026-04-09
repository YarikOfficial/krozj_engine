#include <kengine/scene.h>

#include <stdlib.h>
#include <string.h>

kscene* scene_create(const char *tag) {
    kscene *scene = calloc(1, sizeof(kscene));
    scene->camera.size = (vec2){CAMERA_DEFAULT_WIDTH, CAMERA_DEFAULT_HEIGHT};

    scene->tag = malloc(strlen(tag) + 1);
    strcpy(scene->tag, tag);

    return scene;
}

void scene_delete(kscene *scene) {
    if (!scene) return;
    for (int i = 0; i < scene->sprite_count; ++i) {
        free(scene->sprites[i]);
    }
    free(scene);
}

ksprite* scene_create_sprite(kscene *scene, const char *tag) {
    if (!scene) return NULL;
    if (scene->sprite_count + 1 >= SCENE_SPRITE_LIMIT) return NULL;

    ksprite *sprite = calloc(1, sizeof(ksprite));
    scene->sprites[scene->sprite_count++] = sprite;

    sprite->tag = malloc(strlen(tag) + 1);
    strcpy(sprite->tag, tag);

    return sprite;
}

void scene_delete_sprite(kscene *scene, ksprite *sprite) {
    for (int i = 0; i < scene->sprite_count; ++i) {
        if (scene->sprites[i] == sprite) {
            scene->sprites[i] = scene->sprites[scene->sprite_count - 1];
            scene->sprite_count--;
            break;
        }
    }

    free(sprite);
}

bool scene_has_tag(kscene *scene, const char *tag) {
    return strcmp(scene->tag, tag) == 0 ? true : false;
}

bool sprite_has_tag(ksprite *sprite, const char *tag) {
    return strcmp(sprite->tag, tag) == 0 ? true : false;
}

void sprite_set_size(ksprite *sprite, float x, float y) {
    sprite->size.x = x;
    sprite->size.y = y;
}
void sprite_set_position(ksprite *sprite, float x, float y) {
    sprite->position.x = x;
    sprite->position.y = y;
}