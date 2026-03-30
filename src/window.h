#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>

typedef struct {
    SDL_Window* window;
    SDL_GLContext gl;
} window;

window* window_create(const char *title, int width, int heigth);

int window_present(window *w);

void window_destroy(window *w);