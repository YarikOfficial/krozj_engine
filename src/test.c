#include <kengine/kengine.h>
kentity hero;
kentity ground;
kentity villain;

void spawn_rect(kwindow *w, vec2 pos) {
    kentity new = kengine_create_entity(w, "textures/texture.png", "rect");
    entity_set_position(w, new, pos.x, pos.y, 1);
    w->scene->ecs.physics[w->scene->ecs.entity_to_physics[new]].is_static = true;
    w->scene->ecs.render[w->scene->ecs.entity_to_render[new]].color = COLOR_CYAN;
}
void spawn_circ(kwindow *w, vec2 pos) {
    kentity new = kengine_create_entity(w, "textures/circle.png", "circ");
    entity_make_circ(w, new, 128);
    entity_set_position(w, new, pos.x, pos.y, 1);
    w->scene->ecs.render[w->scene->ecs.entity_to_render[new]].color = COLOR_GREEN;
}

void main_update(kwindow *w, float dt) {
    static float t = 0;
    t += 1 * dt;
    //printf("time %f fps %f\n", t, 1.0 / dt);

    static vec2 cur_prev = (vec2){0, 0};
    vec2 cur = w->scene->cursor;
    vec2 dcur = vec2_sub(cur, cur_prev);
    vec2 deriv = vec2_mul(dcur, dt);
    cur_prev = cur;

    kecs *ecs = &w->scene->ecs;

    float omega = 3.1415 * 2 / 1;
    ecs->transform[ecs->entity_to_transform[ground]].position.y = sin(t * omega)*200 - 200;
    
    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        ecs->transform[ecs->entity_to_transform[hero]].position = w->scene->cursor;
    }
    if (w->input.mouse_buttons_pressed[GLFW_MOUSE_BUTTON_RIGHT]) {
        kengine_move_camera(w, cur.x, cur.y, w->scene->camera.position.z);
    }
    if (w->input.keys_pressed[GLFW_KEY_EQUAL]) {
        kengine_resize_camera(w, w->scene->camera.size.x - 500.0, w->scene->camera.size.y - 500.0);
    }
    if (w->input.keys_pressed[GLFW_KEY_MINUS]) {
        kengine_resize_camera(w, w->scene->camera.size.x + 500.0, w->scene->camera.size.y + 500.0);
    }
    if (w->input.keys_pressed[GLFW_KEY_C]) {
        spawn_circ(w, cur);
    }
    if (w->input.keys_pressed[GLFW_KEY_R]) {
        spawn_rect(w, cur);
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
    entity_set_position(w, hero, 0, 0, 2);

    villain = kengine_create_entity(w, "textures/texture.png", "villain");
    entity_set_position(w, villain, 300, 100, 5);

    ground = kengine_create_entity(w, "textures/texture.png", "ground");
    entity_set_position(w, ground, 0, -400, 1);
    entity_make_rect(w, ground, 100000, 200);
    ecs->render[ecs->entity_to_render[ground]].color = COLOR_BLUE;
    ecs->physics[ecs->entity_to_physics[ground]].is_static = true;

    // balls
    for (int i = 0; i < 16; ++i) {
        spawn_rect(w, (vec2){-2000, -150 + 250 * i});
        spawn_rect(w, (vec2){2000, -150 + 250 * i});
    }

    for (int i = 0; i < 8; ++i)
    for (int j = 0; j < 64; ++j) {
        spawn_circ(w, (vec2){ -1800 + 400 * i, 1000 + 400 * j});
    }

    kengine_run();
    kengine_shutdown();

    return 0;
}