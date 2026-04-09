#include <kengine/kengine.h>


void kengine_update(kwindow *w, float dt) {
    if (!scene_has_tag(w->scene, "main")) return;
    if (!w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) return;

    for (int i = 0; i < w->scene->sprite_count; ++i) {
        ksprite *sprite = w->scene->sprites[i];
        if (sprite_has_tag(sprite, "hero")) {
            sprite->position = (vec2){w->scene->cursor.x, w->scene->cursor.y};
        }
    }
}

int main() {
    kengine_init(false);

    kwindow *w = kengine_create_window("Test", 640, 480);
    kwindow *w2 = kengine_create_window("Test", 640, 480);
    // Scene
    kscene *scene = kengine_create_scene(w, "main");
    kscene *scene2 = kengine_create_scene(w2, "second");
    // Sprites
    ksprite *sprite = scene_create_sprite(scene, "hero");
    ksprite *sprite2 = scene_create_sprite(scene2, "villain");
    sprite_set_size(sprite, 200, 200);
    sprite_set_size(sprite2, 50, 100);
    sprite_set_position(sprite2, -100, 120);

    kengine_run();
    kengine_shutdown();

    return 0;
}