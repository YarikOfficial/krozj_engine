#include <kengine/collider.h>

#include <stdlib.h>

static float clamp(float a, float min, float max) {
    if (a > max) a = max;
    else if (a < min) a = min;

    return a;
}

static bool check_rect_circ(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b) {
    // центр круга относительно прямоугольника
    vec2 d = vec2_sub(pos_b, pos_a);

    // ближайшая точка на прямоугольнике
    float closest_x = clamp(d.x, -a->rect.half_size.x, a->rect.half_size.x);
    float closest_y = clamp(d.y, -a->rect.half_size.y, a->rect.half_size.y);
    vec2 closest = (vec2){closest_x, closest_y};

    // вектор от этой точки до центра круга
    vec2 diff = vec2_sub(d, closest);

    return (diff.x*diff.x + diff.y*diff.y) <= b->circle.radius*b->circle.radius;
}

static bool check_rect_rect(vec2 half_size_a, vec2 half_size_b, vec2 pos_a, vec2 pos_b) {
    vec2 d = vec2_sub(pos_a, pos_b);
    vec2 hs = vec2_add(half_size_a, half_size_b);

    return (abs(d.x) <= hs.x) && (abs(d.y) <= hs.y);
}

static bool check_circ_circ(float r_a, float r_b, vec2 pos_a, vec2 pos_b) {
    vec2 c = vec2_sub(pos_a, pos_b);
    float dist2 = c.x * c.x + c.y * c.y;
    float r_sum = r_a + r_b;

    return dist2 < r_sum * r_sum;
}

bool check_collide(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b) {
    bool c = false;
    if ((a->type == COLLIDER_CIRCLE) && (b->type == COLLIDER_CIRCLE)) {
        c = check_circ_circ(a->circle.radius, b->circle.radius, pos_a, pos_b);

    }
    else if ((a->type == COLLIDER_RECTANGLE) && (b->type == COLLIDER_RECTANGLE)) {
        c = check_rect_rect(a->rect.half_size, b->rect.half_size, pos_a, pos_b);
    }
    else {
        if (a->type == COLLIDER_CIRCLE)
            c = check_rect_circ(b, a, pos_b, pos_a);
        else
            c = check_rect_circ(a, b, pos_a, pos_b);
    }
    return c;
}

static void resolve_rect_circ(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b) {

}

static void resolve_rect_rect(vec2 half_size_a, vec2 half_size_b, vec2 pos_a, vec2 pos_b) {

}

static void resolve_circ_circ(float r_a, float r_b, vec2 pos_a, vec2 pos_b) {

}

void collider_resolve(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b) {
    if ((a->type == COLLIDER_CIRCLE) && (b->type == COLLIDER_CIRCLE)) {
        resolve_circ_circ(a->circle.radius, b->circle.radius, pos_a, pos_b);

    }
    else if ((a->type == COLLIDER_RECTANGLE) && (b->type == COLLIDER_RECTANGLE)) {
        resolve_rect_rect(a->rect.half_size, b->rect.half_size, pos_a, pos_b);
    }
    else {
        if (a->type == COLLIDER_CIRCLE)
            resolve_rect_circ(b, a, pos_b, pos_a);
        else
            resolve_rect_circ(a, b, pos_a, pos_b);
    }
}