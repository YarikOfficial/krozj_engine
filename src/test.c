#include "kengine.h"

#define WINDOW_WIDTH  (640)
#define WINDOW_HEIGHT (480)

int main() {
    kengine_init();

    kengine_create_window("Test", WINDOW_WIDTH, WINDOW_HEIGHT);

    while (!kengine_should_close()) {
        kengine_step();
    }

    kengine_shutdown();
    return 0;
}