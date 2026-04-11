#include <kengine/collision.h>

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
    else if ((a->type == COLLIDER_CIRCLE) && (b->type == COLLIDER_RECTANGLE)) {
        c = check_rect_circ(b, a, pos_b, pos_a);
    }
    else if ((a->type == COLLIDER_RECTANGLE) && (b->type == COLLIDER_CIRCLE)) {
        c = check_rect_circ(a, b, pos_a, pos_b);
    }
    return c;
}

kcollision* generate_collision_circ(kentity *a, kentity *b) {
    kcollision *collision = calloc(1, sizeof(kcollision));

    collision->a = a;
    collision->b = b;

    vec2 ab = vec2_sub(b->transform.position, a->transform.position);
    float ab_dist = sqrt(ab.x * ab.x + ab.y * ab.y);

    if (ab_dist > 0.0001f)
        collision->normal = vec2_normalize(ab);
    else
        collision->normal = (vec2){1, 0};

    float r_a = a->physics.collider.circle.radius;
    float r_b = b->physics.collider.circle.radius;
    collision->penetration = fmax(0, r_a + r_b - ab_dist);
    
    collision->accumulatedImpulse = 0;

    return collision;
}

void collider_resolve(kcollision *collision) {
    vec2 rel_vel = vec2_sub(collision->b->physics.velocity, 
                            collision->a->physics.velocity);
    float vel_along_normal = vec2_dot(rel_vel, collision->normal);
    // Импульc
    float j = 0;
    float inv_mass_a = collision->a->physics.is_static || collision->a->physics.mass <= 0.0f ? 0.0f : 1.0f / collision->a->physics.mass;
    float inv_mass_b = collision->b->physics.is_static || collision->b->physics.mass <= 0.0f ? 0.0f : 1.0f / collision->b->physics.mass;
    if (vel_along_normal <= 0) {
        // Упругость
        float e = sqrt(collision->a->physics.material.restitution * 
                        collision->b->physics.material.restitution);
        j = -(1 + e) * vel_along_normal / (inv_mass_a + inv_mass_b);

        vec2 impulse = vec2_mul(collision->normal, j);

        collision->a->physics.velocity = vec2_sub(
                                            collision->a->physics.velocity,
                                            vec2_mul(impulse, inv_mass_a));
        collision->b->physics.velocity = vec2_add(
                                            collision->b->physics.velocity,
                                            vec2_mul(impulse, inv_mass_b));
    }
    float percent = 0.8f;
    float slop = 0.01f;
    float correction_mag = fmaxf(collision->penetration - slop, 0.0f) / (inv_mass_a + inv_mass_b) * percent;
    vec2 correction = vec2_mul(collision->normal, correction_mag);

    if (!collision->a->physics.is_static)
        collision->a->transform.position = vec2_sub(collision->a->transform.position, vec2_mul(correction, inv_mass_a));
    if (!collision->b->physics.is_static)
        collision->b->transform.position = vec2_add(collision->b->transform.position, vec2_mul(correction, inv_mass_b));
}