#include <kengine/kengine.h>
#include <kengine/glfw_callbacks.h>

#include <string.h>
#include <stdlib.h>

kengine_t kengine;
kscene null_scene = {};
kwindow null_window = {.scene=&null_scene};

extern void kengine_update(float dt);

static double kengine_calc_dt();
static void kengine_start_frame();
static void kengine_end_frame();
static void kengine_poll_events();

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

    kengine.active_window = &null_window;
}

void kengine_run() {
    while (!kengine_should_close()) {
        float dt = (float)kengine_calc_dt();

        kengine_poll_events();
        kengine_start_frame();
        kengine_update(dt);
        kengine_render();
        kengine_end_frame();
    }
}

void kengine_shutdown() {
    kengine_destroy_all_windows();
    glfwTerminate();
}

int kengine_should_close() {
    return !kengine.running;
}

vec2 kengine_parse_mouse_pos(kscene *scene, kwindow *window) {
    if (window->width == 0 || window->height == 0) 
        return (vec2){0, 0};
    float nx = (window->input.mouse_x / window->width) * 2 - 1;
    float ny = 1 - (window->input.mouse_y / window->height) * 2;

    float ratio = (float)window->width / window->height;

    scene->cursor.x = scene->camera.position.x + nx * (scene->camera.size.y * ratio * 0.5);
    scene->cursor.y = scene->camera.position.y + ny * (scene->camera.size.y * 0.5);
}

// SCENES & RENDER
kscene* kengine_create_scene(kwindow *window) {
    kscene *scene = scene_create();
    kengine_attach_scene_to_window(window, scene);

    return scene;
}

void kengine_attach_scene_to_window(kwindow *window, kscene *scene) {
    if (scene != window->scene)
        scene_delete(window->scene);
    window->scene = scene;

    float ratio = (float)window->width / window->height;
    scene->camera.size.x = scene->camera.size.y * ratio;
}

void kengine_render() {
    for (int i = 0; i < kengine.window_count; ++i) {
        kwindow *kw = kengine.windows[i];
        if (!kw->scene) continue;

        window_pick(kw);
        // Временно инициализируем рендер каждый раз
        krenderer *renderer = render_init(kw->scene);
        render_scene(renderer, kw->scene);
    }
}

// WINDOWS
kwindow* kengine_create_window(const char *title, int width, int height) {
    kwindow *w = window_create(title, width, height);
    glfwSwapInterval(kengine.vsync_on ? 1 : 0);
    w->id = kengine.window_count;
    kengine.windows[kengine.window_count++] = w;

    return w;
}

void kengine_destroy_window(kwindow *w) {
    kengine.windows[w->id] = kengine.windows[kengine.window_count - 1];
    kengine.window_count--;

    window_destroy(w);

    if (kengine.window_count < 1) 
        kengine.running = false;
}

void kengine_destroy_all_windows() {
    while (kengine.window_count > 0)
        kengine_destroy_window(kengine.windows[0]);
}

// STATICS
static double kengine_calc_dt() {
    static double last = 0;

    double now = glfwGetTime();

    if (last == 0) last = now;

    double dt = (now - last);
    
    last = now;
    
    return dt;
}

static void kengine_start_frame() {
    for (int i = 0; i < kengine.window_count; ++i) {
        kwindow *kw = kengine.windows[i];

        window_pick(kw);

        // Неактивные окна отключают vsync. Нужно чтобы спрятанные окна не замедляли
        if (kw == kengine.active_window)
            glfwSwapInterval(kengine.vsync_on ? 1 : 0);
        else
            glfwSwapInterval(0);

        glClear(GL_COLOR_BUFFER_BIT);

        // Проверям окно на активность
        if (kw->is_active)
            kengine.active_window = kw;
        else if (kengine.active_window == kw)
            kengine.active_window = &null_window;
    }
}

static void kengine_end_frame() {
    for (int i = 0; i < kengine.window_count; ++i) {
        kwindow *kw = kengine.windows[i];

        window_swap(kw);

        window_reset_input(kw);
    }
}

static void kengine_poll_events() {
    glfwPollEvents();
    if (kengine.active_window && kengine.active_window->scene)
        kengine_parse_mouse_pos(kengine.active_window->scene, kengine.active_window);
    // Trying to close
    for (int i = 0; i < kengine.window_count; ++i) {
        if (glfwWindowShouldClose(kengine.windows[i]->handle)) {
            kengine_destroy_window(kengine.windows[i]);
            i--;
        }
    }
}