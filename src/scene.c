#include <kengine/scene.h>

#include <stdlib.h>

kscene* scene_create_scene() {
    kscene *scene = calloc(1, sizeof(kscene));

    return scene;
}
void scene_delete_scene(kscene *scene) {
    for (int i = 0; i < scene->object_count; ++i) {
        free(scene->objects[i]);
    }
    free(scene);
}

kobject* scene_create_object(kscene *scene) {
    kobject *object = calloc(1, sizeof(kobject));

    scene_add_object(scene, object);

    return object;
}

void scene_delete_object(kscene *scene, kobject *object) {
    scene_remove_object(scene, object);

    free(object);
}

void scene_add_object(kscene *scene, kobject *object) {
    if (scene->object_count < SCENE_OBJECT_LIMIT) {
        object->id = scene->object_count;
        scene->objects[scene->object_count++] = object;
    }
}

void scene_remove_object(kscene *scene, kobject *object) {
    for (int i = 0; i < scene->object_count; ++i) {
        if (scene->objects[i]->id == object->id) {
            scene->objects[i] = scene->objects[scene->object_count - 1];
            scene->object_count--;
            break;
        }
    }
}
