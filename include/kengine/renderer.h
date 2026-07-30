#pragma once

#include "core.h"

typedef uint32_t kentity;
typedef struct kscene kscene;

typedef struct kvertex {
    vec3 position;
    vec2 uv;
    kcolor color;
} kvertex;

typedef struct kscreen_vertex {
    vec2 position;
    vec2 uv;
} kscreen_vertex;

typedef struct ktexture {
    GLuint id;
    char *path;
    int width;
    int height;
} ktexture;

typedef struct kshader {
    char *path;
} kshader;

typedef struct ktexture_manager {
    ktexture textures[RENDERER_TEXTURE_LIMIT];
    int texture_count;
} ktexture_manager;

typedef struct kshader_manager {
    kshader shaders[RENDERER_SHADER_LIMIT];
    int shader_count;
} kshader_manager;

typedef struct krenderer {
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    GLuint fbo;

    GLuint program;
    float projection[16];

    GLint u_projection_loc;
    GLint u_time_loc;

    GLuint screen_vao;
    GLuint screen_vbo;
    GLuint screen_texture;
    GLuint screen_program;
    GLint screen_u_time_loc;
} krenderer;

krenderer* renderer_init();
void renderer_shutdown(krenderer *r);

GLuint renderer_load_texture(ktexture_manager *tm, const char* path);

void renderer_update_screen_texture(krenderer *r, int width, int height);
void renderer_update_2Dmatrix(krenderer *r, kscene *s);

void renderer_draw(ktexture_manager *tm, krenderer *r, kscene *s, float alpha);