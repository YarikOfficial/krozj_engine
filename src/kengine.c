#include <kengine/kengine.h>
#include <kengine/window.h>
#include <kengine/glfw_callbacks.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

kengine_t kengine;

extern void kengine_update(float dt);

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
        window *kw = kengine.windows[i];

        window_pick(kw);

        if (kw == kengine.active_window)
            glfwSwapInterval(kengine.vsync_on ? 1 : 0);
        else
            glfwSwapInterval(0);

        glClear(GL_COLOR_BUFFER_BIT);

        if (kw->is_active)
            kengine.active_window = kw;
        else if (kengine.active_window == kw)
            kengine.active_window = NULL;
    }
}

static void kengine_end_frame() {
    for (int i = 0; i < kengine.window_count; ++i) {
        window *kw = kengine.windows[i];

        window_swap(kw);

        memset(kw->input.keys_pressed, 0, sizeof(kw->input.keys_pressed));
        memset(kw->input.keys_released, 0, sizeof(kw->input.keys_released));
    }
}

static void kengine_poll_events() {
    glfwPollEvents();
    // Trying to close
    for (int i = 0; i < kengine.window_count; ++i) {
        if (glfwWindowShouldClose(kengine.windows[i]->handle)) {
            kengine_destroy_window(kengine.windows[i]);
            i--;
        }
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
}

void kengine_run() {
    while (!kengine_should_close()) {
        float dt = (float)kengine_calc_dt();

        kengine_poll_events();
        kengine_start_frame();
        kengine_update(dt);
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

window* kengine_create_window(const char *title, int width, int height) {
    window *w = window_create(title, width, height);
    glfwSwapInterval(kengine.vsync_on ? 1 : 0);
    kengine.windows[kengine.window_count++] = w;

    return w;
}

void kengine_destroy_window(window *w) {
    for (int i = 0; i < kengine.window_count; ++i) {
        if (kengine.windows[i] == w) {
            kengine.windows[i] = kengine.windows[kengine.window_count - 1];
            kengine.window_count--;
            break;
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