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
    kengine_entity_set_color(new, COLOR_YELLOW);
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

        float G = 10000000.0f;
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

void blum_apply() {
    // Postprocessing
    // Brightpass
    GLuint input[1] = {kengine_get_scene_texture()};
    GLuint output[1];
    kengine_add_postprocess_pass(
        "shaders/screen/default.vert",
        "shaders/screen/brightpass.frag",
        input, 1,
        output, 1
    );

    // Blur horizontal
    input[0] = output[0];
    kindex_pass ph = kengine_add_postprocess_pass(
        "shaders/screen/default.vert",
        "shaders/screen/blur.frag",
        input, 1,
        output, 1
    );
    kengine_pass_uniform_create(ph, "uDirection");
    kengine_pass_uniform_create(ph, "uResolution");
    kengine_pass_uniform_set(ph, "uDirection", 
        (ku_value){ .x = 1, .y = 0, .type = U_VALUE_2F });
    kengine_pass_uniform_set(ph, "uResolution", 
        (ku_value){ .x = 640, .y = 480, .type = U_VALUE_2F });

    // Blur horizontal
    input[0] = output[0];
    ph = kengine_add_postprocess_pass(
        "shaders/screen/default.vert",
        "shaders/screen/blur.frag",
        input, 1,
        output, 1
    );
    kengine_pass_uniform_create(ph, "uDirection");
    kengine_pass_uniform_create(ph, "uResolution");
    kengine_pass_uniform_set(ph, "uDirection", 
        (ku_value){ .x = 1, .y = 0, .type = U_VALUE_2F });
    kengine_pass_uniform_set(ph, "uResolution", 
        (ku_value){ .x = 320, .y = 240, .type = U_VALUE_2F });

    // Blur vertical
    input[0] = output[0];
    kindex_pass pv = kengine_add_postprocess_pass(
        "shaders/screen/default.vert",
        "shaders/screen/blur.frag",
        input, 1,
        output, 1
    );
    kengine_pass_uniform_create(pv, "uDirection");
    kengine_pass_uniform_create(pv, "uResolution");
    kengine_pass_uniform_set(pv, "uDirection", 
        (ku_value){ .x = 0, .y = 1, .type = U_VALUE_2F });
    kengine_pass_uniform_set(pv, "uResolution", 
        (ku_value){ .x = 640, .y = 480, .type = U_VALUE_2F });

    // Blur vertical
    input[0] = output[0];
    pv = kengine_add_postprocess_pass(
        "shaders/screen/default.vert",
        "shaders/screen/blur.frag",
        input, 1,
        output, 1
    );
    kengine_pass_uniform_create(pv, "uDirection");
    kengine_pass_uniform_create(pv, "uResolution");
    kengine_pass_uniform_set(pv, "uDirection", 
        (ku_value){ .x = 0, .y = 1, .type = U_VALUE_2F });
    kengine_pass_uniform_set(pv, "uResolution", 
        (ku_value){ .x = 320, .y = 240, .type = U_VALUE_2F });

    // Combine
    input[0] = kengine_get_scene_texture();
    input[1] = output[0];
    kengine_add_postprocess_pass(
        "shaders/screen/default.vert",
        "shaders/screen/combine.frag",
        input, 2,
        output, 1
    );
}

int main() {
    kengine_init(true);
    kengine_window_init("main", 1920, 1080, update, physics_update);

    // scene setup
    kengine_resize_camera(100000, 100000);
    kengine.gravity = 0;

    blum_apply();

    // balls
    int ball_dist = 30000;
    for (int i = 0; i < 48; ++i)
    for (int j = 0; j < 48; ++j) {
        spawn_circ((vec2){ ball_dist * i, ball_dist * j});
    }

    // starting conditions
    int MIN_SPEED = -10000;
    int MAX_SPEED = 10000;
    int MIN_MASS = 10;
    int MAX_MASS = 10000;

    kscene *s = context_get_scene(&kengine.context);
    kecs *ecs = &s->ecs;
    for (int pa = 0; pa + 1 < ecs->physics_count; ++pa) {
        kphysics *physics_a = &ecs->physics[pa];

        float m = MIN_MASS + (float)rand() / RAND_MAX * (MAX_MASS - MIN_MASS);

        physics_a->mass = m;

        kentity entity_a = ecs->physics_to_entity[pa];
        ktransform *transform_a = entity_get_transform(ecs, entity_a);

        kengine_entity_make_circ(entity_a, m * 0.2);

        float rx = MIN_SPEED + (float)rand() / RAND_MAX * (MAX_SPEED - MIN_SPEED);
        float ry = MIN_SPEED + (float)rand() / RAND_MAX * (MAX_SPEED - MIN_SPEED);

        physics_a->velocity = (vec2){ rx, ry };
    }

    // hero
    hero = kengine_entity_create("textures/marble.jpg");
    kengine_entity_teleport(hero, (vec2){0, 1000});
    kengine_entity_make_dynamic(hero);
    kengine_entity_make_aabb(hero, (vec2){15000,15000});
    kengine_entity_set_shader(hero, "shaders/sprite/default.vert", "shaders/sprite/test.frag");
    kengine_entity_set_mass(hero, 5000);

    kengine_run();
    kengine_shutdown();

    return 0;
}