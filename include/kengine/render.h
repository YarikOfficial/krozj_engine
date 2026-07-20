#pragma once

#include "core.h"

typedef uint32_t kentity;
typedef struct kscene kscene;

typedef struct ktexture {
    GLuint id;
    char *path;
    int width;
    int height;
} ktexture;

typedef struct ktexture_manager {
    ktexture textures[RENDER_TEXTURE_LIMIT];
    int texture_count;
} ktexture_manager;

typedef struct kbatch {
    GLuint texture_id;
    kentity *entities;
    int entity_count;
} kbatch;

typedef struct kvertex {
    vec3 position;
    vec2 uv;
    kcolor color;
} kvertex;

typedef struct krenderer {
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    GLuint program;
    GLint uProjectionLoc;
    float projection[16];
} krenderer;

krenderer* render_init();

GLuint render_load_texture(ktexture_manager *tm, const char* path);

void render_update_2Dmatrix(krenderer *r, kscene *s);

void render_entities(ktexture_manager *tm, kscene *s, krenderer *r, float alpha);