#include <kengine/kengine.h>

void main_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;

    static vec2 cur_prev = (vec2){0, 0};
    vec2 cur = w->scene->cursor;
    vec2 dcur = vec2_sub(cur, cur_prev);
    vec2 deriv = vec2_mul(dcur, dt);
    cur_prev = cur;

    kentity hero = 0;
    kentity villain = 0;
    kecs *ecs = &w->scene->ecs;

    if (w->input.mouse_buttons_released[GLFW_MOUSE_BUTTON_LEFT]) {
        ecs->physics[ecs->entity_to_render[hero]].velocity = vec2_mul(deriv, 80000000/5);
    }

    if (kengine_entities_collide(w, hero, villain))
        ecs->render[ecs->entity_to_render[villain]].color = COLOR_RED;
    else
        ecs->render[ecs->entity_to_render[villain]].color = COLOR_BLUE;
}

int main() {
    kengine_init(true);

    kwindow *w = kengine_create_window("main", 640, 480, main_update);
    kecs *ecs = &w->scene->ecs;

    // entities
    kentity entity1 = kengine_create_entity(w, "textures/texture.png", "hero");
    kentity entity2 = kengine_create_entity(w, "textures/texture.png", "ground");
    kentity entity3 = kengine_create_entity(w, "textures/texture.png", "villain");
    ecs->material[ecs->entity_to_material[entity1]].restitution = 0.3f;
    ecs->material[ecs->entity_to_material[entity2]].restitution = 0.3f;
    ecs->material[ecs->entity_to_material[entity3]].restitution = 0.3f;
    ecs->physics[ecs->entity_to_physics[entity1]].mass = 100.0f;
    ecs->physics[ecs->entity_to_physics[entity2]].mass = 100.0f;
    ecs->physics[ecs->entity_to_physics[entity3]].mass = 100.0f;
    ecs->material[ecs->entity_to_material[entity1]].friction = 0.3f;
    ecs->material[ecs->entity_to_material[entity2]].friction = 0.3f;
    ecs->material[ecs->entity_to_material[entity3]].friction = 0.3f;
    ecs->physics[ecs->entity_to_physics[entity2]].is_static = true;
    ecs->physics[ecs->entity_to_physics[entity3]].is_static = true;

    ecs->render[ecs->entity_to_render[entity2]].color = COLOR_BLUE;
    entity_make_rect(w, entity2, 2000, 200);

    entity_make_rect(w, entity3, 128, 128);
    entity_make_rect(w, entity1, 128, 128);

    entity_set_position(w, entity1, 0, 0, 2);
    entity_set_position(w, entity2, 0, -400, 1);
    entity_set_position(w, entity3, 300, 100, 5);

    kentity entity4 = kengine_create_entity(w, "textures/texture.png", "NULL");
    ecs->material[ecs->entity_to_material[entity4]].restitution = 0.3f;
    ecs->material[ecs->entity_to_material[entity4]].friction = 0.3f;
    ecs->physics[ecs->entity_to_physics[entity4]].mass = 100.0f;
    entity_set_position(w, entity4, 0, 0, 3);

    kentity entity5 = kengine_create_entity(w, "textures/circle.png", "NULL");
    ecs->material[ecs->entity_to_material[entity5]].restitution = 0.3f;
    ecs->material[ecs->entity_to_material[entity5]].friction = 0.3f;
    ecs->physics[ecs->entity_to_physics[entity5]].mass = 100.0f;
    entity_set_position(w, entity5, 0, 0, 3);
    entity_make_circ(w, entity5, 128);

    kengine_run();
    kengine_shutdown();

    return 0;
}