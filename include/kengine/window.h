#pragma once

#include "core.h"
#include "render.h"

typedef struct kscene kscene;

typedef struct input_state {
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
} input_state;

typedef struct kwindow {
    int width;
    int height;

    GLFWwindow* handle;

    input_state input;

    bool is_active;

    kscene *scene;
    krenderer *renderer;
    ktexture_manager texture_manager;
} kwindow;

kwindow* window_create(const char *title, int width, int height);

void window_reset_input(kwindow *w);

void window_swap(kwindow *w);

void window_pick(kwindow *w);

void window_destroy(kwindow *w);