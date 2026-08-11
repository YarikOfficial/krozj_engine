#pragma once

#include "core.h"

typedef struct kscene kscene;

typedef struct kpost_pass_vertex {
    vec2 position;
    vec2 uv;
} kpost_pass_vertex;

typedef struct kvertex {
    vec3 position;
    vec2 uv;
    kcolor color;
} kvertex;

typedef struct ktexture {
    GLuint id;
    char *path;
    int width;
    int height;
} ktexture;

typedef struct kshader {
    char *path_vertex;
    char *path_fragment;
    GLuint program;

    GLint u_projection_loc;
    GLint u_time_loc;
    GLint u_texture_loc[RENDERER_POST_PASS_INPUT_LIMIT];
} kshader;

typedef struct ktexture_manager {
    ktexture array[RENDERER_TEXTURE_LIMIT];
    int count;
} ktexture_manager;

typedef struct kshader_manager {
    kshader array[RENDERER_SHADER_LIMIT];
    int count;
} kshader_manager;

typedef struct kmesh {
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
} kmesh;

typedef enum U_VALUE_TYPE { U_VALUE_1F, U_VALUE_2F, U_VALUE_3F, U_VALUE_4F } U_VALUE_TYPE;
typedef struct ku_value {
    float x;
    float y;
    float z;
    float w;
    U_VALUE_TYPE type;
} ku_value;

typedef struct kuniform {
    char name[RENDERER_UNIFORM_NAME_LIMIT];
    GLint location;
    ku_value value;
} kuniform;

typedef struct kuniform_manager {
    kuniform array[RENDERER_UNIFORM_LIMIT];
    int count;
} kuniform_manager;

typedef struct krender_pass {
    GLuint fbo;
    kindex_shader shader;

    GLuint texture_input[RENDERER_POST_PASS_INPUT_LIMIT];
    uint8_t texture_input_count;

    GLuint texture_output[RENDERER_POST_PASS_OUTPUT_LIMIT];
    uint8_t texture_output_count;

    kuniform_manager uniform_manager;
} krender_pass;

typedef struct krenderer {
    // Ресурсы
    ktexture_manager textures;
    kshader_manager shaders;
    float projection[16];

    // Отрисовка сцены
    kmesh scene_mesh;
    krender_pass scene_pass;

    // Постпроцессинг
    kmesh post_pass_mesh;
    krender_pass post_passes[RENDERER_POST_PASS_LIMIT];
    int post_pass_count;

    // Финальная отрисовка
    kindex_shader final_shader;
} krenderer;

krenderer* renderer_init();
void renderer_shutdown(krenderer *r);
void renderer_frame(krenderer *r, kscene *s, float alpha);

kindex_pass renderer_add_post_pass(krenderer *r,
                                  const char *vertex_path,
                                  const char *fragment_path,
                                  GLuint *texture_input,
                                  uint8_t texture_input_count,
                                  GLuint *texture_output,
                                  uint8_t texture_output_count);

kindex_texture renderer_load_texture(krenderer *r, const char* path);
kindex_shader renderer_load_shader(krenderer *r, 
                              const char* vertex_path,
                              const char* fragment_path);

void renderer_uniform_set(krenderer *r, kindex_shader s, kuniform_manager *uniform_manager, const char *name, ku_value value);

void renderer_resize_framebuffer(krenderer *r, int width, int height);
void renderer_update_2Dmatrix(krenderer *r, kscene *s);

static inline GLuint renderer_get_scene_texture(krenderer *r) {
    return r->scene_pass.texture_output[0];
}
