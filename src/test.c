#include <kengine/kengine.h>
kentity hero = INVALID_INDEX;
kentity ground = INVALID_INDEX;
kentity villain = INVALID_INDEX;

void spawn_rect_static(vec2 pos) {
    kentity new = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    entity_teleport(kengine.context.scene, new, pos);
    entity_make_static(kengine.context.scene, new);
    entity_set_color(kengine.context.scene, new, COLOR_CYAN);
}
void spawn_rect(vec2 pos) {
    kentity new = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    entity_teleport(kengine.context.scene, new, pos);
    entity_set_color(kengine.context.scene, new, COLOR_CYAN);
}

void spawn_circ(vec2 pos) {
    kentity new = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/circle.png");
    entity_make_circ(kengine.context.scene, new, 128);
    entity_teleport(kengine.context.scene, new, pos);
    entity_set_color(kengine.context.scene, new, COLOR_GREEN);
}

void main_update(kcontext *ctx) {
    // static float frames = 0;
    // static float time = 0;
    // time += 1 * dt;
    // frames++;
    // if (time > 1.0f) {
    //     printf("time %f fps %f\n", time, frames);
    //     frames = 0;
    //     time = 0;
    // }

    // float radius = 10000.0f;
    // vec2 center_of_gravity1 = (vec2){ 0, 0 };
    // vec2 gravity_vector1 = vec2_sub(center_of_gravity1, transform->position);
    // float dist = vec2_module(gravity_vector1);
    // if (dist > radius + 1.0f) {
    //     vec2 dir = vec2_normalize(gravity_vector1);
    //     float force = 1000000000.0f / (dist);
    //     physics->force = vec2_mul(dir, force);
    // }

    vec2 cur = kengine.context.scene->cursor;
    kwindow *w = context_get_window(&kengine.context);
    kscene *s = context_get_scene(&kengine.context);
    
    if (w->input.mouse_buttons[GLFW_MOUSE_BUTTON_LEFT]) {
        entity_move(kengine.context.scene, hero, cur);
    }
    if (w->input.mouse_buttons_pressed[GLFW_MOUSE_BUTTON_RIGHT]) {
        kengine_move_camera(cur.x, cur.y, s->camera.position.z);
    }
    if (w->input.keys_pressed[GLFW_KEY_EQUAL]) {
        kengine_resize_camera(s->camera.size.x - 1500.0, s->camera.size.y - 1500.0);
    }
    if (w->input.keys_pressed[GLFW_KEY_MINUS]) {
        kengine_resize_camera(s->camera.size.x + 1500.0, s->camera.size.y + 1500.0);
    }
    if (w->input.keys_pressed[GLFW_KEY_C]) {
        spawn_circ(cur);
    }
    if (w->input.keys_pressed[GLFW_KEY_R]) {
        spawn_rect_static(cur);
    }
}


int main() {
    kengine_init(true);

    kengine_window_init("main", 640, 480, main_update);

    // balls
    for (int i = 0; i < 32; ++i)
    for (int j = 0; j < 64; ++j) {
        spawn_circ((vec2){ -1800 + 400 * i, 1000 + 400 * j});
    }

    // entities
    hero = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    // entity_make_circ(kengine.context.scene, hero, 128);
    entity_teleport(kengine.context.scene, hero, (vec2){0, 1000});
    entity_make_dynamic(kengine.context.scene, hero);

    // walls
    int width = 50000;
    int height = 30000;
    int border = 1000;

    ground = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    entity_teleport(kengine.context.scene, ground, (vec2){0, 0});
    entity_make_rect(kengine.context.scene, ground, (vec2){width, border});
    entity_set_color(kengine.context.scene, ground, COLOR_BLUE);
    entity_make_static(kengine.context.scene, ground);

    kentity ceiling = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    entity_teleport(kengine.context.scene, ceiling, (vec2){0, height});
    entity_make_rect(kengine.context.scene, ceiling, (vec2){width, border});
    entity_set_color(kengine.context.scene, ceiling, COLOR_BLUE);
    entity_make_static(kengine.context.scene, ceiling);

    kentity left_wall = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    entity_teleport(kengine.context.scene, left_wall, (vec2){-width / 2, height / 2});
    entity_make_rect(kengine.context.scene, left_wall, (vec2){border, height});
    entity_set_color(kengine.context.scene, left_wall, COLOR_CYAN);
    entity_make_static(kengine.context.scene, left_wall);

    kentity right_wall = entity_create(kengine.context.scene, kengine.context.texture_manager, "textures/texture.png");
    entity_teleport(kengine.context.scene, right_wall, (vec2){width / 2, height / 2});
    entity_make_rect(kengine.context.scene, right_wall, (vec2){border, height});
    entity_set_color(kengine.context.scene, right_wall, COLOR_CYAN);
    entity_make_static(kengine.context.scene, right_wall);

    kengine_run();
    kengine_shutdown();

    return 0;
}