#include <kengine/kengine.h>

#include <assert.h>

void gravity() {
    kentity e = kengine_entity_create("textures/default.png");

    kengine_entity_set_mass(e, 10.0);

}

void update(float dt) {

}

void physics_update(float dt) {
}

int main() {
    kengine_init(true);
    kengine_window_init("main", 1920, 1080, update, physics_update);
    gravity();

    kengine_run();

    kengine_shutdown();
}