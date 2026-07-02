#include <kengine/kengine.h>
kentity hero;
kentity ground;
kentity villain;
void main_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;
    printf("time %f fps %f\n", 1000.0 * t, 1.0 / dt);

    static vec2 cur_prev = (vec2){0, 0};
    vec2 cur = w->scene->cursor;
    vec2 dcur = vec2_sub(cur, cur_prev);
    vec2 deriv = vec2_mul(dcur, dt);
    cur_prev = cur;

    kecs *ecs = &w->scene->ecs;

    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        ecs->transform[ecs->entity_to_transform[hero]].position = w->scene->cursor;
    }
    if (w->input.mouse_buttons_pressed[GLFW_MOUSE_BUTTON_RIGHT]) {
        kengine_move_camera(w, w->scene->cursor.x, w->scene->cursor.y, w->scene->camera.position.z);
    }
    if (w->input.keys_pressed[GLFW_KEY_EQUAL]) {
        kengine_resize_camera(w, w->scene->camera.size.x - 500.0, w->scene->camera.size.y - 500.0);
    }
    if (w->input.keys_pressed[GLFW_KEY_MINUS]) {
        kengine_resize_camera(w, w->scene->camera.size.x + 500.0, w->scene->camera.size.y + 500.0);
    }

    if (w->input.mouse_buttons_released[GLFW_MOUSE_BUTTON_LEFT]) {
        ecs->physics[ecs->entity_to_physics[hero]].velocity = vec2_mul(deriv, 80000000/10000);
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
    hero = kengine_create_entity(w, "textures/texture.png", "hero");
    ground = kengine_create_entity(w, "textures/texture.png", "ground");
    villain = kengine_create_entity(w, "textures/texture.png", "villain");
    ecs->material[ecs->entity_to_material[hero]].restitution = 0.3f;
    ecs->material[ecs->entity_to_material[ground]].restitution = 0.3f;
    ecs->material[ecs->entity_to_material[villain]].restitution = 0.3f;
    ecs->physics[ecs->entity_to_physics[hero]].mass = 100.0f;
    ecs->physics[ecs->entity_to_physics[ground]].mass = 100.0f;
    ecs->physics[ecs->entity_to_physics[villain]].mass = 100.0f;
    ecs->material[ecs->entity_to_material[hero]].friction = 0.3f;
    ecs->material[ecs->entity_to_material[ground]].friction = 0.3f;
    ecs->material[ecs->entity_to_material[villain]].friction = 0.3f;
    ecs->physics[ecs->entity_to_physics[ground]].is_static = true;
    ecs->physics[ecs->entity_to_physics[villain]].is_static = true;

    ecs->render[ecs->entity_to_render[ground]].color = COLOR_BLUE;
    entity_make_rect(w, ground, 100000, 200);

    entity_make_rect(w, villain, 128, 128);
    entity_make_rect(w, hero, 128, 128);

    entity_set_position(w, hero, 0, 0, 2);
    entity_set_position(w, ground, 0, -400, 1);
    entity_set_position(w, villain, 300, 100, 5);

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