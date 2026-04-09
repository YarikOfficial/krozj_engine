#include <kengine/kengine.h>

ksprite *sprite2;

void kengine_update(kwindow *w, float dt) {
    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        sprite2->position = (vec2){w->scene->cursor.x, w->scene->cursor.y};
    }
}

int main() {
    kengine_init(true);

    kwindow *w = kengine_create_window("Test", 640, 480);
    kwindow *w2 = kengine_create_window("Test", 640, 480);
    // Scene
    kscene *scene = kengine_create_scene(w);
    kscene *scene2 = kengine_create_scene(w2);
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