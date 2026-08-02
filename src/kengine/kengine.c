#include <kengine/kengine.h>
#include <kengine/glfw_callbacks.h>
#include <imgui/imgui_layer.h>

kengine_t kengine;

static void kengine_frame_start();
static void kengine_frame_physics();
static void kengine_parse_mouse_pos();
static void kengine_frame_scene_update();
static void kengine_frame_render();
static void kengine_frame_end();

static double kengine_calc_dt(double *last);
static void kengine_physics_update(float dt);

// LIFECYCLE
void kengine_run() {
    while (kengine_is_running()) {
        TracyCFrameMark;
        TracyCZone(ctx, 1);
        //TODO: TracyCFrameImage
        glfwPollEvents();
        if (glfwWindowShouldClose(context_get_window(&kengine.context)->handle)) {
            kengine.running = false;
            continue;
        }
        kengine_frame_physics();        // Физика
        kengine_frame_start();          // Начало кадра (выбор окна, очистка)
        kengine_parse_mouse_pos();      // Обновляем позицию курсора в мире
        kengine_frame_scene_update();   // Сцена
        kengine_frame_render();         // Рендер
        imgui_test_window();
        kengine_frame_end();            // Конец кадра (свап, ресет ввода)
        TracyCZoneEnd(ctx);
    }
}

void kengine_init(bool vsync_on) {
    glfwSetErrorCallback(error_callback);

    if (!glfwInit())
        exit(EXIT_FAILURE);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPENGL_VER_MAJ);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPENGL_VER_MIN);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    kengine.running = true;

    kengine.vsync_on = vsync_on;

    kengine.gravity = KENGINE_DEFAULT_GRAVITY;
}

void kengine_shutdown() {
    kengine_window_shutdown();
    glfwTerminate();
}

int kengine_is_running() {
    return kengine.running;
}

// PHYSICS
static void kengine_frame_physics() {
    TracyCZone(ctx, 1);

    kscene *s = context_get_scene(&kengine.context);

    if (!s) return;

    float max_time = KENGINE_PHYSICS_DELTA * KENGINE_PHYSICS_ITERATION_LIMIT; // Считаем максимальный долг по времени
    s->physics_accumulator += kengine_calc_dt(&s->physics_time); // Считаем долг по времени физики
    s->physics_accumulator = fminf(s->physics_accumulator, max_time);

    while (s->physics_accumulator > KENGINE_PHYSICS_DELTA) { // Пока есть долг
        kengine_physics_update(KENGINE_PHYSICS_DELTA); // Update физики
        s->physics_accumulator -= KENGINE_PHYSICS_DELTA;

        s->callback_physics(KENGINE_PHYSICS_DELTA);
    }

    TracyCZoneEnd(ctx);
}

static void kengine_physics_update(float dt) {
    kecs *ecs = &context_get_scene(&kengine.context)->ecs;

    dt /= KENGINE_PHYSICS_SUBSTEPS;

    for (int step = 0; step < KENGINE_PHYSICS_SUBSTEPS; ++step) {
        // Применяем силы к объектам
        for (kentity p = 0; p < ecs->physics_count; ++p) {
            kphysics *physics = &ecs->physics[p];

            if (physics->mode == PHYSICS_STATIC) continue;

            kentity entity = ecs->physics_to_entity[p];
            ktransform *transform = entity_get_transform(ecs, entity);
            if (!transform) continue;

            if (step == 0) transform->position_previous = transform->position;

            if (physics->mode == PHYSICS_KINEMATIC) continue;

            // Считаем физические параметры объектов
            if (physics->mass != 0) {
                physics->force.y -= physics->mass * kengine.gravity;
                physics->velocity.x += physics->force.x / physics->mass * dt;
                physics->velocity.y += physics->force.y / physics->mass * dt;
            }

            transform->position.x += physics->velocity.x * dt;
            transform->position.y += physics->velocity.y * dt;

            physics->force = (vec2){ 0.0f, 0.0f };
        }

        // Строим пространственную хеш-сетку
        static kcell_map_bucket cell_map[CELL_MAP_LIMIT] = {};
        cell_map_build(cell_map, ecs);

        // Хеш-таблица пар столкновений для дедупликации
        static kpair_map_bucket collision_pairs[KPAIR_MAP_LIMIT];
        for (int i = 0; i < KPAIR_MAP_LIMIT; ++i) {
            collision_pairs[i].count = 0;
        }

        // Обнаруживаем и решаем коллизии
        static kcollision collisions[KENGINE_COLLISIONS_LIMIT];
        int collision_count = 0;

        bool limit_reached = false;
        for (uint32_t hash = 0; hash < CELL_MAP_LIMIT && !limit_reached; ++hash) {
            if (cell_map[hash].count == 0) continue;

            for (uint32_t ca = 0; ca + 1 < cell_map[hash].count && !limit_reached; ++ca)
            for (uint32_t cb = ca + 1; cb < cell_map[hash].count && !limit_reached; ++cb) {
                uint32_t ta = cell_map[hash].array[ca];
                uint32_t tb = cell_map[hash].array[cb];

                // Пропускаем уже обработанные пары
                uint32_t hash = kpair_map_get_hash(ta, tb); 
                if (pair_map_bucket_check(&collision_pairs[hash], (kpair) {ta, tb })) continue;
                pair_map_bucket_add(&collision_pairs[hash], (kpair) {ta, tb });

                ktransform *transform_a = &ecs->transform[ta];
                ktransform *transform_b = &ecs->transform[tb];

                kentity entity_a = ecs->transform_to_entity[ta];
                kentity entity_b = ecs->transform_to_entity[tb];

                if (entity_is_static(context_get_scene(&kengine.context), entity_a) && 
                    entity_is_static(context_get_scene(&kengine.context), entity_b)) continue;

                kcollider *collider_a = entity_get_collider(ecs, entity_a);
                kcollider *collider_b = entity_get_collider(ecs, entity_b);
                if (!collider_a || !collider_b) continue;

                if (collision_check(collider_a, collider_b, transform_a->position, transform_b->position)) {
                    collisions[collision_count].a = entity_a;
                    collisions[collision_count].b = entity_b;
                    collisions[collision_count].ecs = ecs;
                    collision_generate(&collisions[collision_count]);
                    collision_count++;
                }

                if (collision_count >= KENGINE_COLLISIONS_LIMIT) { limit_reached = true; }
            }
        }

        // Решаем импульс
        for (int iter = 0; iter < KENGINE_IMPULSE_ITERATIONS; ++iter)
        for (int i = 0; i < collision_count; ++i) {
            collision_solve_impulse(&collisions[i]);
        }
        // Решаем позицию
        for (int i = 0; i < collision_count; ++i) {
            collision_solve_positon(&collisions[i]);
        }
    }
}

// INPUT
bool kengine_key_down(int key) {
    return context_get_input(&kengine.context)->keys[key];
}
bool kengine_key_pressed(int key) {
    return context_get_input(&kengine.context)->keys_pressed[key];
}
bool kengine_mouse_down(int button) {
    return context_get_input(&kengine.context)->mouse_buttons[button];
}
bool kengine_mouse_pressed(int button) {
    return context_get_input(&kengine.context)->mouse_buttons_pressed[button];
}
vec2 kengine_get_cursor() {
    return context_get_scene(&kengine.context)->cursor;
}

// ENTITIES
bool kengine_point_inbound_aabb(kentity entity, vec2 v) {
    kecs *ecs = &context_get_scene(&kengine.context)->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    kcollider *collider = entity_get_collider(ecs, entity);

    return (v.x < transform->position.x + collider->aabb.half_size.x &&\
        v.x > transform->position.x - collider->aabb.half_size.x &&\
        v.y < transform->position.y + collider->aabb.half_size.x &&\
        v.y > transform->position.y - collider->aabb.half_size.x);
}

bool kengine_entities_collide(kentity a, kentity b) {
    kecs *ecs = &context_get_scene(&kengine.context)->ecs;
    kcollider *collider_a = entity_get_collider(ecs, a);
    kcollider *collider_b = entity_get_collider(ecs, b);
    ktransform *transform_a = entity_get_transform(ecs, a);
    ktransform *transform_b = entity_get_transform(ecs, b);

    return collision_check(collider_a, collider_b, 
                           transform_a->position, transform_b->position);
}

// ENTITY API
kentity kengine_entity_create(const char *path) {
    return entity_create(
        context_get_scene(&kengine.context),
        context_get_renderer(&kengine.context),
        path
    );
}
void kengine_entity_delete(kentity e) {
    entity_delete(context_get_scene(&kengine.context), e);
}
void kengine_entity_move(kentity e, vec2 position) {
    entity_move(context_get_scene(&kengine.context), e, position);
}
void kengine_entity_teleport(kentity e, vec2 position) {
    entity_teleport(context_get_scene(&kengine.context), e, position);
}
void kengine_entity_make_circ(kentity e, float r) {
    entity_make_circ(context_get_scene(&kengine.context), e, r);
}
void kengine_entity_make_aabb(kentity e, vec2 size) {
    entity_make_aabb(context_get_scene(&kengine.context), e, size);
}
void kengine_entity_set_collider_circ(kentity e, float radius) {
    entity_set_collider_circ(context_get_scene(&kengine.context), e, radius);
}
void kengine_entity_set_collider_aabb(kentity e, vec2 size) {
    entity_set_collider_aabb(context_get_scene(&kengine.context), e, size);
}
bool kengine_entity_is_static(kentity e) {
    return entity_is_static(context_get_scene(&kengine.context), e);
}
bool kengine_entity_is_kinematic(kentity e) {
    return entity_is_kinematic(context_get_scene(&kengine.context), e);
}
bool kengine_entity_is_dynamic(kentity e) {
    return entity_is_dynamic(context_get_scene(&kengine.context), e);
}
void kengine_entity_make_static(kentity e) {
    entity_make_static(context_get_scene(&kengine.context), e);
}
void kengine_entity_make_kinematic(kentity e) {
    entity_make_kinematic(context_get_scene(&kengine.context), e);
}
void kengine_entity_make_dynamic(kentity e) {
    entity_make_dynamic(context_get_scene(&kengine.context), e);
}
void kengine_entity_set_mass(kentity e, float mass) {
    entity_set_mass(context_get_scene(&kengine.context), e, mass);
}
void kengine_entity_set_velocity(kentity e, vec2 velocity) {
    entity_set_velocity(context_get_scene(&kengine.context), e, velocity);
}
void kengine_entity_set_force(kentity e, vec2 force) {
    entity_set_force(context_get_scene(&kengine.context), e, force);
}
void kengine_entity_set_color(kentity e, kcolor color) {
    entity_set_color(context_get_scene(&kengine.context), e, color);
}
void kengine_entity_set_shader(kentity e,
                        const char *vertex_path,
                        const char *fragment_path)
{
    entity_set_shader(
        context_get_renderer(&kengine.context),
        context_get_scene(&kengine.context),
        e,
        vertex_path,
        fragment_path
    );
}

// CAMERA
kcamera* kengine_get_camera() {
    return &context_get_scene(&kengine.context)->camera;
}

void kengine_move_camera(float x, float y, float z) {
    kscene *s = context_get_scene(&kengine.context);
    s->camera.position = (vec3){x, y, z};
    renderer_update_2Dmatrix(context_get_renderer(&kengine.context), 
                             context_get_scene(&kengine.context));
}

void kengine_resize_camera(float width, float height) {
    kcamera *c = kengine_get_camera();
    kwindow *w = context_get_window(&kengine.context);

    c->size = (vec2){ width, height };
    float ratio = (float)w->width / w->height;
    c->size.x = c->size.y * ratio;
    renderer_update_2Dmatrix(context_get_renderer(&kengine.context), 
                             context_get_scene(&kengine.context));
}

// SCENES
void kengine_scene_change(kscene *scene) {
    kscene *s = context_get_scene(&kengine.context);
    kwindow *w = context_get_window(&kengine.context);

    if (s && scene != s)
        scene_delete(s);
    kengine.context.scene = scene;

    float ratio = (float)w->width / w->height;
    scene->camera.size.x = scene->camera.size.y * ratio;

    renderer_update_2Dmatrix(context_get_renderer(&kengine.context), 
                             context_get_scene(&kengine.context));
}

// RENDER
static void kengine_frame_render() {
    TracyCZone(ctx, 1);

    kscene *s = context_get_scene(&kengine.context);

    if (!s) return;

    float alpha = s->physics_accumulator / KENGINE_PHYSICS_DELTA;

    renderer_frame(
        context_get_renderer(&kengine.context), 
        context_get_scene(&kengine.context),
        alpha
    );

    TracyCZoneEnd(ctx);
}

static void kengine_frame_scene_update() {
    TracyCZone(ctx, 1);

    kscene *s = context_get_scene(&kengine.context);
    kwindow *w = context_get_window(&kengine.context);

    if (!s || !s->callback_frame) return;

    s->update_dt = kengine_calc_dt(&s->update_time);
    s->callback_frame(s->update_dt);

    TracyCZoneEnd(ctx);
}

// WINDOWS
void kengine_window_init(const char *title, int width, int height, 
                                void (*callback_frame)(float dt),
                                void (*callback_physics)(float dt)) {
    if (kengine.context.window) return;

    kengine.context.window = window_create(title, width, height, &kengine.context);
    glfwSwapInterval(kengine.vsync_on ? 1 : 0);

    kengine.context.renderer = renderer_init();
    renderer_resize_framebuffer(
        kengine.context.renderer, 
        kengine.context.window->width, 
        kengine.context.window->height
    );

    kengine.context.input = calloc(1, sizeof(kinput));

    kscene *scene = scene_create(callback_frame, callback_physics);
    kengine_scene_change(scene);

    imgui_init(kengine.context.window->handle);
}

void kengine_window_shutdown() {   
    imgui_shutdown();

    renderer_shutdown(kengine.context.renderer);
    scene_delete(kengine.context.scene);
    window_destroy(kengine.context.window);

    kengine.running = false;
}

// POSTPROCESSING
uint32_t kengine_add_postprocess_pass(const char *vertex_path,
                                 const char *fragment_path,
                                 GLuint *texture_input,
                                 uint8_t texture_input_count,
                                 GLuint *texture_output,
                                 uint8_t texture_output_count)
{
    uint32_t idx = renderer_add_postprocess_pass(
        context_get_renderer(&kengine.context),
        vertex_path,
        fragment_path,
        texture_input,
        texture_input_count,
        texture_output,
        texture_output_count
    );

    renderer_resize_framebuffer(
        context_get_renderer(&kengine.context),
        context_get_window(&kengine.context)->width,
        context_get_window(&kengine.context)->height
    );

    return idx;
}

kindex_shader kengine_entity_get_shader(kentity e) {
    entity_get_shader(
        context_get_renderer(&kengine.context),
        context_get_scene(&kengine.context),
        e
    );
}

void kengine_entity_uniform_create(kentity e, const char *name) {
    kscene *scene = context_get_scene(&kengine.context);
    krender *render = entity_get_render(&scene->ecs, e);
    renderer_uniform_create(
        context_get_renderer(&kengine.context),
        render->shader,
        &render->u_custom,
        name
    );
}

void kengine_entity_uniform_set(kentity e, const char *name, ku_value value) {
    kscene *scene = context_get_scene(&kengine.context);
    krender *render = entity_get_render(&scene->ecs, e);
    renderer_uniform_set(
        &render->u_custom,
        name,
        value
    );
}

kindex_shader kengine_pass_get_shader(kindex_pass p) {
    krenderer *r = context_get_renderer(&kengine.context);

    return r->postprocess_passes[p].shader;
}

void kengine_pass_uniform_create(kindex_pass p, const char *name) {
    krenderer *renderer = context_get_renderer(&kengine.context);
    krender_pass *pass = &renderer->postprocess_passes[p];
    renderer_uniform_create(
        renderer,
        pass->shader,
        &pass->u_custom,
        name
    );
}

void kengine_pass_uniform_set(kindex_pass p, const char *name, ku_value value) {
    krenderer *renderer = context_get_renderer(&kengine.context);
    krender_pass *pass = &renderer->postprocess_passes[p];
    renderer_uniform_set(
        &pass->u_custom,
        name,
        value
    );
}

// HELPERS
static void kengine_parse_mouse_pos() {
    TracyCZone(ctx, 1);
    kwindow *w = context_get_window(&kengine.context);
    kscene *s = context_get_scene(&kengine.context);
    kinput *i = context_get_input(&kengine.context);

    if (!s) return;

    if (w->width == 0 || w->height == 0) 
        return;
    float nx = (i->mouse_x / w->width) * 2 - 1;
    float ny = 1 - (i->mouse_y / w->height) * 2;

    float ratio = (float)w->width / w->height;

    s->cursor.x = s->camera.position.x + nx * (s->camera.size.y * ratio * 0.5);
    s->cursor.y = s->camera.position.y + ny * (s->camera.size.y * 0.5);

    TracyCZoneEnd(ctx);
}

static double kengine_calc_dt(double *last) {
    double now = glfwGetTime();

    if (last == 0) *last = now;

    double dt = (now - *last);
    
    *last = now;
    
    return dt;
}

static void kengine_frame_start() {
    TracyCZone(ctx, 1);

    window_pick(context_get_window(&kengine.context));

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    imgui_begin();

    TracyCZoneEnd(ctx);
}

static void kengine_frame_end() {
    TracyCZone(ctx, 1);

    imgui_end();

    window_swap(context_get_window(&kengine.context));

    context_reset_input(&kengine.context);

    TracyCZoneEnd(ctx);
}