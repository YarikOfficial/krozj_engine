#pragma once

#include "core.h"
#include "scene.h"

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

krenderer* render_init(kscene *scene);

void render_update_tmatrix(krenderer *renderer, kscene *scene);

void render_scene(krenderer *renderer, kscene *scene);