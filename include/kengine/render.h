#pragma once

#include "core.h"

typedef uint32_t kentity;
typedef struct kecs kecs;

#define RENDER_TEXTURE_LIMIT 1024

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

GLuint render_load_texture(ktexture_manager *texture_manager, const char* path);

void render_update_2Dmatrix(krenderer *renderer, vec2 size, vec3 position, float far, float near);

void render_entities(krenderer *renderer, ktexture_manager *texture_manager, kecs *ecs, uint32_t entity_count, float alpha);