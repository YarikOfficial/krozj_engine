#include <kengine/kengine.h>
#include <math.h>

void kengine_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;
    printf("%f\n", t);
    if (!scene_has_tag(w->scene, "main")) return;

    kengine_move_camera(w, cos(1*t) * 100, sin(1 *t) * 100 - 200, 0);

    for (int i = 0; i < w->scene->sprite_count; ++i) {
        ksprite *sprite = &w->scene->sprites[i];
        if (sprite_has_tag(sprite, "hero")) {
            if (sprite->position.y > -300)
                sprite->position.y -= 2000.0f * dt;
            else
                sprite->position.y = -300;
            if (!w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) return;
            vec3 cur = w->scene->cursor;
            vec3 pos = sprite->position;
            if (cur.x < pos.x + sprite->size.x / 2 &&\
                cur.x > pos.x - sprite->size.x / 2 &&\
                cur.y < pos.y + sprite->size.y / 2 &&\
                cur.y > pos.y - sprite->size.y / 2)
                sprite->position = (vec3){w->scene->cursor.x, w->scene->cursor.y, 0};
        }
    }
}

int main() {
    kengine_init(false);

    kwindow *w = kengine_create_window("main", 640, 480);

    // Sprites
    ksprite *sprite = kengine_create_sprite(w, "textures/texture.png", "hero");
    ksprite *sprite2 = kengine_create_sprite(w, "textures/texture.png", "ground");
    sprite2->color = COLOR_BLUE;
    sprite_set_size(sprite, 200, 200);
    sprite_set_size(sprite2, 2000, 200);
    sprite_set_position(sprite, 0, -300, 5);
    sprite_set_position(sprite2, 0, -400, 0.2);

    kwindow *w2 = kengine_create_window("second", 640, 480);
    ksprite *sprite3 = kengine_create_sprite(w2, "textures/texture.png", "villain");
    sprite_set_size(sprite3, 50, 100);
    sprite_set_position(sprite3, -100, 120, 0);

    kengine_run();
    kengine_shutdown();

    return 0;
}