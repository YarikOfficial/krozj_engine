#pragma once

#include "core.h"

typedef struct kinput {
    unsigned char keys[GLFW_KEY_LAST + 1];
    unsigned char keys_pressed[GLFW_KEY_LAST + 1];
    unsigned char keys_released[GLFW_KEY_LAST + 1];

    double mouse_x;
    double mouse_y;

    double mouse_dx_accumulated;
    double mouse_dy_accumulated;

    unsigned char mouse_buttons[GLFW_MOUSE_BUTTON_LAST + 1];
    unsigned char mouse_buttons_pressed[GLFW_MOUSE_BUTTON_LAST + 1];
    unsigned char mouse_buttons_released[GLFW_MOUSE_BUTTON_LAST + 1];
} kinput;

typedef struct kwindow {
    int width;
    int height;
    GLFWwindow* handle;
    kinput input;
    bool is_active;
} kwindow;

kwindow* window_create(const char *title, int width, int height, void *user_pointer);

void window_reset_input(kwindow *w);

void window_swap(kwindow *w);

void window_pick(kwindow *w);

void window_destroy(kwindow *w);