#pragma once

typedef struct kwindow kwindow;
typedef struct kscene kscene;
typedef struct krenderer krenderer;
typedef struct ktexture_manager ktexture_manager;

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

typedef struct kcontext {
    kwindow *window;
    kscene *scene;
    krenderer *renderer;
    ktexture_manager *texture_manager;
    kinput *input;
} kcontext;

static inline kwindow* context_get_window(kcontext *ctx) {
    return ctx->window;
}
static inline kscene* context_get_scene(kcontext *ctx) {
    return ctx->scene;
}
static inline krenderer* context_get_renderer(kcontext *ctx) {
    return ctx->renderer;
}
static inline ktexture_manager* context_get_texture_manager(kcontext *ctx) {
    return ctx->texture_manager;
}
static inline kinput* context_get_input(kcontext *ctx) {
    return ctx->input;
}

static inline void context_reset_input(kcontext *ctx) {
    kinput *i = context_get_input(ctx);
    memset(i->keys_pressed, 0, sizeof(i->keys_pressed));
    memset(i->keys_released, 0, sizeof(i->keys_released));
    memset(i->mouse_buttons_pressed, 0, sizeof(i->mouse_buttons_pressed));
    memset(i->mouse_buttons_released, 0, sizeof(i->mouse_buttons_released));
    i->mouse_dx_accumulated = 0;
    i->mouse_dy_accumulated = 0;
}