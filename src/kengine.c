#include "kengine.h"
#include "core.h"
#include "window.h"

kengine_t kengine;

extern void kengine_update(float dt);

float kengine_calc_dt () {
    static Uint64 last = 0;
    if (last == 0) last = SDL_GetPerformanceCounter();
    
    Uint64 now = SDL_GetPerformanceCounter();
    
    float dt = (float)(now - last) / (float)SDL_GetPerformanceFrequency();
    
    last = now;

    return dt;
}

void kengine_init() {
    SDL_Init(SDL_INIT_VIDEO);
    kengine.running = 1;
}

void kengine_run() {
    while (!kengine_should_close()) {
        float dt = kengine_calc_dt();

        kengine_poll_events();
        kengine_start_frame();
        kengine_update(dt);
        kengine_end_frame();
    }
}

void kengine_shutdown() {
    kengine_destroy_all_windows();
    SDL_Quit();
}

int kengine_should_close() {
    return !kengine.running;
}

void kengine_start_frame() {
    for (int i = 0; i < kengine.window_count; ++i) {
        window_pick(kengine.windows[i]);
        glClear(GL_COLOR_BUFFER_BIT);
    }
}
void kengine_end_frame() {
    for (int i = 0; i < kengine.window_count; ++i) {
        window_swap(kengine.windows[i]);
    }
}

void kengine_poll_events() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            kengine.running = 0;
        if (e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            for (int i = 0; i < kengine.window_count; ++i) {
                if (kengine.windows[i]->id == e.window.windowID) {
                    kengine_destroy_window(kengine.windows[i]);
                    break;
                }
            }
        }
        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (e.button.button == SDL_BUTTON_LEFT)
                kengine.mouse_down = 1;
        }

        if (e.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            if (e.button.button == SDL_BUTTON_LEFT)
                kengine.mouse_down = 0;
        }

        if (e.type == SDL_EVENT_MOUSE_MOTION) {
            kengine.mouse_x = e.motion.x;
            kengine.mouse_y = e.motion.y;
        }
    }
}

window* kengine_create_window(const char *title, int width, int height) {

    window *w = window_create(title, width, height);
    kengine.windows[kengine.window_count++] = w;

    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);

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
}

void kengine_destroy_all_windows() {
    while (kengine.window_count > 0)
        kengine_destroy_window(kengine.windows[0]);
}