#pragma once

typedef struct kwindow kwindow;
typedef struct kscene kscene;
typedef struct krenderer krenderer;
typedef struct ktexture_manager ktexture_manager;

typedef struct kinput kinput;
typedef struct kecs kecs;

typedef struct kcontext {
    kwindow *window;
    kscene *scene;
    krenderer *renderer;
    ktexture_manager *texture_manager;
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