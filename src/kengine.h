#pragma once

#include "core.h"

#define WINDOWS_LIMIT 255

typedef struct {
    int running;
    int mouse_x;
    int mouse_y;
    int mouse_down;
    window *windows[WINDOWS_LIMIT];
    int window_count;
} kengine_t;

extern kengine_t kengine;

extern void update(float dt);

void kengine_init();
void kengine_run();
void kengine_shutdown();

int kengine_should_close();

void kengine_start_frame();
void kengine_end_frame();
void kengine_poll_events();

window* kengine_create_window(const char *title, int width, int height);
void kengine_destroy_window(window *w);
void kengine_destroy_all_windows();