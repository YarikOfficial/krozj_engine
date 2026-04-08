#include <kengine/render.h>
#include <kengine/scene.h>

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static char* load_shader(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    fseek(file, 0L, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    char *buffer = malloc(fileSize + 1);
    fread(buffer, sizeof(char), (size_t)fileSize, file);
    fclose(file);

    buffer[fileSize] = '\0';

    return buffer;
}

static GLuint compile_shader(GLenum type, const char* src) {
    char *shader = load_shader(src);
    const char* shaders[1] = {shader};

    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, shaders, NULL);
    free(shader);
    glCompileShader(s);
    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);

    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, 1024, NULL, log);
        printf("shader error:\n%s\n", log);
        glDeleteShader(s);
        return 0;
    }
    return s;
}

void test_draw_triangle(float verts[], size_t size) {
    static GLuint program = 0;
    static GLuint vao = 0;
    static GLuint vbo = 0;
    static GLint uProjectionLoc = 0;
    static float projection[16] = {
            2.0f / 640,  0,           0, 0,
            0,          -2.0f / 480,  0, 0,
           -1,           1,           1, 0,
            0,           0,           0, 1
        };

    if (program == 0) {
        GLuint v = compile_shader(GL_VERTEX_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.vert");
        GLuint f = compile_shader(GL_FRAGMENT_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.frag");

        program = glCreateProgram();
        glAttachShader(program, v);
        glAttachShader(program, f);
        glLinkProgram(program);

        uProjectionLoc = glGetUniformLocation(program, "uProjection");

        glDeleteShader(v);
        glDeleteShader(f);


        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);

        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), 0);
        glEnableVertexAttribArray(0);
    }
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, size, verts, GL_DYNAMIC_DRAW);

    glUseProgram(program);

    glUniformMatrix4fv(
        uProjectionLoc,
        1,
        GL_FALSE,
        projection
    );
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

typedef struct {
    vec2 pos;
    vec2 uv;
    kcolor color;
} kvertex;

typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint program;
    GLint uProjectionLoc;
    float projection[16];
} krenderer;

krenderer* render_init() {
    krenderer *renderer = malloc(sizeof(krenderer));

    // Генерируем шейдеры и загружаем программу
    GLuint v = compile_shader(GL_VERTEX_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.vert");
    GLuint f = compile_shader(GL_FRAGMENT_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.frag");

    renderer->program = glCreateProgram();
    glAttachShader(renderer->program, v);
    glAttachShader(renderer->program, f);
    glLinkProgram(renderer->program);

    renderer->uProjectionLoc = glGetUniformLocation(renderer->program, "uProjection");

    glDeleteShader(v);
    glDeleteShader(f);

    // Генерируем VAO VBO и включаем атрибуты вертексов
    glGenVertexArrays(1, &renderer->vao);
    glBindVertexArray(renderer->vao);

    glGenBuffers(1, &renderer->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);

    // 0. XY-Координаты
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, pos));
    glEnableVertexAttribArray(0);
    // 1. UV-Координаты
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, uv));
    glEnableVertexAttribArray(1);
    // 2. Цвет
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, color));
    glEnableVertexAttribArray(2);

    return renderer;
}

void render_scene(krenderer *renderer, kscene *scene) {
    kvertex *vertices;
    int *indices;

    // Проходим по объектам сцены
    for (int i = 0; i < scene->object_count; ++i) {
        // Формируем вершины и треугольники из объектов
        //build_quad(scene->objects[i]);
    }

    // Обновляем буффер новыми данными
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    //glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_DYNAMIC_DRAW);

    // Отрисовка с помощью программы
    glUseProgram(renderer->program);

    glUniformMatrix4fv(
        renderer->uProjectionLoc,
        1,
        GL_FALSE,
        renderer->projection
    );
    glBindVertexArray(renderer->vao);
    //glDrawElements();
    //glDrawArrays(GL_TRIANGLES, 0, 3);

}

void build_quad(kobject *object) {
    object->rotation;
    object->size;
}