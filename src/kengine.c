#include <kengine/kengine.h>
#include <kengine/glfw_callbacks.h>

kengine_t kengine;

static double kengine_calc_dt();
static void kengine_start_frame(kwindow *w);
static void kengine_end_frame(kwindow *w);
static void kengine_parse_mouse_pos(kwindow *window);
static void kengine_physics_update(kwindow *window, float dt);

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
        glfwPollEvents();

        for (int i = 0; i < kengine.window_count; ++i) {
            kwindow *w = kengine.windows[i];
            if (glfwWindowShouldClose(w->handle)) {
                kengine_destroy_window(w);
                continue;
            }
            if (w->scene) kengine_parse_mouse_pos(w);
            if (w->scene) kengine_physics_update(w, (float)kengine_calc_dt());
            kengine_start_frame(w);
            if (w->scene) w->scene->update(w, (float)kengine_calc_dt());
            if (w->scene) kengine_render(w);
            kengine_end_frame(w);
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

static void kengine_physics_update(kwindow *window, float dt) {
    for (int i = 0; i < window->scene->entity_count; ++i) {
        kentity *entity = &window->scene->entities[i];

        // Считаем физические параметры объектов
        if (!entity->physics.is_static) {
            entity->physics.force.y -= entity->physics.mass * kengine.gravity;

            if (entity->physics.mass != 0) {
                entity->physics.velocity.x += entity->physics.force.x / entity->physics.mass * dt;
                entity->physics.velocity.y += entity->physics.force.y / entity->physics.mass * dt;
            }

            entity->transform.position.x += entity->physics.velocity.x * dt;
            entity->transform.position.y += entity->physics.velocity.y * dt;

            entity->physics.force = (vec2){ 0.0f, 0.0f };
        }

    }
    // Обнаруживаем и решаем коллизии
    kcollision* collisions[256];
    int collision_count = 0;

    // Находим коллизии
    for (int a = 0; a < window->scene->entity_count - 1; ++a) {
        for (int b = a + 1; b < window->scene->entity_count; ++b) {
            kentity *entity_a = &window->scene->entities[a];
            kentity *entity_b = &window->scene->entities[b];

            if (check_collide(&entity_a->physics.collider, &entity_b->physics.collider, 
                               entity_a->transform.position, entity_b->transform.position)) {
                kcollision *collision = generate_collision(entity_a, entity_b);
                collisions[collision_count++] = collision;
            }
        }
    }
    // Решаем импульс
    for (int iter = 0; iter < 3; ++iter)
    for (int i = 0; i < collision_count; ++i) {
        collision_solve_impulse(collisions[i]);
    }
    // Решаем позицию
    for (int i = 0; i < collision_count; ++i) {
        collision_solve_positon(collisions[i]);
    }

    for (int i = 0; i < collision_count; ++i) {
        free(collisions[i]);
    }
}

// ENTITIES

bool kengine_point_inbound_rect(kentity *entity, vec2 v) {
    return (v.x < entity->transform.position.x + entity->physics.collider.rect.half_size.x &&\
        v.x > entity->transform.position.x - entity->physics.collider.rect.half_size.x &&\
        v.y < entity->transform.position.y + entity->physics.collider.rect.half_size.x &&\
        v.y > entity->transform.position.y - entity->physics.collider.rect.half_size.x);
}

kentity* kengine_create_entity(kwindow *window, const char *path, const char *tag) {
    window_pick(window);
    kentity *entity = scene_create_entity(window->scene, tag);
    entity->render.texture = render_load_texture(&window->texture_manager, path);

    return entity;
}

void kengine_delete_entity(kwindow *window, kentity *entity) {
    scene_delete_entity(window->scene, entity);
}

bool kengine_entities_collide(kentity *a, kentity *b) {
    return check_collide(&a->physics.collider, &b->physics.collider, 
                        a->transform.position, b->transform.position);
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

void kengine_render(kwindow *w) {
    if (!w->scene) return;

    window_pick(w);
    render_entities(w->renderer, &w->texture_manager, w->scene->entities, w->scene->entity_count);
}

// WINDOWS
kwindow* kengine_create_window(const char *title, int width, int height, void (*update)(kwindow *window, float dt)) {
    if (kengine.window_count + 1 >= WINDOWS_LIMIT) return NULL;

    kwindow *w = window_create(title, width, height);
    glfwSwapInterval(kengine.vsync_on ? 1 : 0);
    kengine.windows[kengine.window_count++] = w;

    kscene *scene = scene_create(title, update);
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

// STATICS
static void kengine_parse_mouse_pos(kwindow *window) {
    if (window->width == 0 || window->height == 0) 
        return;
    float nx = (window->input.mouse_x / window->width) * 2 - 1;
    float ny = 1 - (window->input.mouse_y / window->height) * 2;

    float ratio = (float)window->width / window->height;

    window->scene->cursor.x = window->scene->camera.position.x + nx * (window->scene->camera.size.y * ratio * 0.5);
    window->scene->cursor.y = window->scene->camera.position.y + ny * (window->scene->camera.size.y * 0.5);
}

static double kengine_calc_dt() {
    static double last = 0;

    double now = glfwGetTime();

    if (last == 0) last = now;

    double dt = (now - last);
    
    last = now;
    
    return dt;
}

static void kengine_start_frame(kwindow *w) {
    window_pick(w);

    glfwSwapInterval(kengine.vsync_on ? 1 : 0);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

static void kengine_end_frame(kwindow *w) {
    window_swap(w);

    window_reset_input(w);
}