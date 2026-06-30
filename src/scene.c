#include <kengine/scene.h>

kscene* scene_create(const char *tag, void (*update)(kwindow *window, float dt)) {
    kscene *scene = calloc(1, sizeof(kscene));
    scene->camera.size = (vec2){CAMERA_DEFAULT_WIDTH, CAMERA_DEFAULT_HEIGHT};
    scene->camera.far = 1000.0f;
    scene->camera.near = -1000.0f;

    scene->tag = malloc(strlen(tag) + 1);
    strcpy(scene->tag, tag);

    scene->update = update;

    return scene;
}

void scene_delete(kscene *scene) {
    if (!scene) return;
    free(scene->tag);
    free(scene);
}

kentity* scene_create_entity(kscene *scene, const char *tag) {
    if (!scene) return NULL;
    if (scene->entity_count + 1 >= SCENE_ENTITY_LIMIT) return NULL;

    kentity *entity = &scene->entities[scene->entity_count];
    memset(entity, 0, sizeof(kentity));

    entity->tag = malloc(strlen(tag) + 1);
    strcpy(entity->tag, tag);
    entity->render.color = COLOR_WHITE;

    scene->entity_count++;

    entity_make_rect(entity, ENTITY_DEFAULT_WIDTH, ENTITY_DEFAULT_HEIGHT);
    entity_set_collider_rect(entity, entity->transform.size.x, entity->transform.size.y);

    return entity;
}

void scene_delete_entity(kscene *scene, kentity *entity) {
    for (int i = 0; i < scene->entity_count; ++i) {
        if (&scene->entities[i] == entity) {
            scene->entities[i] = scene->entities[scene->entity_count - 1];
            scene->entity_count--;
            break;
        }
    }
}

bool scene_has_tag(kscene *scene, const char *tag) {
    return strcmp(scene->tag, tag) == 0 ? true : false;
}

bool entity_has_tag(kentity *entity, const char *tag) {
    return strcmp(entity->tag, tag) == 0 ? true : false;
}

void entity_make_circ(kentity *entity, float r) {
    entity->transform.size.x = r * 2;
    entity->transform.size.y = r * 2;
    entity_set_collider_circ(entity, r);
}
void entity_make_rect(kentity *entity, float x, float y) {
    entity->transform.size.x = x;
    entity->transform.size.y = y;
    entity_set_collider_rect(entity, x, y);
}
void entity_set_collider_circ(kentity *entity, float radius) {
    entity->physics.collider.type = COLLIDER_CIRCLE;
    entity->physics.collider.circle.radius = radius;
}
void entity_set_collider_rect(kentity *entity, float width, float height) {
    entity->physics.collider.type = COLLIDER_RECTANGLE;
    entity->physics.collider.rect.half_size.x = width / 2;
    entity->physics.collider.rect.half_size.y = height / 2;
}
void entity_set_position(kentity *entity, float x, float y, float depth) {
    entity->transform.position.x = x;
    entity->transform.position.y = y;
    entity->transform.depth = depth;
}