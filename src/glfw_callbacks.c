#include <kengine/glfw_callbacks.h>
#include <kengine/window.h>
#include <kengine/scene.h>

#include <stdio.h>

void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

void mouse_pos_callback(GLFWwindow *glfw_w, double xpos, double ypos) {
    kwindow *w = glfwGetWindowUserPointer(glfw_w);

    w->input.mouse_dx_accumulated += xpos - w->input.mouse_x;
    w->input.mouse_dy_accumulated += ypos - w->input.mouse_y;

    w->input.mouse_x = xpos;
    w->input.mouse_y = ypos;
}

void mouse_button_callback(GLFWwindow *glfw_w, int button, int action, int mods) {
    kwindow *w = glfwGetWindowUserPointer(glfw_w);

    if (!w || button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return;

    if (action == GLFW_PRESS) {
        w->input.mouse_buttons[button] = true;
        w->input.mouse_buttons_pressed[button] = true;
    }
    else if (action == GLFW_RELEASE) {
        w->input.mouse_buttons[button] = false;
        w->input.mouse_buttons_released[button] = true;
    }
}

void key_callback(GLFWwindow *glfw_w, int key, int scancode, int action, int mods) {
    kwindow *w = glfwGetWindowUserPointer(glfw_w);
    if (!w || key < 0 || key > GLFW_KEY_LAST) return;

    if (action == GLFW_PRESS) {
        w->input.keys[key] = true;
        w->input.keys_pressed[key] = true;
    }
    else if (action == GLFW_RELEASE) {
        w->input.keys[key] = false;
        w->input.keys_released[key] = true;
    }
}

void focus_callback(GLFWwindow *glfw_w, int focused) {
    kwindow *w = glfwGetWindowUserPointer(glfw_w);

    w->is_active = focused;
}

void size_callback(GLFWwindow *glfw_w, int width, int height) {
    kwindow *w = glfwGetWindowUserPointer(glfw_w);
    glfwMakeContextCurrent(glfw_w);
    glViewport(0, 0, width, height);
    w->width = width;
    w->height = height;

    float ratio = (float)width / height;
    w->scene->camera.size.x = w->scene->camera.size.y * ratio;

    render_update_2Dmatrix(w->renderer, 
                            w->scene->camera.size, 
                            w->scene->camera.position,
                            w->scene->camera.far,
                            w->scene->camera.near
                        );
}