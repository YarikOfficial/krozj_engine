#pragma once

#include "core.h"
#include "scene.h"

#define TEXTURE_LIMIT 256

typedef struct {
    GLuint id;
    char *path;
} ktexture;

typedef struct {
    ktexture textures[TEXTURE_LIMIT];
    int texture_count;
} ktexture_manager;

typedef struct {
    GLuint texture_id;
    ksprite **sprites;
    int sprite_count;
} kbatch;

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

krenderer* render_init();

GLuint render_load_texture(ktexture_manager *texture_manager, const char* path);

void render_update_tmatrix(krenderer *renderer, vec2 size, vec2 position);

void render_sprites(krenderer *renderer, ktexture_manager *texture_manager, ksprite *sprites, int sprite_count);