#pragma once

#include "core.h"

typedef struct kwindow {
    int width;
    int height;
    GLFWwindow* handle;
    bool is_active;
} kwindow;

kwindow* window_create(const char *title, int width, int height, void *user_pointer);

void window_swap(kwindow *w);

void window_pick(kwindow *w);

void window_destroy(kwindow *w);