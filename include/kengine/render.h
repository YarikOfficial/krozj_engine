#pragma once

#include "core.h"
#include "scene.h"

#define TEXTURE_LIMIT 256

typedef struct {
    GLuint id;
    const char *path;
} ktexture;

typedef struct {
    ktexture* textures[TEXTURE_LIMIT];
    int texture_count;

} ktexture_manager;

typedef struct {
    vec2 position;
    vec2 uv;
    kcolor color;
} kvertex;

typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    GLuint program;
    GLint uProjectionLoc;
    float projection[16];
} krenderer;

void test_draw_triangle(float verts[], size_t size);

krenderer* render_init();

void render_update_tmatrix(krenderer *renderer, kscene *scene);

void render_scene(krenderer *renderer, kscene *scene);