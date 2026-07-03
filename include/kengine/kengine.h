#pragma once

#include "core.h"
#include "entity.h"
#include "window.h"
#include "render.h"
#include "scene.h"
#include "collision.h"

#define KENGINE_COLLISIONS_LIMIT 1000000
#define KENGINE_WINDOWS_LIMIT 256
#define KENGINE_SCENES_LIMIT 256

#define OPENGL_VER_MAJ 3
#define OPENGL_VER_MIN 3

#define KENGINE_EPSILON 1e-6f

#define KENGINE_DEFAULT_GRAVITY 980.0f
#define KENGINE_PHYSICS_PER_FRAME 30.0f
#define KENGINE_PHYSICS_DELTA (1.0f / KENGINE_PHYSICS_PER_FRAME)
#define KENGINE_ACCUMULATOR_THRESHOLD KENGINE_EPSILON
#define KENGINE_PHYSICS_ITERATION_LIMIT 1024
#define KENGINE_PHYSICS_SUBSTEPS 8
#define KENGINE_IMPULSE_ITERATIONS 16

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

kentity kengine_create_entity(kwindow *window, const char *path, const char *tag);
void kengine_delete_entity(kwindow *window, kentity entity);
bool kengine_entities_collide(kwindow *window, kentity a, kentity b);
bool kengine_point_inbound_rect(kwindow *window, kentity entity, vec2 v);

void kengine_attach_scene_to_window(kwindow *window, kscene *scene);
void kengine_render(kwindow *w);