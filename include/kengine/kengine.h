#pragma once

#include "core.h"
#include "entity.h"
#include "window.h"
#include "render.h"
#include "scene.h"
#include "collision.h"
#include "context.h"

typedef struct kengine_t {
    bool running;
    bool vsync_on;

    kcontext context;

    float gravity;
} kengine_t;

extern kengine_t kengine;

int kengine_is_running();

// Kengine flow
void kengine_init(bool vsync_on);
void kengine_run();
void kengine_shutdown();

// Wind*ws
void kengine_window_init(const char *title, int width, int height, \
                        void (*update)(kcontext *context));
void kengine_window_shutdown();

// Camera
void kengine_move_camera(float x, float y, float z);
void kengine_resize_camera(float width, float height);

// Collision
bool kengine_entities_collide(kentity a, kentity b);
bool kengine_point_inbound_rect(kentity entity, vec2 v);
