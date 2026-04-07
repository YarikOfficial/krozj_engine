#pragma once

#include <stdbool.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef struct {
    float x;
    float y;
} vec2;

typedef struct input_state {
    unsigned char keys[GLFW_KEY_LAST + 1];
    unsigned char keys_pressed[GLFW_KEY_LAST + 1];
    unsigned char keys_released[GLFW_KEY_LAST + 1];

    double mouse_x;
    double mouse_y;

    unsigned char mouse_buttons[GLFW_MOUSE_BUTTON_LAST + 1];
    unsigned char mouse_buttons_pressed[GLFW_MOUSE_BUTTON_LAST + 1];
    unsigned char mouse_buttons_released[GLFW_MOUSE_BUTTON_LAST + 1];
} input_state;

typedef struct {
    GLFWwindow* handle;

    input_state input;

    bool is_active;
} window;