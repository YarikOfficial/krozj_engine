#include <kengine/kengine.h>
#include <kengine/render.h>

#include <stdio.h>

#define WINDOW_WIDTH  (640)
#define WINDOW_HEIGHT (480)


void kengine_update(float dt) {
    static float verts[] = {
            -0.5f, -0.7f,
            0.5f, -0.5f,
            0.0f,  0.5f
    };
    static bool send_stats = false;
    if (kengine.active_window != NULL) {
        if (kengine.active_window->input.keys_pressed[GLFW_KEY_E])
            send_stats = !send_stats;
        if (send_stats) {
            printf("mouse: %0.2lf %0.2lf w: fps: %0.1f\n", 
                    kengine.active_window->input.mouse_x, 
                    kengine.active_window->input.mouse_y, 
                    1 / dt
            );
        }

        if (kengine.active_window->input.keys[GLFW_KEY_W]) {
            verts[0] += 0.1f * dt;
        }
    }
    test_draw_triangle(verts, sizeof(verts));
}

int main() {
    kengine_init(true);

    window *w = kengine_create_window("Test", WINDOW_WIDTH, WINDOW_HEIGHT);
    //window *w2 = kengine_create_window("Test2", WINDOW_WIDTH, WINDOW_HEIGHT);

    kengine_run();

    kengine_shutdown();

    return 0;
}