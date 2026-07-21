#include <kengine/kengine.h>

kentity hero = INVALID_INDEX;
kentity ground = INVALID_INDEX;
kentity villain = INVALID_INDEX;

void spawn_rect_static(vec2 pos) {
    kentity new = kengine_entity_create("textures/texture.png");
    kengine_entity_teleport(new, pos);
    kengine_entity_make_static(new);
    kengine_entity_set_color(new, COLOR_CYAN);
}

void spawn_rect(vec2 pos) {
    kentity new = kengine_entity_create("textures/texture.png");
    kengine_entity_teleport(new, pos);
    kengine_entity_set_color(new, COLOR_CYAN);
}

void spawn_circ(vec2 pos) {
    kentity new = kengine_entity_create("textures/circle.png");
    kengine_entity_make_circ(new, 128);
    kengine_entity_teleport(new, pos);
    kengine_entity_set_color(new, COLOR_GREEN);
}
void physics_update(float dt) {
    kscene *s = context_get_scene(&kengine.context);
    kecs *ecs = &s->ecs;

    for (int pa = 0; pa + 1 < ecs->physics_count; ++pa)
    for (int pb = pa + 1; pb < ecs->physics_count; ++pb) {
        kphysics *physics_a = &ecs->physics[pa];
        kphysics *physics_b = &ecs->physics[pb];
        if (physics_a->mode == PHYSICS_STATIC &&
            physics_b->mode == PHYSICS_STATIC)
            continue;

        kentity entity_a = ecs->physics_to_entity[pa];
        kentity entity_b = ecs->physics_to_entity[pb];

        ktransform *transform_a = entity_get_transform(ecs, entity_a);
        ktransform *transform_b = entity_get_transform(ecs, entity_b);

        vec2 ab = vec2_sub(transform_b->position, 
                           transform_a->position);
        vec2 dir = vec2_normalize(ab);

        float G = 500000.0f;
        float mm = physics_a->mass * physics_b->mass;
        float R2 = vec2_dot(ab, ab);
        if (R2 < 1.0f)
            continue;

        float F_G = G * mm / R2;

        physics_a->force = vec2_add(physics_a->force, vec2_mul(dir, F_G));
        physics_b->force = vec2_add(physics_b->force, vec2_mul(dir, -F_G));
    }
}

void update(float dt) {
    vec2 cur = kengine_get_cursor();

    kcamera *c = kengine_get_camera();
    vec2 csize = c->size;
    vec3 cpos = c->position;

    if (kengine_mouse_down(GLFW_MOUSE_BUTTON_LEFT)) {
        kengine_entity_move(hero, cur);
    }
    if (kengine_mouse_pressed(GLFW_MOUSE_BUTTON_RIGHT)) {
        kengine_move_camera(cur.x, cur.y, cpos.z);
    }
    if (kengine_key_pressed(GLFW_KEY_EQUAL)) {
        kengine_resize_camera(csize.x - 10000.0, csize.y - 10000.0);
    }
    if (kengine_key_pressed(GLFW_KEY_MINUS)) {
        kengine_resize_camera(csize.x + 10000.0, csize.y + 10000.0);
    }
    if (kengine_key_pressed(GLFW_KEY_C)) {
        spawn_circ(cur);
    }
    if (kengine_key_pressed(GLFW_KEY_R)) {
        spawn_rect_static(cur);
    }
}

int main() {
    kengine_init(true);

    kengine_window_init("main", 640, 480, update, physics_update);

    kengine.gravity = 0;
    kcamera *c = kengine_get_camera();
    c->position = (vec3){ 5000, 10000, 0};
    kengine_resize_camera(50000, 50000);

    // balls
    for (int i = 0; i < 16; ++i)
    for (int j = 0; j < 16; ++j) {
        spawn_circ((vec2){ -1800 + 5000 * i, 1000 + 5000 * j});
    }

    hero = kengine_entity_create("textures/texture.png");
    kengine_entity_teleport(hero, (vec2){0, 1000});
    kengine_entity_make_dynamic(hero);

    // walls
    int width = 50000;
    int height = 30000;
    int border = 1000;

    // ground = kengine_entity_create("textures/texture.png");
    // kengine_entity_teleport(ground, (vec2){0, 0});
    // kengine_entity_make_rect(ground, (vec2){width, border});
    // kengine_entity_set_color(ground, COLOR_BLUE);
    // kengine_entity_make_static(ground);

    // kentity ceiling = kengine_entity_create("textures/texture.png");
    // kengine_entity_teleport(ceiling, (vec2){0, height});
    // kengine_entity_make_rect(ceiling, (vec2){width, border});
    // kengine_entity_set_color(ceiling, COLOR_BLUE);
    // kengine_entity_make_static(ceiling);

    // kentity left_wall = kengine_entity_create("textures/texture.png");
    // kengine_entity_teleport(left_wall, (vec2){-width / 2, height / 2});
    // kengine_entity_make_rect(left_wall, (vec2){border, height});
    // kengine_entity_set_color(left_wall, COLOR_CYAN);
    // kengine_entity_make_static(left_wall);

    // kentity right_wall = kengine_entity_create("textures/texture.png");
    // kengine_entity_teleport(right_wall, (vec2){width / 2, height / 2});
    // kengine_entity_make_rect(right_wall, (vec2){border, height});
    // kengine_entity_set_color(right_wall, COLOR_CYAN);
    // kengine_entity_make_static(right_wall);

    kscene *s = context_get_scene(&kengine.context);
    kecs *ecs = &s->ecs;

    int MIN = -10000;
    int MAX = 10000;

    for (int pa = 0; pa + 1 < ecs->physics_count; ++pa) {
        kphysics *physics_a = &ecs->physics[pa];

        kentity entity_a = ecs->physics_to_entity[pa];
        ktransform *transform_a = entity_get_transform(ecs, entity_a);

        float rx = MIN + (float)rand() / RAND_MAX * (MAX - MIN);
        float ry = MIN + (float)rand() / RAND_MAX * (MAX - MIN);

        physics_a->velocity = (vec2){ rx, ry };
    }

    kengine_run();
    kengine_shutdown();

    return 0;
}