#pragma once

#define GL_GLEXT_PROTOTYPES
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>

#define OP_SUCCES 1
#define OP_FAILURE 0

typedef struct {
    float x;
    float y;
} vec2;

typedef struct {
    SDL_Window* window;
    SDL_GLContext gl;
    SDL_WindowID id;
} window;