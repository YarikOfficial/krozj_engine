#include "core.h"
#include "window.h"

#include <SDL3/SDL_video.h>
#include <stdlib.h>

window* window_create(const char *title, int width, int height) {
    SDL_Init(SDL_INIT_VIDEO);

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

    return w;
}

int window_present(window *w) {
    SDL_GL_SwapWindow(w->window);

    return OP_SUCCES;
}

void window_destroy(window *w) {
    if (!w) return;

    SDL_DestroyWindow(w->window);
    SDL_GL_DestroyContext(w->gl);

    free(w);
}