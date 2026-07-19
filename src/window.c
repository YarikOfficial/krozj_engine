#include <kengine/window.h>
#include <kengine/glfw_callbacks.h>
#include <imgui/imgui_layer.h>

kwindow* window_create(const char *title, int width, int height) {
    kwindow *w = calloc(1, sizeof(kwindow));
    w->handle = glfwCreateWindow(width, height, title, NULL, NULL); // Создаем окно

    glfwMakeContextCurrent(w->handle); // Переключаем контекст на окно
    gladLoadGL((GLADloadfunc)glfwGetProcAddress); // Загружаем функции GL

    // Callbacks
    glfwSetWindowUserPointer(w->handle, w); // Даем окну указатель на мой объект окна
    glfwSetCursorPosCallback(w->handle, mouse_pos_callback);
    glfwSetMouseButtonCallback(w->handle, mouse_button_callback);
    glfwSetKeyCallback(w->handle, key_callback);
    glfwSetWindowFocusCallback(w->handle, focus_callback);
    glfwSetWindowSizeCallback(w->handle, size_callback);

    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);

    glfwGetFramebufferSize(w->handle, &w->width, &w->height);
    glViewport(0, 0, w->width, w->height);

    w->renderer = render_init();

    // ImGui
    imgui_init(w->handle);

    return w;
}

void window_reset_input(kwindow *w) {
    memset(w->input.keys_pressed, 0, sizeof(w->input.keys_pressed));
    memset(w->input.keys_released, 0, sizeof(w->input.keys_released));
    memset(w->input.mouse_buttons_pressed, 0, sizeof(w->input.mouse_buttons_pressed));
    memset(w->input.mouse_buttons_released, 0, sizeof(w->input.mouse_buttons_released));
    w->input.mouse_dx_accumulated = 0;
    w->input.mouse_dy_accumulated = 0;
}

void window_swap(kwindow *w) {
    window_pick(w);
    glfwSwapBuffers(w->handle); // Обмениваем буферы кадров
}

void window_pick(kwindow *w) {
    glfwMakeContextCurrent(w->handle);
}

void window_destroy(kwindow *w) {
    if (!w) return;

    glfwDestroyWindow(w->handle);

    free(w->renderer);
    for (int i = 0; i < w->texture_manager.texture_count; ++i)
        free(w->texture_manager.textures[i].path);
    free(w);
}