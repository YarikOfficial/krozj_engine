#include "kengine.h"
#include "window.h"

kengine_t kengine;

void kengine_init (void) {
    SDL_Init(SDL_INIT_VIDEO);
    kengine.running = 1;
}

window* kengine_create_window(const char *title, int width, int height) {
    window *w = window_create(title, width, height);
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
}

void kengine_destroy_all_windows() {
    while (kengine.window_count > 0)
        kengine_destroy_window(kengine.windows[0]);
}

void kengine_step() {
    kengine_poll_events();
    kengine_frame();
}

void kengine_frame() {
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
    }
}

int kengine_should_close() {
    return !kengine.running;
}

void kengine_shutdown() {
    kengine_destroy_all_windows();
    SDL_Quit();
}