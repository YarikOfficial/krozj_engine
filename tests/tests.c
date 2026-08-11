#include <kengine/kengine.h>

#include <assert.h>

void gravity() {
    kentity e = ke_entity_create("textures/default.png");

    ke_entity_set_mass(e, 10.0);

}

void update(float dt) {

}

void physics_update(float dt) {
}

int main() {
    ke_init(true);
    ke_window_init("main", 1920, 1080, update, physics_update);
    gravity();

    ke_run();

    ke_shutdown();
}