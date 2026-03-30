#pragma once

#include "core.h"

#define WINDOWS_LIMIT 255

typedef struct {
    int running;
    int mouse_x;
    int mouse_y;
    window *windows[WINDOWS_LIMIT];
    int window_count;
} kengine_t;

extern kengine_t kengine;

void kengine_init();
void kengine_shutdown();

window* kengine_create_window(const char *title, int width, int height);
void kengine_destroy_window(window *w);
void kengine_destroy_all_windows();

void kengine_step();

void kengine_frame();
void kengine_poll_events();
int kengine_should_close();