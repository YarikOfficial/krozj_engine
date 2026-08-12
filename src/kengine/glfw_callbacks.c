#include <kengine/glfw_callbacks.h>
#include <kengine/window.h>
#include <kengine/scene.h>
#include <kengine/context.h>
#include <kengine/renderer.h>

#include <stdio.h>

void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

void mouse_pos_callback(GLFWwindow *glfw_w, double xpos, double ypos) {
    kcontext *ctx = glfwGetWindowUserPointer(glfw_w);
    kinput *i = context_get_input(ctx);

    i->mouse_dx_accumulated += xpos - i->mouse_x;
    i->mouse_dy_accumulated += ypos - i->mouse_y;

    i->mouse_x = xpos;
    i->mouse_y = ypos;
}

void mouse_button_callback(GLFWwindow *glfw_w, int button, int action, int mods) {
    // ImGUI перехватывает мышь
    ImGuiIO *io = igGetIO_Nil();

    if (io->WantCaptureMouse)
        return;

    kcontext *ctx = glfwGetWindowUserPointer(glfw_w);
    kinput *i = context_get_input(ctx);

    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return;

    if (action == GLFW_PRESS) {
        i->mouse_buttons[button] = true;
        i->mouse_buttons_pressed[button] = true;
    }
    else if (action == GLFW_RELEASE) {
        i->mouse_buttons[button] = false;
        i->mouse_buttons_released[button] = true;
    }
}

void key_callback(GLFWwindow *glfw_w, int key, int scancode, int action, int mods) {
    kcontext *ctx = glfwGetWindowUserPointer(glfw_w);
    kinput *i = context_get_input(ctx);

    if (key < 0 || key > GLFW_KEY_LAST) return;

    if (action == GLFW_PRESS) {
        i->keys[key] = true;
        i->keys_pressed[key] = true;
    }
    else if (action == GLFW_RELEASE) {
        i->keys[key] = false;
        i->keys_released[key] = true;
    }
}

void focus_callback(GLFWwindow *glfw_w, int focused) {
    kcontext *ctx = glfwGetWindowUserPointer(glfw_w);
    kwindow *w = context_get_window(ctx);

    w->is_active = focused;
}

void size_callback(GLFWwindow *glfw_w, int width, int height) {
    kcontext *ctx = glfwGetWindowUserPointer(glfw_w);
    kwindow *w = context_get_window(ctx);
    kscene *s = context_get_scene(ctx);
    krenderer *r = context_get_renderer(ctx);

    glfwMakeContextCurrent(glfw_w);
    glViewport(0, 0, width, height);
    w->width = width;
    w->height = height;

    float ratio = (float)width / height;
    s->camera.size.x = s->camera.size.y * ratio;

    renderer_update_2Dmatrix(r, s);
    renderer_resize_framebuffer(r, width, height);
}