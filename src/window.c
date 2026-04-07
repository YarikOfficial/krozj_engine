#include <kengine/window.h>
#include <kengine/glfw_callbacks.h>

#include <stdlib.h>
#include <string.h>

window* window_create(const char *title, int width, int height) {
    window *w = malloc(sizeof(window));
    w->handle = glfwCreateWindow(width, height, title, NULL, NULL); // Создаем окно

    glfwMakeContextCurrent(w->handle); // Переключаем контекст на окно
    gladLoadGL((GLADloadfunc)glfwGetProcAddress); // Загружаем функции GL

    // Callbacks
    glfwSetWindowUserPointer(w->handle, w); // Даем окну указатель на мой объект окна
    glfwSetCursorPosCallback(w->handle, cursor_pos_callback);
    glfwSetMouseButtonCallback(w->handle, mouse_button_callback);
    glfwSetKeyCallback(w->handle, key_callback);
    glfwSetWindowFocusCallback(w->handle, focus_callback);

    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);

    int fbwidth, fbheight;
    glfwGetFramebufferSize(w->handle, &fbwidth, &fbheight);
    glViewport(0, 0, fbwidth, fbheight);

    window_reset_input(w);

    return w;
}

void window_reset_input(window *w) {
    memset(w->input.keys_pressed, 0, sizeof(w->input.keys_pressed));
    memset(w->input.keys_released, 0, sizeof(w->input.keys_released));
    memset(w->input.mouse_buttons_pressed, 0, sizeof(w->input.mouse_buttons_pressed));
    memset(w->input.mouse_buttons_released, 0, sizeof(w->input.mouse_buttons_released));
}

void window_swap(window *w) {
    window_pick(w);
    glfwSwapBuffers(w->handle); // Обмениваем буферы кадров
}

void window_pick(window *w) {
    glfwMakeContextCurrent(w->handle);
}

void window_destroy(window *w) {
    if (!w) return;

    glfwDestroyWindow(w->handle);

    free(w);
}