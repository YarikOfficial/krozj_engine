#pragma once

#include "core.h"

typedef struct kscene kscene;

typedef struct kpostprocess_vertex {
    vec2 position;
    vec2 uv;
} kpostprocess_vertex;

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

typedef struct krender_pass {
    GLuint fbo;
    GLuint color_texture;
    uint32_t shader;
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
    kmesh postprocess_mesh;
    krender_pass postprocess_passes[RENDERER_PASSES_LIMIT];
    int postprocess_pass_count;

    // Финальная отрисовка
    uint32_t final_shader;
} krenderer;

krenderer* renderer_init();
void renderer_shutdown(krenderer *r);
void renderer_frame(krenderer *r, kscene *s, float alpha);

uint32_t renderer_add_postprocess(krenderer *r,
                                  const char *vertex_path,
                                  const char *fragment_path);

uint32_t renderer_load_texture(krenderer *r, const char* path);
uint32_t renderer_load_shader(krenderer *r, 
                              const char* vertex_path,
                              const char* fragment_path);

void renderer_resize_framebuffer(krenderer *r, int width, int height);
void renderer_update_2Dmatrix(krenderer *r, kscene *s);
