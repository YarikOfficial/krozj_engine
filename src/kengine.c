#include <kengine/kengine.h>
#include <kengine/glfw_callbacks.h>
#include <imgui/imgui_layer.h>

kengine_t kengine;

static void kengine_frame_start(kwindow *w);
static void kengine_frame_physics(kwindow *w);
static void kengine_parse_mouse_pos(kwindow *w);
static void kengine_frame_scene_update(kwindow *w);
static void kengine_frame_render(kwindow *w);
static void kengine_frame_end(kwindow *w);

static double kengine_calc_dt(double *last);
static void kengine_physics_update(kwindow *w, float dt);

// LIFECYCLE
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

void kengine_run() {
    while (!kengine_should_close()) {
        TracyCFrameMark;

        glfwPollEvents();

        for (int i = 0; i < kengine.window_count; ++i) {
            TracyCZone(ctx, 1);
            //TODO: TracyCFrameImage

            kwindow *w = kengine.windows[i];

            if (glfwWindowShouldClose(w->handle)) {
                kengine_destroy_window(w);
                continue;
            }

            // Физика
            kengine_frame_physics(w);

            // Начало кадра (выбор окна, очистка)
            kengine_frame_start(w);

            // Обновляем позицию курсора в мире
            kengine_parse_mouse_pos(w);

            // Сцена
            kengine_frame_scene_update(w);

            // Рендер
            kengine_frame_render(w); 

            imgui_test_window();

            // Конец кадра (свап, ресет ввода)
            kengine_frame_end(w);

            TracyCZoneEnd(ctx);
        }
    }
}

void kengine_shutdown() {
    kengine_destroy_all_windows();
    glfwTerminate();
}

int kengine_should_close() {
    return !kengine.running;
}

// PHYSICS
static void kengine_frame_physics(kwindow *w) {
    TracyCZone(ctx, 1);

    if (!w->scene) return;

    float max_time = KENGINE_PHYSICS_DELTA * KENGINE_PHYSICS_ITERATION_LIMIT; // Считаем максимальный долг по времени
    w->scene->physics_accumulator += kengine_calc_dt(&w->scene->physics_time); // Считаем долг по времени физики
    w->scene->physics_accumulator = fminf(w->scene->physics_accumulator, max_time);

    while (w->scene->physics_accumulator > KENGINE_PHYSICS_DELTA) { // Пока есть долг
        kengine_physics_update(w, KENGINE_PHYSICS_DELTA); // Update физики
        w->scene->physics_accumulator -= KENGINE_PHYSICS_DELTA;
    }

    TracyCZoneEnd(ctx);
}

static void kengine_physics_update(kwindow *window, float dt) {
    kecs *ecs = &window->scene->ecs;

    dt /= KENGINE_PHYSICS_SUBSTEPS;

    for (int step = 0; step < KENGINE_PHYSICS_SUBSTEPS; ++step) {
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
        kcell_map_bucket cell_map[CELL_MAP_LIMIT] = {};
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

                if (entity_is_static(window, entity_a) && entity_is_static(window, entity_b)) continue;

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

// ENTITIES
bool kengine_point_inbound_rect(kwindow *window, kentity entity, vec2 v) {
    kecs *ecs = &window->scene->ecs;
    ktransform *transform = entity_get_transform(ecs, entity);
    kcollider *collider = entity_get_collider(ecs, entity);

    return (v.x < transform->position.x + collider->rect.half_size.x &&\
        v.x > transform->position.x - collider->rect.half_size.x &&\
        v.y < transform->position.y + collider->rect.half_size.x &&\
        v.y > transform->position.y - collider->rect.half_size.x);
}

bool kengine_entities_collide(kwindow *window, kentity a, kentity b) {
    kecs *ecs = &window->scene->ecs;
    kcollider *collider_a = entity_get_collider(ecs, a);
    kcollider *collider_b = entity_get_collider(ecs, b);
    ktransform *transform_a = entity_get_transform(ecs, a);
    ktransform *transform_b = entity_get_transform(ecs, b);

    return collision_check(collider_a, collider_b, 
                        transform_a->position, transform_b->position);
}

// SCENES & RENDER
void kengine_move_camera(kwindow *window, float x, float y, float z) {
    window->scene->camera.position = (vec3){x, y, z};
    render_update_2Dmatrix(window->renderer, 
                            window->scene->camera.size, 
                            window->scene->camera.position,
                            window->scene->camera.far,
                            window->scene->camera.near
                        );
}
void kengine_resize_camera(kwindow *window, float width, float height) {
    kcamera *camera = &window->scene->camera;

    camera->size = (vec2){ width, height };
    float ratio = (float)window->width / window->height;
    camera->size.x = camera->size.y * ratio;
    render_update_2Dmatrix(window->renderer, 
                            camera->size, 
                            camera->position,
                            camera->far,
                            camera->near
                        );
}

void kengine_attach_scene_to_window(kwindow *window, kscene *scene) {
    if (scene != window->scene && window->scene)
        scene_delete(window->scene);
    window->scene = scene;

    float ratio = (float)window->width / window->height;
    scene->camera.size.x = scene->camera.size.y * ratio;

    render_update_2Dmatrix(window->renderer, 
                            window->scene->camera.size, 
                            window->scene->camera.position,
                            window->scene->camera.far,
                            window->scene->camera.near
                        );
}

static void kengine_frame_render(kwindow *w) {
    TracyCZone(ctx, 1);

    if (!w->scene) return;

    float alpha = w->scene->physics_accumulator / KENGINE_PHYSICS_DELTA;

    render_entities(w->renderer, &w->texture_manager, &w->scene->ecs, w->scene->ecs.entity_count, alpha);

    TracyCZoneEnd(ctx);
}

static void kengine_frame_scene_update(kwindow *w) {
    TracyCZone(ctx, 1);

    if (!w->scene || !w->scene->update) return;

    w->scene->update_dt = kengine_calc_dt(&w->scene->update_time);
    w->scene->update(w, (float)w->scene->update_dt);

    TracyCZoneEnd(ctx);
}

// WINDOWS
kwindow* kengine_create_window(const char *title, int width, int height, void (*update)(kwindow *window, float dt)) {
    if (kengine.window_count + 1 >= KENGINE_WINDOWS_LIMIT) return NULL;

    kwindow *w = window_create(title, width, height);
    glfwSwapInterval(kengine.vsync_on ? 1 : 0);
    kengine.windows[kengine.window_count++] = w;

    kscene *scene = scene_create(update);
    kengine_attach_scene_to_window(w, scene);

    return w;
}

void kengine_destroy_window(kwindow *w) {   
    for (int i = 0; i < kengine.window_count; ++i) {
        if (kengine.windows[i] == w) {
            kengine.windows[i] = kengine.windows[kengine.window_count - 1];
            kengine.window_count--;
            i--;
        }
    }

    window_destroy(w);

    if (kengine.window_count < 1) 
        kengine.running = false;
}

void kengine_destroy_all_windows() {
    while (kengine.window_count > 0)
        kengine_destroy_window(kengine.windows[0]);
}

// HELPERS
static void kengine_parse_mouse_pos(kwindow *window) {
    TracyCZone(ctx, 1);

    if (!window->scene) return;

    if (window->width == 0 || window->height == 0) 
        return;
    float nx = (window->input.mouse_x / window->width) * 2 - 1;
    float ny = 1 - (window->input.mouse_y / window->height) * 2;

    float ratio = (float)window->width / window->height;

    window->scene->cursor.x = window->scene->camera.position.x + nx * (window->scene->camera.size.y * ratio * 0.5);
    window->scene->cursor.y = window->scene->camera.position.y + ny * (window->scene->camera.size.y * 0.5);

    TracyCZoneEnd(ctx);
}

static double kengine_calc_dt(double *last) {
    double now = glfwGetTime();

    if (last == 0) *last = now;

    double dt = (now - *last);
    
    *last = now;
    
    return dt;
}

static void kengine_frame_start(kwindow *w) {
    TracyCZone(ctx, 1);

    window_pick(w);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    imgui_begin();

    TracyCZoneEnd(ctx);
}

static void kengine_frame_end(kwindow *w) {
    TracyCZone(ctx, 1);

    imgui_end();

    window_swap(w);

    window_reset_input(w);

    TracyCZoneEnd(ctx);
}