#pragma once

#include "core.h"
#include "entity.h"
#include "window.h"
#include "renderer.h"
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
void kengine_window_init(const char *title, int width, int height, 
                                void (*callback_frame)(float dt),
                            void (*callback_physics)(float dt));
void kengine_window_shutdown();

// Camera
kcamera* kengine_get_camera();
void kengine_move_camera(float x, float y, float z);
void kengine_resize_camera(float width, float height);

// Collision
bool kengine_entities_collide(kentity a, kentity b);
bool kengine_point_inbound_aabb(kentity entity, vec2 v);

// Input
bool kengine_key_down(int key);
bool kengine_key_pressed(int key);
bool kengine_mouse_down(int button);
bool kengine_mouse_pressed(int button);
vec2 kengine_get_cursor();

// Entities
kentity kengine_entity_create(const char *path);

void kengine_entity_delete(kentity e);

void kengine_entity_move(kentity e, vec2 position);
void kengine_entity_teleport(kentity e, vec2 position);

void kengine_entity_make_circ(kentity e, float r);
void kengine_entity_make_aabb(kentity e, vec2 size);

void kengine_entity_set_collider_circ(kentity e, float radius);
void kengine_entity_set_collider_aabb(kentity e, vec2 size);

bool kengine_entity_is_static(kentity e);
bool kengine_entity_is_kinematic(kentity e);
bool kengine_entity_is_dynamic(kentity e);

void kengine_entity_make_static(kentity e);
void kengine_entity_make_kinematic(kentity e);
void kengine_entity_make_dynamic(kentity e);
void kengine_entity_set_velocity(kentity e, vec2 velocity);
void kengine_entity_set_force(kentity e, vec2 force);
void kengine_entity_set_mass(kentity e, float mass);

void kengine_entity_set_color(kentity e, kcolor color);
void kengine_entity_set_shader(kentity e,
                        const char *vertex_path,
                        const char *fragment_path);

// Postprocessing
uint32_t kengine_add_postprocess_pass(const char *vertex_path,
                                 const char *fragment_path,
                                 GLuint *texture_input,
                                 uint8_t texture_input_count,
                                 GLuint *texture_output,
                                 uint8_t texture_output_count);

static inline GLuint kengine_get_scene_texture() {
    return context_get_renderer(&kengine.context)->scene_pass.texture_output[0];
}

kindex_shader kengine_entity_get_shader(kentity e);
void kengine_entity_uniform_create(kentity e, const char *name);
void kengine_entity_uniform_set(kentity e, const char *name, ku_value value);

kindex_shader kengine_pass_get_shader(kindex_pass p);
void kengine_pass_uniform_create(kindex_pass p, const char *name);
void kengine_pass_uniform_set(kindex_pass p, const char *name, ku_value value);
