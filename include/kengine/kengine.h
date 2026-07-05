#pragma once

#include "core.h"
#include "entity.h"
#include "window.h"
#include "render.h"
#include "scene.h"
#include "collision.h"

typedef struct kengine_t {
    bool running;
    bool vsync_on;
    kwindow* windows[KENGINE_WINDOWS_LIMIT];
    int window_count;

    float gravity;
} kengine_t;

extern kengine_t kengine;

extern void update(float dt);

void kengine_init(bool vsync_on);
void kengine_run();
void kengine_shutdown();

int kengine_should_close();

kwindow* kengine_create_window(const char *title, int width, int height, void (*update)(kwindow *window, float dt));
void kengine_destroy_window(kwindow *w);
void kengine_destroy_all_windows();

void kengine_move_camera(kwindow *window, float x, float y, float z);
void kengine_resize_camera(kwindow *window, float width, float height);

bool kengine_entities_collide(kwindow *window, kentity a, kentity b);
bool kengine_point_inbound_rect(kwindow *window, kentity entity, vec2 v);

void kengine_attach_scene_to_window(kwindow *window, kscene *scene);
void kengine_render(kwindow *w, float alpha);