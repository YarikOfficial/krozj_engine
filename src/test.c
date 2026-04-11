#include <kengine/kengine.h>
#include <math.h>

void kengine_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;
    //printf("%f\n", t);
    if (!scene_has_tag(w->scene, "main")) return;

    //kengine_move_camera(w, cos(1*t) * 100, sin(1 *t) * 100 - 200, 0);

    ksprite *hero;
    ksprite *villain;
    for (int i = 0; i < w->scene->sprite_count; ++i) {
        ksprite *sprite = &w->scene->sprites[i];
        if (sprite_has_tag(sprite, "hero")) {
            hero = sprite;
        }
        if (sprite_has_tag(sprite, "villain")) {
            villain = sprite;
        }
    }
    if (hero->position.y > -300)
        hero->position.y -= 2000.0f * dt;
    else
        hero->position.y = -300;
    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        vec3 cur = w->scene->cursor;
        vec3 pos = hero->position;
        if (cur.x < pos.x + hero->size.x / 2 &&\
            cur.x > pos.x - hero->size.x / 2 &&\
            cur.y < pos.y + hero->size.y / 2 &&\
            cur.y > pos.y - hero->size.y / 2)
        hero->position = (vec3){w->scene->cursor.x, w->scene->cursor.y, hero->position.z};

    }
    bool c = check_collide(&hero->collider, &villain->collider, 
                    vec3_to_vec2(hero->position), vec3_to_vec2(villain->position));

    if (c)
        villain->color = COLOR_RED;
    else
        villain->color = COLOR_BLUE;
}

int main() {
    kengine_init(false);

    kwindow *w = kengine_create_window("main", 640, 480);

    // Sprites
    ksprite *sprite = kengine_create_sprite(w, "textures/texture.png", "hero");
    ksprite *sprite2 = kengine_create_sprite(w, "textures/texture.png", "ground");
    ksprite *sprite3 = kengine_create_sprite(w, "textures/circle.png", "villain");

    sprite2->color = COLOR_BLUE;
    sprite_make_rect(sprite2, 2000, 200);

    sprite_make_circ(sprite3, 128);

    sprite_set_position(sprite, 0, -300, 2);
    sprite_set_position(sprite2, 0, -400, 1);
    sprite_set_position(sprite3, 300, 100, 5);

    kengine_run();
    kengine_shutdown();

    return 0;
}