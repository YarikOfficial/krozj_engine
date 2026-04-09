#include <kengine/kengine.h>
#include <kengine/render.h>
#include <kengine/scene.h>

#include <stdio.h>

#define WINDOW_WIDTH  (1440)
#define WINDOW_HEIGHT (1440)

krenderer *renderer;

void test2(float dt) {
    kscene *scene = scene_create();
    ksprite *sprite = scene_create_sprite(scene);
    sprite->size.x = 200;
    sprite->size.y = 100;

    ksprite *sprite2 = scene_create_sprite(scene);
    sprite2->size.x = 300;
    sprite2->size.y = 100;
    sprite2->position.x = -100;
    sprite2->position.y = 120;

    kwindow *aw = kengine.active_window;
    //if (aw->input.keys_pressed)

    render_scene(renderer, scene);

    //printf("fps %0.2f\n", 1 / dt);
}

void kengine_update(float dt) {
    test2(dt);
}

int main() {
    kengine_init(true);

    kengine_create_window("Test", WINDOW_WIDTH, WINDOW_HEIGHT);

    renderer = render_init();

    printf("GL_VERSION: %s\n", glGetString(GL_VERSION));

    kengine_run();

    kengine_shutdown();

    return 0;
}