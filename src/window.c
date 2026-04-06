#include "window.h"
#include "core.h"

#include <stdlib.h>

window* window_create(const char *title, int width, int height) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    window *w = malloc(sizeof(window));

    w->window = SDL_CreateWindow(
    title,
        width,
        height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );

    w->gl = SDL_GL_CreateContext(w->window);
    SDL_GL_MakeCurrent(w->window, w->gl);

    w->id = SDL_GetWindowID(w->window);

    return w;
}

void window_swap(window *w) {
    window_pick(w);
    SDL_GL_SwapWindow(w->window);
}

void window_pick(window *w) {
    SDL_GL_MakeCurrent(w->window, w->gl);
}

void window_destroy(window *w) {
    if (!w) return;

    if (w->window) SDL_DestroyWindow(w->window);
    if (w->gl) SDL_GL_DestroyContext(w->gl);

    free(w);
}