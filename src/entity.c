#include <kengine/entity.h>
#include <kengine/scene.h>
#include <kengine/window.h>

void entity_make_circ(kwindow *window, kentity entity, float r) {
    entity_set_collider_circ(window, entity, r);

    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    if (!transform) return;

    transform->half_size.x = r;
    transform->half_size.y = r;
}
void entity_make_rect(kwindow *window, kentity entity, vec2 size) {
    entity_set_collider_rect(window, entity, size);

    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    if (!transform) return;

    transform->half_size.x = size.x / 2;
    transform->half_size.y = size.y / 2;
}

void entity_set_collider_circ(kwindow *window, kentity entity, float radius) {
    kecs *ecs = &window->scene->ecs;
    kcollider *collider = entity_get_collider(ecs, entity);
    if (!collider) return;

    collider->type = COLLIDER_CIRCLE;
    collider->circle.radius = radius;
}

void entity_set_collider_rect(kwindow *window, kentity entity, vec2 size) {
    kecs *ecs = &window->scene->ecs;
    kcollider *collider = entity_get_collider(ecs, entity);
    if (!collider) return;

    collider->type = COLLIDER_RECTANGLE;
    collider->rect.half_size.x = size.x / 2.0f;
    collider->rect.half_size.y = size.y / 2.0f;
}

void entity_move(kwindow *window, kentity entity, vec2 position) {
    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    if (!transform) return;
    
    kphysics *physics = entity_get_physics(ecs, entity);
    if (!physics || physics->mode == PHYSICS_STATIC) return;

    if (physics->mode == PHYSICS_DYNAMIC)
        physics->velocity = vec2_mul(vec2_sub(position, transform->position), 10.0f);

    float dt = window->scene->update_dt;
    if (!dt) return;
    
    if (physics->mode == PHYSICS_KINEMATIC) {
        physics->velocity = vec2_mul(vec2_sub(position, transform->position), 1 / dt);
        transform->position = position;
    }
}

void entity_teleport(kwindow *window, kentity entity, vec2 position) {
    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    if (!transform) return;

    transform->position_previous = position;
    transform->position = position;
}

kentity entity_create(kwindow *window, const char *path) {
    kecs *ecs = &window->scene->ecs;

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
    t.half_size = (vec2){ ENTITY_DEFAULT_WIDTH / 2.0f, ENTITY_DEFAULT_HEIGHT / 2.0f };

    krender r = {0};
    r.color = COLOR_WHITE;
    if (path) r.texture = render_load_texture(&window->texture_manager, path);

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

void entity_delete(kwindow *window, kentity entity) {
    kecs *ecs = &window->scene->ecs;

    if (entity >= ecs->entity_count)
        return;

    entity_remove_transform(ecs, entity);
    entity_remove_collider(ecs, entity);
    entity_remove_material(ecs, entity);
    entity_remove_physics(ecs, entity);
    entity_remove_render(ecs, entity);
}

bool entity_is_static(kwindow *window, kentity entity) {
    kphysics *physics = entity_get_physics(&window->scene->ecs, entity);
    if (!physics) return false;
    return physics->mode == PHYSICS_STATIC ? true : false;
}

bool entity_is_kinematic(kwindow *window, kentity entity) {
    kphysics *physics = entity_get_physics(&window->scene->ecs, entity);
    if (!physics) return false;
    return physics->mode == PHYSICS_KINEMATIC ? true : false;
}

bool entity_is_dynamic(kwindow *window, kentity entity) {
    kphysics *physics = entity_get_physics(&window->scene->ecs, entity);
    if (!physics) return false;
    return physics->mode == PHYSICS_DYNAMIC ? true : false;
}

void entity_make_static(kwindow *window, kentity entity) {
    kphysics *physics = entity_get_physics(&window->scene->ecs, entity);
    if (!physics) return;
    physics->mode = PHYSICS_STATIC;
}

void entity_make_kinematic(kwindow *window, kentity entity) {
    kphysics *physics = entity_get_physics(&window->scene->ecs, entity);
    if (!physics) return;
    physics->mode = PHYSICS_KINEMATIC;
}

void entity_make_dynamic(kwindow *window, kentity entity) {
    kphysics *physics = entity_get_physics(&window->scene->ecs, entity);
    if (!physics) return;
    physics->mode = PHYSICS_DYNAMIC;
}

void entity_set_color(kwindow *window, kentity entity, kcolor color) {
    krender *render = entity_get_render(&window->scene->ecs, entity);
    if (!render) return;

    render->color = color;
}
