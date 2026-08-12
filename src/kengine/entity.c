#include <kengine/entity.h>
#include <kengine/scene.h>
#include <kengine/window.h>
#include <kengine/renderer.h>

void entity_make_circ(kscene *s, kentity e, float r) {
    entity_set_collider_circ(s, e, r);

    kecs *ecs = &s->ecs;
    ktransform *transform = entity_get_transform(ecs, e);
    if (!transform) return;

    transform->half_size.x = r;
    transform->half_size.y = r;
}
void entity_make_aabb(kscene *s, kentity e, vec2 size) {
    entity_set_collider_aabb(s, e, size);

    kecs *ecs = &s->ecs;
    ktransform *transform = entity_get_transform(ecs, e);
    if (!transform) return;

    transform->half_size.x = size.x / 2;
    transform->half_size.y = size.y / 2;
}

void entity_set_collider_circ(kscene *s, kentity e, float radius) {
    kecs *ecs = &s->ecs;
    kcollider *collider = entity_get_collider(ecs, e);
    if (!collider) return;

    collider->type = COLLIDER_CIRCLE;
    collider->circle.radius = radius;
}

void entity_set_collider_aabb(kscene *s, kentity e, vec2 size) {
    kecs *ecs = &s->ecs;
    kcollider *collider = entity_get_collider(ecs, e);
    if (!collider) return;

    collider->type = COLLIDER_AABB;
    collider->aabb.half_size.x = size.x / 2.0f;
    collider->aabb.half_size.y = size.y / 2.0f;
}

void entity_move(kscene *s, kentity e, vec2 position, float time) {
    kecs *ecs = &s->ecs;
    ktransform *transform = entity_get_transform(ecs, e);
    if (!transform) return;
    
    kphysics *physics = entity_get_physics(ecs, e);
    if (!physics || physics->mode == PHYSICS_STATIC) return;

    if (physics->mode == PHYSICS_DYNAMIC)
        physics->velocity = vec2_mul(vec2_sub(position, transform->position), time);

    float dt = s->update_dt;
    if (!dt) return;
    
    if (physics->mode == PHYSICS_KINEMATIC) {
        physics->velocity = vec2_mul(vec2_sub(position, transform->position), time / dt);
        transform->position = position;
    }
}

void entity_teleport(kscene *s, kentity e, vec2 position) {
    kecs *ecs = &s->ecs;
    ktransform *transform = entity_get_transform(ecs, e);
    if (!transform) return;

    transform->position_previous = position;
    transform->position = position;
}

kentity entity_create(kscene *s, krenderer *rr, const char *path) {
    kecs *ecs = &s->ecs;

    // расширяем массивы e -> component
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
    kentity e = ecs->entity_count++;

    // добавляем стандартные компоненты
    ktransform t = {0};
    t.half_size = (vec2){ ENTITY_DEFAULT_WIDTH / 2.0f, ENTITY_DEFAULT_HEIGHT / 2.0f };

    krender r = {0};
    r.shader = 0; // Стандартный шейдер
    r.color = COLOR_WHITE;
    if (path) r.texture = renderer_load_texture(rr, path);

    kcollider c = {0};
    c.type = COLLIDER_AABB;
    c.aabb.half_size = (vec2) {
        ENTITY_DEFAULT_WIDTH / 2.0f,
        ENTITY_DEFAULT_HEIGHT / 2.0f
    };

    kmaterial m = {0};
    m.friction = 0.1f;
    m.restitution = 0.1f;

    kphysics p = {0};
    p.mass = 100.0f;

    entity_add_transform(ecs, e, t);
    entity_add_render(ecs, e, r);
    entity_add_collider(ecs, e, c);
    entity_add_material(ecs, e, m);
    entity_add_physics(ecs, e, p);

    return e;
}

void entity_delete(kscene *s, kentity e) {
    kecs *ecs = &s->ecs;

    if (e >= ecs->entity_count)
        return;

    entity_remove_transform(ecs, e);
    entity_remove_collider(ecs, e);
    entity_remove_material(ecs, e);
    entity_remove_physics(ecs, e);
    entity_remove_render(ecs, e);
}

bool entity_is_static(kscene *s, kentity e) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return false;
    return physics->mode == PHYSICS_STATIC ? true : false;
}

bool entity_is_kinematic(kscene *s, kentity e) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return false;
    return physics->mode == PHYSICS_KINEMATIC ? true : false;
}

bool entity_is_dynamic(kscene *s, kentity e) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return false;
    return physics->mode == PHYSICS_DYNAMIC ? true : false;
}

void entity_make_static(kscene *s, kentity e) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return;
    physics->mode = PHYSICS_STATIC;
}

void entity_make_kinematic(kscene *s, kentity e) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return;
    physics->mode = PHYSICS_KINEMATIC;
}

void entity_make_dynamic(kscene *s, kentity e) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return;
    physics->mode = PHYSICS_DYNAMIC;
}

void entity_set_mass(kscene *s, kentity e, float mass) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return;
    physics->mass = mass;
}
void entity_set_velocity(kscene *s, kentity e, vec2 velocity) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return;
    physics->velocity = velocity;
}
void entity_set_force(kscene *s, kentity e, vec2 force) {
    kphysics *physics = entity_get_physics(&s->ecs, e);
    if (!physics) return;
    physics->force = force;
}

void entity_set_color(kscene *s, kentity e, kcolor color) {
    krender *r = entity_get_render(&s->ecs, e);
    if (!r) return;

    r->color = color;
}

void entity_set_shader(krenderer *r,
                       kscene *s, 
                       kentity e,
                       const char *vertex_path,
                       const char *fragment_path)
{
    krender *re = entity_get_render(&s->ecs, e);
    re->shader = renderer_load_shader(r, vertex_path, fragment_path);
}

kindex_shader entity_get_shader(krenderer *r, kscene *s, kentity e) {
    return entity_get_render(&s->ecs, e)->shader;
}