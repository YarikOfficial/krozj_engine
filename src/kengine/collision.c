#include <kengine/collision.h>

static float clamp(float a, float min, float max) {
    if (a > max) a = max;
    else if (a < min) a = min;

    return a;
}

static bool check_aabb_circ(vec2 half_size_a, float r_b, vec2 pos_a, vec2 pos_b) {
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

static bool check_aabb_aabb(vec2 half_size_a, vec2 half_size_b, vec2 pos_a, vec2 pos_b) {
    vec2 d = vec2_sub(pos_a, pos_b);
    vec2 hs = vec2_add(half_size_a, half_size_b);

    return (fabs(d.x) <= hs.x) && (fabs(d.y) <= hs.y);
}

static bool check_circ_circ(float r_a, float r_b, vec2 pos_a, vec2 pos_b) {
    vec2 c = vec2_sub(pos_a, pos_b);
    float dist2 = c.x * c.x + c.y * c.y;
    float r_sum = r_a + r_b;

    return dist2 < r_sum * r_sum;
}

bool collision_check(kcollider *a, kcollider *b, vec2 pos_a, vec2 pos_b) {
    bool c = false;
    if ((a->type == COLLIDER_CIRCLE) && (b->type == COLLIDER_CIRCLE)) {
        c = check_circ_circ(a->circle.radius, b->circle.radius, pos_a, pos_b);
    }
    else if ((a->type == COLLIDER_AABB) && (b->type == COLLIDER_AABB)) {
        c = check_aabb_aabb(a->aabb.half_size, b->aabb.half_size, pos_a, pos_b);
    }
    else if ((a->type == COLLIDER_CIRCLE) && (b->type == COLLIDER_AABB)) {
        c = check_aabb_circ(b->aabb.half_size, a->circle.radius, pos_b, pos_a);
    }
    else if ((a->type == COLLIDER_AABB) && (b->type == COLLIDER_CIRCLE)) {
        c = check_aabb_circ(a->aabb.half_size, b->circle.radius, pos_a, pos_b);
    }
    return c;
}

static void generate_collision_circ_circ(kcollision *collision, kcollider *collider_a, kcollider *collider_b, ktransform *transform_a, ktransform *transform_b){
    vec2 ab = vec2_sub(transform_b->position, transform_a->position);
    float ab_module = vec2_module(ab);

    if (ab_module > 0.0001f) collision->normal = vec2_normalize(ab);
    else                     collision->normal = (vec2){1, 0};

    float r_a = collider_a->circle.radius;
    float r_b = collider_b->circle.radius;
    collision->penetration = fmax(0, r_a + r_b - ab_module);
    
    collision->accumulatedImpulse = 0;
}

static void generate_collision_aabb_aabb(kcollision *collision, kcollider *collider_a, kcollider *collider_b, ktransform *transform_a, ktransform *transform_b){
    vec2 ab = vec2_sub(transform_b->position, transform_a->position);
    vec2 absum = vec2_add(collider_a->aabb.half_size, collider_b->aabb.half_size);
    vec2 overlap = vec2_sub(absum, (vec2){ fabs(ab.x), fabs(ab.y) });
    
    collision->normal = (overlap.x < overlap.y)
                    ? (vec2){ (ab.x >= 0 ? 1 : -1), 0 }
                    : (vec2){ 0, (ab.y >= 0 ? 1 : -1) };
    collision->penetration = (overlap.x < overlap.y) ? overlap.x : overlap.y;
    collision->accumulatedImpulse = 0;
}

static void generate_collision_aabb_circ(kcollision *collision, kcollider *collider_a, kcollider *collider_b, ktransform *transform_a, ktransform *transform_b){
    vec2 aabb_pos = transform_a->position;
    vec2 circ_pos = transform_b->position;

    vec2 ab = vec2_sub(circ_pos, aabb_pos);
    vec2 half_size = collider_a->aabb.half_size;
    float radius = collider_b->circle.radius;

    // Ближайшая до круга точка прямоугольника
    vec2 closest = {
        clamp(ab.x, -half_size.x, half_size.x),
        clamp(ab.y, -half_size.y, half_size.y)
    };
    vec2 from_closest = vec2_sub(ab, closest);
    float dist = vec2_module(from_closest);

    // Если круг проник внутрь прямоугольника
    if (dist > KENGINE_EPSILON) {
        collision->normal = vec2_normalize(from_closest);
        collision->penetration = radius - dist;
    } else {
        collision->normal = vec2_normalize(ab);
        collision->penetration = radius;
    }
}

static void generate_collision_circ_aabb(kcollision *collision, kcollider *collider_a, kcollider *collider_b, ktransform *transform_a, ktransform *transform_b){
    vec2 aabb_pos = transform_b->position;
    vec2 circ_pos = transform_a->position;

    vec2 ab = vec2_sub(circ_pos, aabb_pos);
    vec2 half_size = collider_b->aabb.half_size;
    float radius = collider_a->circle.radius;

    // Ближайшая до круга точка прямоугольника
    vec2 closest = {
        clamp(ab.x, -half_size.x, half_size.x),
        clamp(ab.y, -half_size.y, half_size.y)
    };
    vec2 from_closest = vec2_sub(ab, closest);
    float dist = vec2_module(from_closest);

    // Если круг проник внутрь прямоугольника
    if (dist > KENGINE_EPSILON) {
        collision->normal = vec2_normalize(vec2_mul(from_closest, -1.0f));
        collision->penetration = radius - dist;
    }
    else {
        collision->normal = vec2_normalize(vec2_mul(ab, -1.0f));
        collision->penetration = radius;
    }
}

void collision_generate(kcollision *collision) {
    kcollider *collider_a = entity_get_collider(collision->ecs, collision->a);
    kcollider *collider_b = entity_get_collider(collision->ecs, collision->b);
    ktransform *transform_a = entity_get_transform(collision->ecs, collision->a);
    ktransform *transform_b = entity_get_transform(collision->ecs, collision->b);
    if (!collider_a || !collider_b || !transform_a || !transform_b) return;

    if (collider_a->type == COLLIDER_CIRCLE && collider_b->type == COLLIDER_CIRCLE)
        generate_collision_circ_circ(collision, collider_a, collider_b, transform_a, transform_b);
    else if (collider_a->type == COLLIDER_AABB && collider_b->type == COLLIDER_AABB)
        generate_collision_aabb_aabb(collision, collider_a, collider_b, transform_a, transform_b);
    else if (collider_a->type == COLLIDER_CIRCLE && collider_b->type == COLLIDER_AABB)
        generate_collision_circ_aabb(collision, collider_a, collider_b, transform_a, transform_b);
    else if (collider_a->type == COLLIDER_AABB && collider_b->type == COLLIDER_CIRCLE)
        generate_collision_aabb_circ(collision, collider_a, collider_b, transform_a, transform_b);
}

void collision_solve_impulse(kcollision *c) {
    kphysics *physics_a = entity_get_physics(c->ecs, c->a);
    kphysics *physics_b = entity_get_physics(c->ecs, c->b);
    kmaterial *material_a = entity_get_material(c->ecs, c->a);
    kmaterial *material_b = entity_get_material(c->ecs, c->b);
    if (!physics_a || ! physics_b || !material_a || !material_b) return;

    // относительная скорость
    vec2 vr = vec2_sub(physics_b->velocity, physics_a->velocity);

    // нормальная скорость
    float vn = vec2_dot(vr, c->normal);
    if (vn > 0) return;

    // массы
    float ia = ((physics_a->mode == PHYSICS_STATIC) || 
                (physics_a->mode == PHYSICS_KINEMATIC) || 
                physics_a->mass <= 0) ? 0 : 1.0f / physics_a->mass;

    float ib = ((physics_b->mode == PHYSICS_STATIC) || 
                (physics_b->mode == PHYSICS_KINEMATIC) || 
                physics_b->mass <= 0) ? 0 : 1.0f / physics_b->mass;

    float im = ia + ib;
    if (im <= 0) return;

    // упругость
    float e = fminf(material_a->restitution,
                    material_b->restitution);

    // импульс по нормали
    float j = (-(1.0f + e) * vn) / im;

    // накопленный импульс не может быть отрицательным
    float old = c->accumulatedImpulse;
    c->accumulatedImpulse = fmaxf(old + j, 0.0f);
    j = c->accumulatedImpulse - old; // реальный дельта-импульс этой итерации

    vec2 n_imp = vec2_mul(c->normal, j);

    if (ia) physics_a->velocity = vec2_sub(physics_a->velocity, vec2_mul(n_imp, ia));
    if (ib) physics_b->velocity = vec2_add(physics_b->velocity, vec2_mul(n_imp, ib));

    // обновляем скорость после удара
    vr = vec2_sub(physics_b->velocity, physics_a->velocity);

    // касательная
    vec2 t = vec2_sub(vr, vec2_mul(c->normal, vec2_dot(vr, c->normal)));
    float tl = vec2_module(t);
    if (tl < 0.0001f) return;
    t = vec2_mul(t, 1.0f / tl);

    // трение (Кулон)
    float jt = -vec2_dot(vr, t);
    jt /= im;

    float mu = sqrtf(material_a->friction *
                     material_b->friction);

    float max_f = j * mu;
    if (fabsf(jt) > max_f)
        jt = (jt > 0 ? 1 : -1) * max_f;

    vec2 f_imp = vec2_mul(t, jt);

    if (ia) physics_a->velocity = vec2_sub(physics_a->velocity, vec2_mul(f_imp, ia));
    if (ib) physics_b->velocity = vec2_add(physics_b->velocity, vec2_mul(f_imp, ib));
}

void collision_solve_positon(kcollision *c) {
    ktransform *transform_a = entity_get_transform(c->ecs, c->a);
    ktransform *transform_b = entity_get_transform(c->ecs, c->b);
    kphysics *physics_a = entity_get_physics(c->ecs, c->a);
    kphysics *physics_b = entity_get_physics(c->ecs, c->b);
    if (!physics_a || !physics_b || !transform_a || !transform_b) return;

    // массы
    float ia = ((physics_a->mode == PHYSICS_STATIC) || 
                (physics_a->mode == PHYSICS_KINEMATIC) || 
                physics_a->mass <= 0) ? 0 : 1.0f / physics_a->mass;

    float ib = ((physics_b->mode == PHYSICS_STATIC) || 
                (physics_b->mode == PHYSICS_KINEMATIC) || 
                physics_b->mass <= 0) ? 0 : 1.0f / physics_b->mass;

    float im = ia + ib;
    if (im <= 0) return;

    // коррекция проникновения
    float corr = fmaxf(c->penetration - COLLISION_SLOP, 0.0f) / im * COLLISION_FACTOR;
    vec2 off = vec2_mul(c->normal, corr);

    if (ia) transform_a->position = vec2_sub(transform_a->position, vec2_mul(off, ia));
    if (ib) transform_b->position = vec2_add(transform_b->position, vec2_mul(off, ib));
}

void cell_map_bucket_add(kcell_map_bucket *bucket, uint32_t item) {
    if (bucket->capacity <= 0) {
        bucket->array = malloc(sizeof(uint32_t) * CELL_MAP_BUCKET_DEFAULT_CAP);
        bucket->capacity = CELL_MAP_BUCKET_DEFAULT_CAP;
    }
    if (bucket->count >= bucket->capacity) {
        bucket->array = realloc(bucket->array, sizeof(uint32_t) * bucket->capacity * 2);
        bucket->capacity *= 2;
    }

    bucket->array[bucket->count++] = item;
}

void cell_map_build(kcell_map_bucket *cell_map, kecs *ecs) {
    for (int i = 0; i < CELL_MAP_LIMIT; ++i) {
        cell_map[i].count = 0;
    }

    for (uint32_t t = 0; t < ecs->transform_count; ++t) {
        ktransform *transform = &ecs->transform[t];

        vec2 min = vec2_sub(transform->position, transform->half_size);
        vec2 max = vec2_add(transform->position, transform->half_size);

        int32_t min_x = (int)floorf(min.x / CELL_SIZE);
        int32_t max_x = (int)floorf(max.x / CELL_SIZE);

        int32_t min_y = (int)floorf(min.y / CELL_SIZE);
        int32_t max_y = (int)floorf(max.y / CELL_SIZE);

        for (int32_t x = min_x; x <= max_x; ++x) {
            for (int32_t y = min_y; y <= max_y; ++y) {
                uint32_t hash = cell_map_get_hash(x, y);
                cell_map_bucket_add(&cell_map[hash], t);
            }
        }
    }
}

void pair_map_bucket_add(kpair_map_bucket *bucket, kpair pair) {
    if (bucket->capacity <= 0) {
        bucket->array = malloc(sizeof(uint32_t) * KPAIR_MAP_BUCKET_DEFAULT_CAP);
        bucket->capacity = KPAIR_MAP_BUCKET_DEFAULT_CAP;
    }
    if (bucket->count >= bucket->capacity) {
        bucket->array = realloc(bucket->array, sizeof(uint32_t) * bucket->capacity * 2);
        bucket->capacity *= 2;
    }

    bucket->array[bucket->count++] = pair;
}


bool pair_map_bucket_check(kpair_map_bucket *bucket, kpair pair) {
    for (int i = 0; i < bucket->count; ++i) {
        if ((bucket->array[i].a == pair.a && bucket->array[i].b == pair.b) ||
            (bucket->array[i].a == pair.b && bucket->array[i].b == pair.a)) 
            return true;
    }
    return false;
}