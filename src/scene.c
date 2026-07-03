#include <kengine/scene.h>

kscene* scene_create(const char *tag, void (*update)(kwindow *window, float dt)) {
    kscene *scene = calloc(1, sizeof(kscene));
    scene->camera.size = (vec2){CAMERA_DEFAULT_WIDTH, CAMERA_DEFAULT_HEIGHT};
    scene->camera.far = 1000.0f;
    scene->camera.near = -1000.0f;

    scene->tag = malloc(strlen(tag) + 1);
    strcpy(scene->tag, tag);

    scene->update = update;

    kecs *ecs = &scene->ecs;
    ecs->entity_count = 0;
    ecs->entity_capacity = ENTITY_DEFAULT_CAPACITY;

    ecs->entity_to_collider = malloc(sizeof(uint32_t) * (ecs->entity_capacity));
    ecs->entity_to_material = malloc(sizeof(uint32_t) * (ecs->entity_capacity));
    ecs->entity_to_physics = malloc(sizeof(uint32_t) * (ecs->entity_capacity));
    ecs->entity_to_render = malloc(sizeof(uint32_t) * (ecs->entity_capacity));
    ecs->entity_to_transform = malloc(sizeof(uint32_t) * (ecs->entity_capacity));

    memset(ecs->entity_to_collider, 0xFF, sizeof(uint32_t) * ecs->entity_capacity);
    memset(ecs->entity_to_material, 0xFF, sizeof(uint32_t) * ecs->entity_capacity);
    memset(ecs->entity_to_physics, 0xFF, sizeof(uint32_t) * ecs->entity_capacity);
    memset(ecs->entity_to_render, 0xFF, sizeof(uint32_t) * ecs->entity_capacity);
    memset(ecs->entity_to_transform, 0xFF, sizeof(uint32_t) * ecs->entity_capacity);

    return scene;
}

void scene_delete(kscene *scene) {
    if (!scene) return;

    kecs *ecs = &scene->ecs;

    free(ecs->collider_to_entity);
    free(ecs->material_to_entity);
    free(ecs->physics_to_entity);
    free(ecs->render_to_entity);
    free(ecs->transform_to_entity);

    free(ecs->entity_to_collider);
    free(ecs->entity_to_material);
    free(ecs->entity_to_physics);
    free(ecs->entity_to_render);
    free(ecs->entity_to_transform);

    free(scene->tag);
    free(scene);
}

kentity scene_create_entity(kscene *scene, const char *tag) {
    if (!scene) return INVALID_INDEX;

    kecs *ecs = &scene->ecs;

    // расширяем массивы entity -> component
    if (ecs->entity_count + 1 >= ecs->entity_capacity) {
        uint32_t old_capacity = ecs->entity_capacity;
        uint32_t new_capacity = ecs->entity_capacity * 2;

        ecs->entity_to_collider = realloc(ecs->entity_to_collider, sizeof(uint32_t) * new_capacity);
        ecs->entity_to_material = realloc(ecs->entity_to_material, sizeof(uint32_t) * new_capacity);
        ecs->entity_to_physics = realloc(ecs->entity_to_physics, sizeof(uint32_t) * new_capacity);
        ecs->entity_to_render = realloc(ecs->entity_to_render, sizeof(uint32_t) * new_capacity);
        ecs->entity_to_transform = realloc(ecs->entity_to_transform, sizeof(uint32_t) * new_capacity);

        memset(ecs->entity_to_collider + old_capacity, 0xFF, sizeof(uint32_t) * (new_capacity - old_capacity));
        memset(ecs->entity_to_material + old_capacity, 0xFF, sizeof(uint32_t) * (new_capacity - old_capacity));
        memset(ecs->entity_to_physics + old_capacity, 0xFF, sizeof(uint32_t) * (new_capacity - old_capacity));
        memset(ecs->entity_to_render + old_capacity, 0xFF, sizeof(uint32_t) * (new_capacity - old_capacity));
        memset(ecs->entity_to_transform + old_capacity, 0xFF, sizeof(uint32_t) * (new_capacity - old_capacity));

        ecs->entity_capacity = new_capacity;
    }
    kentity entity = ecs->entity_count++;

    // добавляем стандартные компоненты
    ktransform t = {0};
    t.size = (vec2){ ENTITY_DEFAULT_WIDTH, ENTITY_DEFAULT_HEIGHT };

    krender r = {0};
    r.color = COLOR_WHITE;

    kcollider c = {0};
    c.type = COLLIDER_RECTANGLE;
    c.rect.half_size = (vec2) {
        ENTITY_DEFAULT_WIDTH / 2.0f,
        ENTITY_DEFAULT_HEIGHT / 2.0f
    };

    kmaterial m = {0};
    m.friction = 0.1f;
    m.restitution = 0.1f;

    kphysics p = {0};
    p.mass = 100.0f;

    entity_add_transform(ecs, entity, t);
    entity_add_render(ecs, entity, r);
    entity_add_collider(ecs, entity, c);
    entity_add_material(ecs, entity, m);
    entity_add_physics(ecs, entity, p);

    return entity;
}

void scene_delete_entity(kscene *scene, kentity entity) {
    if (!scene) return;

    kecs *ecs = &scene->ecs;

    if (entity >= ecs->entity_count)
        return;

    entity_remove_transform(ecs, entity);
    entity_remove_collider(ecs, entity);
    entity_remove_material(ecs, entity);
    entity_remove_physics(ecs, entity);
    entity_remove_render(ecs, entity);
}

bool scene_has_tag(kscene *scene, const char *tag) {
    return strcmp(scene->tag, tag) == 0 ? true : false;
}

void entity_make_circ(kwindow *window, kentity entity, float r) {
    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    transform->size.x = r * 2;
    transform->size.y = r * 2;
    entity_set_collider_circ(window, entity, r);
}
void entity_make_rect(kwindow *window, kentity entity, float x, float y) {
    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    transform->size.x = x;
    transform->size.y = y;
    entity_set_collider_rect(window, entity, x, y);
}

void entity_set_collider_circ(kwindow *window, kentity entity, float radius) {
    kecs *ecs = &window->scene->ecs;
    kcollider *collider = entity_get_collider(ecs, entity);
    collider->type = COLLIDER_CIRCLE;
    collider->circle.radius = radius;
}
void entity_set_collider_rect(kwindow *window, kentity entity, float width, float height) {
    kecs *ecs = &window->scene->ecs;
    kcollider *collider = entity_get_collider(ecs, entity);
    collider->type = COLLIDER_RECTANGLE;
    collider->rect.half_size.x = width / 2;
    collider->rect.half_size.y = height / 2;
}

void entity_set_position(kwindow *window, kentity entity, float x, float y, float depth) {
    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    transform->position.x = x;
    transform->position.y = y;
    transform->depth = depth;
}