#pragma once

#include "core.h"

#define WINDOWS_LIMIT 255
#define OPENGL_VER_MAJ 3
#define OPENGL_VER_MIN 3

typedef struct {
    int running;
    window *windows[WINDOWS_LIMIT];
    int window_count;
    window *active_window;
    bool vsync_on;
} kengine_t;

extern kengine_t kengine;

extern void update(float dt);

void kengine_init(bool vsync_on);
void kengine_run();
void kengine_shutdown();

int kengine_should_close();

window* kengine_create_window(const char *title, int width, int height);
void kengine_destroy_window(window *w);
void kengine_destroy_all_windows();