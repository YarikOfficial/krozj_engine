#pragma once

#include "core.h"
#include "entity.h"
#include "window.h"
#include "renderer.h"
#include "scene.h"
#include "collision.h"
#include "context.h"

typedef struct ke_t {
    bool running;
    bool vsync_on;

    kcontext context;

    float gravity;
} ke_t;

extern ke_t kengine;

int ke_is_running();

// Kengine flow
void ke_init(bool vsync_on);
void ke_run();
void ke_shutdown();

// Wind*ws
void ke_window_init(const char *title, int width, int height, 
                                void (*callback_frame)(float dt),
                            void (*callback_physics)(float dt));
void ke_window_shutdown();

// Camera
kcamera* ke_get_camera();
void ke_move_camera(float x, float y, float z);
void ke_resize_camera(float width, float height);

// Collision
bool ke_entities_collide(kentity a, kentity b);
bool ke_point_inbound_aabb(kentity entity, vec2 v);

// Input
bool ke_key_down(int key);
bool ke_key_pressed(int key);
bool ke_mouse_down(int button);
bool ke_mouse_pressed(int button);
vec2 ke_get_cursor();

// Entities
kentity ke_entity_create(const char *path);

void ke_entity_delete(kentity e);

void ke_entity_move(kentity e, vec2 position, float time);
void ke_entity_teleport(kentity e, vec2 position);

void ke_entity_make_circ(kentity e, float r);
void ke_entity_make_aabb(kentity e, vec2 size);

void ke_entity_set_collider_circ(kentity e, float radius);
void ke_entity_set_collider_aabb(kentity e, vec2 size);

bool ke_entity_is_static(kentity e);
bool ke_entity_is_kinematic(kentity e);
bool ke_entity_is_dynamic(kentity e);

void ke_entity_make_static(kentity e);
void ke_entity_make_kinematic(kentity e);
void ke_entity_make_dynamic(kentity e);
void ke_entity_set_velocity(kentity e, vec2 velocity);
void ke_entity_set_force(kentity e, vec2 force);
void ke_entity_set_mass(kentity e, float mass);

void ke_entity_set_color(kentity e, kcolor color);
void ke_entity_set_shader(kentity e,
                        const char *vertex_path,
                        const char *fragment_path);

// postprocessing
uint32_t ke_append_post_pass(const char *vertex_path,
                                       const char *fragment_path);

uint32_t ke_add_post_pass(const char *vertex_path,
                                 const char *fragment_path,
                                 GLuint *texture_input,
                                 uint8_t texture_input_count,
                                 GLuint *texture_output,
                                 uint8_t texture_output_count);

static inline GLuint ke_get_post_pass_texture() {
    krenderer *r = context_get_renderer(&kengine.context);
    return r->post_passes[r->post_pass_count - 1].texture_output[0];
}

static inline GLuint ke_get_scene_texture() {
    return context_get_renderer(&kengine.context)->scene_pass.texture_output[0];
}

kindex_shader ke_entity_get_shader(kentity e);
void ke_entity_uniform_set(kentity e, const char *name, ku_value value);

kindex_shader ke_post_pass_get_shader(kindex_pass p);
void ke_post_pass_uniform_set(kindex_pass p, const char *name, ku_value value);
