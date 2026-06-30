#include <kengine/collision.h>

static float clamp(float a, float min, float max) {
    if (a > max) a = max;
    else if (a < min) a = min;

    return a;
}

static bool check_rect_circ(vec2 half_size_a, float r_b, vec2 pos_a, vec2 pos_b) {
    // центр круга относительно прямоугольника
    vec2 d = vec2_sub(pos_b, pos_a);

    // ближайшая точка на прямоугольнике
    float closest_x = clamp(d.x, -half_size_a.x, half_size_a.x);
    float closest_y = clamp(d.y, -half_size_a.y, half_size_a.y);
    vec2 closest = (vec2){closest_x, closest_y};

    // вектор от этой точки до центра круга
    vec2 diff = vec2_sub(d, closest);

    return (diff.x*diff.x + diff.y*diff.y) <= r_b * r_b;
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
        c = check_rect_circ(b->rect.half_size, a->circle.radius, pos_b, pos_a);
    }
    else if ((a->type == COLLIDER_RECTANGLE) && (b->type == COLLIDER_CIRCLE)) {
        c = check_rect_circ(a->rect.half_size, b->circle.radius, pos_a, pos_b);
    }
    return c;
}

static kcollision* generate_collision_circ_circ(kcollider *collider_a, kcollider *collider_b, 
                                                ktransform *transform_a, ktransform *transform_b){
    kcollision *collision = calloc(1, sizeof(kcollision));

    collision->collider_a = collider_a;
    collision->collider_a = collider_a;

    vec2 ab = vec2_sub(transform_b->position, transform_a->position);
    float ab_module = vec2_module(ab);

    if (ab_module > 0.0001f) collision->normal = vec2_normalize(ab);
    else                     collision->normal = (vec2){1, 0};

    float r_a = collider_a->circle.radius;
    float r_b = collider_b->circle.radius;
    collision->penetration = fmax(0, r_a + r_b - ab_module);
    
    collision->accumulatedImpulse = 0;

    return collision;
}

static kcollision* generate_collision_rect_rect(kcollider *collider_a, kcollider *collider_b, 
                                                ktransform *transform_a, ktransform *transform_b){
    kcollision *collision = calloc(1, sizeof(kcollision));
    
    collision->a = a;
    collision->b = b;

    vec2 ab = vec2_sub(transform_b->position, transform_a->position);
    vec2 absum = vec2_add(collider_a->rect.half_size, collider_b->rect.half_size);
    vec2 overlap = vec2_sub(absum, (vec2){ fabs(ab.x), fabs(ab.y) });

    vec2 mtv = (vec2){ 0, 0 };
    if (overlap.x < overlap.y) {
        mtv.x = (ab.x >= 0) ? overlap.x : -overlap.x;
    }
    else {
        mtv.y = (ab.y >= 0) ? overlap.y : -overlap.y;
    }
    
    collision->normal = (overlap.x < overlap.y)
                    ? (vec2){ (ab.x >= 0 ? 1 : -1), 0 }
                    : (vec2){ 0, (ab.y >= 0 ? 1 : -1) };
    collision->penetration = (overlap.x < overlap.y) ? overlap.x : overlap.y;
    collision->accumulatedImpulse = 0;

    return collision;
}

static kcollision* generate_collision_rect_circ(kcollider *collider_a, kcollider *collider_b, 
                                                ktransform *transform_a, ktransform *transform_b){
    kcollision *collision = calloc(1, sizeof(kcollision));

    collision->a = a;
    collision->b = b;

    vec2 rect_pos = transform_a->position;
    vec2 circ_pos = transform_b->position;

    vec2 ab = vec2_sub(circ_pos, rect_pos);
    vec2 half_size = collider_a->rect.half_size;
    float radius = collider_b->circle.radius;

    vec2 closest = {
        clamp(ab.x, -half_size.x, half_size.x),
        clamp(ab.y, -half_size.y, half_size.y)
    };
    vec2 from_closest = vec2_sub(ab, closest);
    float dist = vec2_module(from_closest);

    if (dist > 0.0001f) {
        collision->normal = vec2_normalize(from_closest);
        collision->penetration = radius - dist;
    } else {
        collision->normal = (vec2){1, 0};
        collision->penetration = radius;
    }

    return collision;
}

void generate_collision(kcollision *collision);
    kcollider *collider_a = entity_get_collider(collision->e);
    if (collider_a->type == COLLIDER_CIRCLE && collider_b->type == COLLIDER_CIRCLE)
        return generate_collision_circ_circ(a, b);
    else if (collider_a->type == COLLIDER_RECTANGLE && collider_b->type == COLLIDER_RECTANGLE)
        return generate_collision_rect_rect(a, b);
    else if (collider_a->type == COLLIDER_CIRCLE && collider_b->type == COLLIDER_RECTANGLE)
        return generate_collision_rect_circ(b, a);
    else if (collider_a->type == COLLIDER_RECTANGLE && collider_b->type == COLLIDER_CIRCLE)
        return generate_collision_rect_circ(a, b);

    return NULL;
}

void collision_solve_impulse(kcollision *c) {
    // относительная скорость
    vec2 rv = vec2_sub(c->physics_b->velocity, c->physics_a->velocity);

    // нормальная скорость
    float vn = vec2_dot(rv, c->normal);
    if (vn > 0) return;

    // массы
    float ia = (c->physics_a->is_static || c->physics_a->mass <= 0) ? 0 : 1.0f / c->physics_a->mass;
    float ib = (c->physics_b->is_static || c->physics_b->mass <= 0) ? 0 : 1.0f / c->physics_b->mass;
    float im = ia + ib;
    if (im <= 0) return;

    // упругость
    float e = fminf(c->material_a->restitution,
                    c->material_b->restitution);

    // импульс по нормали
    float j = (-(1.0f + e) * vn) / im;
    vec2 n_imp = vec2_mul(c->normal, j);

    if (ia) c->physics_a->velocity = vec2_sub(c->physics_a->velocity, vec2_mul(n_imp, ia));
    if (ib) c->physics_b->velocity = vec2_add(c->physics_b->velocity, vec2_mul(n_imp, ib));

    // обновляем скорость после удара
    rv = vec2_sub(c->physics_b->velocity, c->physics_a->velocity);

    // касательная
    vec2 t = vec2_sub(rv, vec2_mul(c->normal, vec2_dot(rv, c->normal)));
    float tl = vec2_module(t);
    if (tl < 0.0001f) return;
    t = vec2_mul(t, 1.0f / tl);

    // трение (Кулон)
    float jt = -vec2_dot(rv, t);
    jt /= im;

    float mu = sqrtf(c->material_a->friction *
                     c->material_b->friction);

    float max_f = j * mu;
    if (fabsf(jt) > max_f)
        jt = (jt > 0 ? 1 : -1) * max_f;

    vec2 f_imp = vec2_mul(t, jt);

    if (ia) c->physics_a->velocity = vec2_sub(c->physics_a->velocity, vec2_mul(f_imp, ia));
    if (ib) c->physics_b->velocity = vec2_add(c->physics_b->velocity, vec2_mul(f_imp, ib));
}

void collision_solve_positon(kcollision *c) {
    // массы
    float ia = (c->physics_a->is_static || c->physics_a->mass <= 0) ? 0 : 1.0f / c->physics_a->mass;
    float ib = (c->physics_b->is_static || c->physics_b->mass <= 0) ? 0 : 1.0f / c->physics_b->mass;
    float im = ia + ib;
    if (im <= 0) return;

    // коррекция проникновения
    float corr = fmaxf(c->penetration - 0.01f, 0.0f) / im;
    vec2 off = vec2_mul(c->normal, corr);

    if (ia) c->transform_a->position = vec2_sub(c->transform_a->position, vec2_mul(off, ia));
    if (ib) c->transform_b->position = vec2_add(c->transform_b->position, vec2_mul(off, ib));
}