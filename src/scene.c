#include <kengine/scene.h>

#include <stdlib.h>

kscene* scene_create() {
    kscene *scene = calloc(1, sizeof(kscene));
    scene->camera.size = (vec2){CAMERA_DEFAULT_WIDTH, CAMERA_DEFAULT_HEIGHT};

    return scene;
}

void scene_delete(kscene *scene) {
    if (!scene) return;
    for (int i = 0; i < scene->sprite_count; ++i) {
        free(scene->sprites[i]);
    }
    free(scene);
}

ksprite* scene_create_sprite(kscene *scene) {
    ksprite *sprite = calloc(1, sizeof(ksprite));

    if (scene)
        scene_add_sprite(scene, sprite);

    return sprite;
}

void sprite_set_size(ksprite *sprite, float x, float y) {
    sprite->size.x = x;
    sprite->size.y = y;
}
void sprite_set_position(ksprite *sprite, float x, float y) {
    sprite->position.x = x;
    sprite->position.y = y;
}

void scene_delete_sprite(kscene *scene, ksprite *sprite) {
    scene_remove_sprite(scene, sprite);

    free(sprite);
}

void scene_add_sprite(kscene *scene, ksprite *sprite) {
    if (scene->sprite_count < SCENE_SPRITE_LIMIT) {
        sprite->id = scene->sprite_count;
        scene->sprites[scene->sprite_count++] = sprite;
    }
}

void scene_remove_sprite(kscene *scene, ksprite *sprite) {
    for (int i = 0; i < scene->sprite_count; ++i) {
        if (scene->sprites[i]->id == sprite->id) {
            scene->sprites[i] = scene->sprites[scene->sprite_count - 1];
            scene->sprite_count--;
            break;
        }
    }
}
