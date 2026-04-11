#include <kengine/kengine.h>

void kengine_update(kwindow *w, float dt) {
    static float t = 0;
    static vec2 cur_prev = (vec2){0, 0};
    vec2 cur = w->scene->cursor;
    vec2 dcur = vec2_sub(cur, cur_prev);
    vec2 deriv = vec2_mul(dcur, dt);
    cur_prev = cur;
    t += 1 * dt;
    //printf("%f\n", t);
    if (!scene_has_tag(w->scene, "main")) return;

    //kengine_move_camera(w, cos(30*t) * 100, sin(30*t) * 100 - 200, 0);

    kentity *hero = NULL;
    kentity *villain = NULL;
    for (int i = 0; i < w->scene->entity_count; ++i) {
        kentity *entity = &w->scene->entities[i];
        if (entity_has_tag(entity, "hero"))
            hero = entity;
        if (entity_has_tag(entity, "villain"))
            villain = entity;
    }

    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT] &&
        !w->input.mouse_buttons_released[GLFW_MOUSE_BUTTON_LEFT]) {
            hero->transform.position = cur;
            hero->physics.velocity.y = 0.0f;
        if (kengine_point_inbound_rect(hero, cur)) {
        }

    }
    if (w->input.mouse_buttons_released[GLFW_MOUSE_BUTTON_LEFT]) {
        hero->physics.velocity = vec2_mul(deriv, 80000000);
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
    kentity *entity = kengine_create_entity(w, "textures/circle.png", "hero");
    kentity *entity2 = kengine_create_entity(w, "textures/circle.png", "ground");
    kentity *entity3 = kengine_create_entity(w, "textures/circle.png", "villain");
    entity->physics.material.restitution = 0.8f;
    entity2->physics.material.restitution = 0.8f;
    entity3->physics.material.restitution = 0.8f;
    entity->physics.mass = 100.0f;
    entity2->physics.mass = 100.0f;
    entity3->physics.mass = 100.0f;
    entity2->physics.is_static = true;
    entity3->physics.is_static = true;

    entity2->render.color = COLOR_BLUE;
    entity_make_circ(entity2, 200);

    entity_make_circ(entity3, 128);
    entity_make_circ(entity, 128);

    entity_set_position(entity, 0, 0, 2);
    entity_set_position(entity2, 0, -400, 1);
    entity_set_position(entity3, 300, 100, 5);

    kengine_run();
    kengine_shutdown();

    return 0;
}