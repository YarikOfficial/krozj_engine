#include <kengine/kengine.h>

void main_update(kwindow *w, float dt) {
    static float t = 0;
    static vec2 cur_prev = (vec2){0, 0};
    vec2 cur = w->scene->cursor;
    vec2 dcur = vec2_sub(cur, cur_prev);
    vec2 deriv = vec2_mul(dcur, dt);
    cur_prev = cur;
    t += 1 * dt;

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
        hero->physics.velocity = vec2_mul(deriv, 80000000/5);
    }

    bool c = kengine_entities_collide(hero, villain);

    if (c)
        villain->render.color = COLOR_RED;
    else
        villain->render.color = COLOR_BLUE;
}

int main() {
    kengine_init(true);

    kwindow *w = kengine_create_window("main", 640, 480, main_update);

    // entities
    kentity *entity1 = kengine_create_entity(w, "textures/texture.png", "hero");
    kentity *entity2 = kengine_create_entity(w, "textures/texture.png", "ground");
    kentity *entity3 = kengine_create_entity(w, "textures/texture.png", "villain");
    entity1->physics.material.restitution = 0.3f;
    entity2->physics.material.restitution = 0.3f;
    entity3->physics.material.restitution = 0.3f;
    entity1->physics.mass = 100.0f;
    entity2->physics.mass = 100.0f;
    entity3->physics.mass = 100.0f;
    entity1->physics.material.friction = 0.3f;
    entity2->physics.material.friction = 0.3f;
    entity3->physics.material.friction = 0.3f;
    entity2->physics.is_static = true;
    entity3->physics.is_static = true;

    entity2->render.color = COLOR_BLUE;
    entity_make_rect(entity2, 2000, 200);

    entity_make_rect(entity3, 128, 128);
    entity_make_rect(entity1, 128, 128);

    entity_set_position(entity1, 0, 0, 2);
    entity_set_position(entity2, 0, -400, 1);
    entity_set_position(entity3, 300, 100, 5);

    kentity *entity4 = kengine_create_entity(w, "textures/texture.png", "NULL");
    entity4->physics.material.restitution = 0.3f;
    entity4->physics.mass = 100.0f;
    entity4->physics.material.friction = 0.3f;
    entity_set_position(entity4, 0, 0, 3);
    kentity *entity5 = kengine_create_entity(w, "textures/circle.png", "NULL");
    entity5->physics.material.restitution = 0.3f;
    entity5->physics.mass = 100.0f;
    entity_set_position(entity5, 0, 0, 3);
    entity_make_circ(entity5, 128);

    kengine_run();
    kengine_shutdown();

    return 0;
}