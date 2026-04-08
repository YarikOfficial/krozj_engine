#pragma once

#include "core.h"

void error_callback(int error, const char* description);

void cursor_pos_callback(GLFWwindow *glfw_w, double xpos, double ypos);

void mouse_button_callback(GLFWwindow* kwindow, int button, int action, int mods);

void key_callback(GLFWwindow* glfw_w, int key, int scancode, int action, int mods);

void focus_callback(GLFWwindow* glfw_w, int focused);

void size_callback(GLFWwindow *glfw_w, int width, int height);