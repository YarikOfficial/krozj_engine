#include <SDL3/SDL.h>
#include <stdlib.h>

#include "kengine.h"
#include "window.h"

#define WINDOW_WIDTH  (640)
#define WINDOW_HEIGHT (480)

int main() {
    window* w = window_create("Test", WINDOW_WIDTH, WINDOW_HEIGHT);

    SDL_Event e;
    int running = 1;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                running = 0;
        }

        window_present(w);
    }

    window_destroy(w);
    return 0;
}