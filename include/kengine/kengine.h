#pragma once

#include "core.h"
#include "window.h"
#include "render.h"
#include "scene.h"

#define WINDOWS_LIMIT 256
#define OPENGL_VER_MAJ 3
#define OPENGL_VER_MIN 3

typedef struct {
    int running;
    kwindow *windows[WINDOWS_LIMIT];
    int window_count;
    kwindow *active_window;
    bool vsync_on;
} kengine_t;

extern kengine_t kengine;

extern void update(float dt);

void kengine_init(bool vsync_on);
void kengine_run();
void kengine_shutdown();

int kengine_should_close();

kwindow* kengine_create_window(const char *title, int width, int height);
void kengine_destroy_window(kwindow *w);
void kengine_destroy_all_windows();