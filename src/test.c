#include <kengine/kengine.h>

krenderer *renderer;
kscene *scene;
ksprite *sprite2;

void kengine_update(float dt) {
    kwindow *aw = kengine.active_window;
    if (aw->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        sprite2->position = (vec2){aw->scene->cursor.x, aw->scene->cursor.y};
    }
}

int main() {
    kengine_init(true);

    kwindow *w = kengine_create_window("Test", 640, 480);
    // Scene
    scene = kengine_create_scene(w);
    // Sprites
    ksprite *sprite = scene_create_sprite(scene);
    sprite2 = scene_create_sprite(scene);
    sprite_set_size(sprite, 200, 200);
    sprite_set_size(sprite2, 50, 100);
    sprite_set_position(sprite2, -100, 120);

    kengine_run();
    kengine_shutdown();

    return 0;
}