#include <kengine/kengine.h>
#include <math.h>

void kengine_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;
    //printf("%f\n", t);
    if (!scene_has_tag(w->scene, "main")) return;

    kengine_move_camera(w, cos(1*t) * 100, sin(1 *t) * 100 - 200);

    for (int i = 0; i < w->scene->sprite_count; ++i) {
        ksprite *sprite = w->scene->sprites[i];
        if (sprite_has_tag(sprite, "hero")) {
            if (sprite->position.y > -300)
                sprite->position.y -= 500.0f * dt;
            else
                sprite->position.y = -300;
            if (!w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) return;
            vec2 cur = w->scene->cursor;
            vec2 pos = sprite->position;
            if (cur.x < pos.x + sprite->size.x / 2 &&\
                cur.x > pos.x - sprite->size.x / 2 &&\
                cur.y < pos.y + sprite->size.y / 2 &&\
                cur.y > pos.y - sprite->size.y / 2)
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
    ksprite *sprite3 = scene_create_sprite(scene, "ground");
    sprite_set_size(sprite, 200, 200);
    sprite_set_size(sprite2, 50, 100);
    sprite_set_size(sprite3, 2000, 200);
    sprite_set_position(sprite2, -100, 120);
    sprite_set_position(sprite3, 0, -500);

    kengine_run();
    kengine_shutdown();

    return 0;
}