#include <kengine/kengine.h>

typedef struct bloom_t {
    kindex_pass bright;
    kindex_pass hblur[16];
    kindex_pass vblur[16];
    int blur_count;
    kindex_pass combine;
} bloom_t;

bloom_t bloom;

kentity hero = INVALID_INDEX;

float gravity_multiplier = 1.0f;

void spawn_rect_static(vec2 pos) {
    kentity new = ke_entity_create("textures/texture.png");
    ke_entity_teleport(new, pos);
    ke_entity_make_static(new);
    ke_entity_set_color(new, COLOR_CYAN);
}
void spawn_rect(vec2 pos) {
    kentity new = ke_entity_create("textures/texture.png");
    ke_entity_teleport(new, pos);
    ke_entity_set_color(new, COLOR_CYAN);
}
void spawn_circ(vec2 pos) {
    kentity new = ke_entity_create("textures/circle.png");
    ke_entity_make_circ(new, 1);
    ke_entity_teleport(new, pos);
    ke_entity_set_color(new, COLOR_YELLOW);
}
void bloom_update(vec2 resolution, float intensity) {
    // Blur
    for (int i = 0; i < bloom.blur_count; ++i) {
        ke_post_pass_uniform_set(bloom.hblur[i], "uDirection", (ku_value){ .x = 1, .y = 0, .type = U_VALUE_2F });
        ke_post_pass_uniform_set(bloom.hblur[i], "uResolution", (ku_value){ .x = resolution.x / (i + 1), .y = resolution.y / (i + 1), .type = U_VALUE_2F });
        ke_post_pass_uniform_set(bloom.vblur[i], "uDirection", (ku_value){ .x = 0, .y = 1, .type = U_VALUE_2F });
        ke_post_pass_uniform_set(bloom.vblur[i], "uResolution", (ku_value){ .x = resolution.x / (i + 1), .y = resolution.y / (i + 1), .type = U_VALUE_2F });
    }
    // Combine
    ke_post_pass_uniform_set(bloom.combine, "uIntensity", (ku_value){ .x = intensity, .type = U_VALUE_1F });
    // Time
    ke_post_pass_uniform_set(bloom.combine, "uTime", (ku_value){ .x = kengine.context.scene->update_time, .type = U_VALUE_1F });
}
void bloom_init(int blur_count) {
    // Brightpass
    bloom.bright = ke_append_post_pass("shaders/screen/default.vert", "shaders/screen/brightpass.frag");
    // Blur
    bloom.blur_count = blur_count;
    for (int i = 0; i < bloom.blur_count; ++i) {
        bloom.hblur[i] = ke_append_post_pass("shaders/screen/default.vert", "shaders/screen/blur.frag");
        bloom.vblur[i] = ke_append_post_pass("shaders/screen/default.vert", "shaders/screen/blur.frag");
    }
    // Combine
    bloom.combine = ke_add_post_pass(
        "shaders/screen/default.vert",
        "shaders/screen/combine.frag",
        (GLuint[2]){ke_get_scene_texture(), ke_get_post_pass_texture()}, 2,
        (GLuint[1]){0}, 1
    );
    // Update
    bloom_update((vec2){1920, 1080}, 1.0);
}
void imgui_fun_menu(void)
{
    igBegin("Kengine Debug", NULL, 0);

    igText("Set gravity!");

    igSliderFloat("Global gravity", &gravity_multiplier, 0.0f, 100000000000.0f, "%.2f", 0);

    static float hero_mass = 100.0f;
    igSliderFloat("Hero mass", &hero_mass, 0.0f, 1000000.0f, "%.2f", 0);
    ke_entity_set_mass(hero, hero_mass);

    igEnd();
}
void physics_update(float dt) {
    kscene *s = context_get_scene(&kengine.context);
    kecs *ecs = &s->ecs;

    for (uint32_t pa = 0; pa + 1 < ecs->physics_count; ++pa)
    for (uint32_t pb = pa + 1; pb < ecs->physics_count; ++pb) {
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

        float mm = physics_a->mass * physics_b->mass;
        float R2 = vec2_dot(ab, ab);
        if (R2 < 1.0f)
            continue;

        float F_G = KE_CONST_G * mm / R2 * gravity_multiplier;

        physics_a->force = vec2_add(physics_a->force, vec2_mul(dir, F_G));
        physics_b->force = vec2_add(physics_b->force, vec2_mul(dir, -F_G));
    }
}
void update(float dt) {
    vec2 cur = ke_get_cursor();

    imgui_fun_menu();

    static float t = 0;
    t += dt;
    kcamera *c = ke_get_camera();
    vec2 csize = c->size;
    vec3 cpos = c->position;
    float camera_zoom = 0.01;
    float camera_move = 0.003;

    float ratio = csize.y / csize.x;
    vec2 bloom_size = (vec2){640, 640 * ratio};
    bloom_update(bloom_size, 5.0);

    if (ke_mouse_down(GLFW_MOUSE_BUTTON_LEFT)) {
        ke_entity_move(hero, cur, 1.0f);
    }
    if (ke_mouse_pressed(GLFW_MOUSE_BUTTON_RIGHT)) {
        ke_move_camera(cur.x, cur.y, cpos.z);
    }
    if (t >= 0.1) {
        camera_zoom = vec2_module(csize) * camera_zoom;
        camera_move = vec2_module(csize) * camera_move;
        if (ke_key_down(GLFW_KEY_R)) {
            ke_resize_camera(csize.x - camera_zoom, csize.y - camera_zoom);
        }
        if (ke_key_down(GLFW_KEY_W)) {
            ke_resize_camera(csize.x + camera_zoom, csize.y + camera_zoom);
        }
        if (ke_key_down(GLFW_KEY_S)) {
            ke_move_camera(c->position.x - camera_move, c->position.y, c->position.z);
        }
        if (ke_key_down(GLFW_KEY_F)) {
            ke_move_camera(c->position.x + camera_move, c->position.y, c->position.z);
        }
        if (ke_key_down(GLFW_KEY_E)) {
            ke_move_camera(c->position.x, c->position.y + camera_move, c->position.z);
        }                                                   
        if (ke_key_down(GLFW_KEY_D)) {                 
            ke_move_camera(c->position.x, c->position.y - camera_move, c->position.z);
        }
        t = 0.1;
    }

    if (ke_key_pressed(GLFW_KEY_V)) {
        spawn_circ(cur);
    }
    if (ke_key_pressed(GLFW_KEY_T)) {
        spawn_rect_static(cur);
    }
}
int main() {
    ke_init(true);
    ke_window_init("main", 1920, 1080, update, physics_update);

    // scene setup
    ke_resize_camera(500, 500);
    kengine.gravity = 0;

    // shaders
    bloom_init(4);

    ke_append_post_pass(
        "shaders/screen/default.vert", 
        "shaders/screen/palette.frag"
    );

    // balls
    int ball_dist = 30;
    for (int i = 0; i < 32; ++i)
    for (int j = 0; j < 32; ++j) {
        spawn_circ((vec2){ ball_dist * i, ball_dist * j});
    }

    // starting conditions
    int MIN_SPEED = 0;
    int MAX_SPEED = 0;
    int MIN_MASS = 10;
    int MAX_MASS = 1000;

    kscene *s = context_get_scene(&kengine.context);
    kecs *ecs = &s->ecs;
    for (uint32_t pa = 0; pa < ecs->physics_count; ++pa) {
        kphysics *physics_a = &ecs->physics[pa];

        float m = MIN_MASS + (float)rand() / RAND_MAX * (MAX_MASS - MIN_MASS);
        static float density = 100.0;
        float r = sqrt(m / (KE_CONST_PI * density));

        physics_a->mass = m;

        kentity entity_a = ecs->physics_to_entity[pa];

        ke_entity_make_circ(entity_a, r);

        float vx = MIN_SPEED + (float)rand() / RAND_MAX * (MAX_SPEED - MIN_SPEED);
        float vy = MIN_SPEED + (float)rand() / RAND_MAX * (MAX_SPEED - MIN_SPEED);

        physics_a->velocity = (vec2){ vx, vy };
    }

    // hero
    hero = ke_entity_create("textures/marble.jpg");
    ke_entity_teleport(hero, (vec2){0, 10});
    ke_entity_make_aabb(hero, (vec2){50,50});
    ke_entity_set_shader(hero, "shaders/sprite/default.vert", "shaders/sprite/test.frag");
    // ke_entity_set_mass(hero, 100000000000000000);

    ke_run();
    ke_shutdown();

    return 0;
}