#include <kengine/scene.h>
#include <kengine/entity.h>

kscene* scene_create(void (*callback_frame)(float dt), 
                     void (*callback_physics)(float dt)) {
    kscene *scene = calloc(1, sizeof(kscene));
    scene->camera.size = (vec2){CAMERA_DEFAULT_WIDTH, CAMERA_DEFAULT_HEIGHT};
    scene->camera.far = 1000.0f;
    scene->camera.near = -1000.0f;

    scene->callback_frame = callback_frame;
    scene->callback_physics = callback_physics;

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

    free(ecs->collider);
    free(ecs->material);
    free(ecs->physics);
    free(ecs->render);
    free(ecs->transform);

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

    free(scene);
}