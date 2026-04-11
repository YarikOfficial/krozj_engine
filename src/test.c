#include <kengine/kengine.h>
#include <math.h>

void kengine_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;
    //printf("%f\n", t);
    if (!scene_has_tag(w->scene, "main")) return;

    //kengine_move_camera(w, cos(1*t) * 100, sin(1 *t) * 100 - 200, 0);

    kentity *hero = NULL;
    kentity *villain = NULL;
    for (int i = 0; i < w->scene->entity_count; ++i) {
        kentity *entity = &w->scene->entities[i];
        if (entity_has_tag(entity, "hero"))
            hero = entity;
        if (entity_has_tag(entity, "villain"))
            villain = entity;
    }

    if (hero->transform.position.y > -300)
        hero->transform.position.y -= 2000.0f * dt;
    else
        hero->transform.position.y = -300;

    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        vec2 cur = w->scene->cursor;
        if (kengine_point_inbound_rect(hero, cur))
            hero->transform.position = cur;

    }
    bool c = kengine_entities_collide(hero, villain);

    if (c)
        villain->render.color = COLOR_RED;
    else
        villain->render.color = COLOR_BLUE;
}

int main() {
    kengine_init(false);

    kwindow *w = kengine_create_window("main", 640, 480);

    // entities
    kentity *entity = kengine_create_entity(w, "textures/texture.png", "hero");
    kentity *entity2 = kengine_create_entity(w, "textures/texture.png", "ground");
    kentity *entity3 = kengine_create_entity(w, "textures/circle.png", "villain");

    entity2->render.color = COLOR_BLUE;
    entity_make_rect(entity2, 2000, 200);

    entity_make_circ(entity3, 128);

    entity_set_position(entity, 0, -300, 2);
    entity_set_position(entity2, 0, -400, 1);
    entity_set_position(entity3, 300, 100, 5);

    kengine_run();
    kengine_shutdown();

    return 0;
}