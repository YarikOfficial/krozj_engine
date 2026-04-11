#include <kengine/scene.h>

#include <stdlib.h>
#include <string.h>

kscene* scene_create(const char *tag) {
    kscene *scene = calloc(1, sizeof(kscene));
    scene->camera.size = (vec2){CAMERA_DEFAULT_WIDTH, CAMERA_DEFAULT_HEIGHT};
    scene->camera.far = 1000.0f;
    scene->camera.near = -1000.0f;

    scene->tag = malloc(strlen(tag) + 1);
    strcpy(scene->tag, tag);

    return scene;
}

void scene_delete(kscene *scene) {
    if (!scene) return;
    free(scene->tag);
    free(scene);
}

ksprite* scene_create_sprite(kscene *scene, const char *tag) {
    if (!scene) return NULL;
    if (scene->sprite_count + 1 >= SCENE_SPRITE_LIMIT) return NULL;

    ksprite *sprite = &scene->sprites[scene->sprite_count];
    memset(sprite, 0, sizeof(ksprite));

    sprite->tag = malloc(strlen(tag) + 1);
    strcpy(sprite->tag, tag);
    sprite->color = COLOR_WHITE;

    scene->sprite_count++;

    sprite_make_rect(sprite, SPRITE_DEFAULT_WIDTH, SPRITE_DEFAULT_HEIGHT);
    sprite_set_collider_rect(sprite, sprite->size.x, sprite->size.y);

    return sprite;
}

void scene_delete_sprite(kscene *scene, ksprite *sprite) {
    for (int i = 0; i < scene->sprite_count; ++i) {
        if (&scene->sprites[i] == sprite) {
            scene->sprites[i] = scene->sprites[scene->sprite_count - 1];
            scene->sprite_count--;
            break;
        }
    }
}

bool scene_has_tag(kscene *scene, const char *tag) {
    return strcmp(scene->tag, tag) == 0 ? true : false;
}

bool sprite_has_tag(ksprite *sprite, const char *tag) {
    return strcmp(sprite->tag, tag) == 0 ? true : false;
}

void sprite_make_circ(ksprite *sprite, float r) {
    sprite->size.x = r * 2;
    sprite->size.y = r * 2;
    sprite_set_collider_circ(sprite, r);
}
void sprite_make_rect(ksprite *sprite, float x, float y) {
    sprite->size.x = x;
    sprite->size.y = y;
    sprite_set_collider_rect(sprite, x / 2, y / 2);
}
void sprite_set_collider_circ(ksprite *sprite, float radius) {
    sprite->collider.type = COLLIDER_CIRCLE;
    sprite->collider.circle.radius = radius;
}
void sprite_set_collider_rect(ksprite *sprite, float width, float height) {
    sprite->collider.type = COLLIDER_RECTANGLE;
    sprite->collider.rect.half_size.x = width / 2;
    sprite->collider.rect.half_size.y = height / 2;
}
void sprite_set_position(ksprite *sprite, float x, float y, float z) {
    sprite->position.x = x;
    sprite->position.y = y;
    sprite->position.z = z;
}