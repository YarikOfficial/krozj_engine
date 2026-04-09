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

krenderer* render_init() {
    krenderer *renderer = malloc(sizeof(krenderer));

    static float projection[16] = {
            2.0f / 640,  0,           0, 0,
            0,          -2.0f / 480,  0, 0,
           -1,           1,           1, 0,
            0,           0,           0, 1
        };
    for (int i = 0; i < 16; ++i) {
        renderer->projection[i] = projection[i];
    }

    // Генерируем шейдеры и загружаем программу
    GLuint v = compile_shader(GL_VERTEX_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.vert");
    GLuint f = compile_shader(GL_FRAGMENT_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.frag");

    renderer->program = glCreateProgram();
    glAttachShader(renderer->program, v);
    glAttachShader(renderer->program, f);
    glLinkProgram(renderer->program);

    glDeleteShader(v);
    glDeleteShader(f);

    renderer->uProjectionLoc = glGetUniformLocation(renderer->program, "uProjection");

    // Генерируем VAO VBO EBO
    glGenBuffers(1, &renderer->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);

    glGenBuffers(1, &renderer->ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    
    glGenVertexArrays(1, &renderer->vao);
    glBindVertexArray(renderer->vao);

    // Включаем атрибуты
    // 0. XY-Координаты
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, position));
    glEnableVertexAttribArray(0);
    // 1. UV-Координаты
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, uv));
    glEnableVertexAttribArray(1);
    // 2. Цвет
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, color));
    glEnableVertexAttribArray(2);

    return renderer;
}
void build_from_sprite(kscene *scene, kvertex *vertices, GLuint *indices, unsigned int *index_count, unsigned int *vertex_count);

void render_scene(krenderer *renderer, kscene *scene) {
    kvertex *vertices = malloc(sizeof(kvertex) * scene->sprite_count * 4);
    GLuint *indices = malloc(6 * sizeof(GLuint) * scene->sprite_count);
    unsigned int vertex_count = 0;
    unsigned int index_count = 0;

    build_from_sprite(scene, vertices, indices, &index_count, &vertex_count);

    //printf("sprites %d vertices %d indices %d\n", scene->sprite_count, vertex_count, index_count);

    // Обновляем буффер новыми данными
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kvertex) * vertex_count, vertices, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * index_count, indices, GL_DYNAMIC_DRAW);

    // Отрисовка с помощью программы
    glUseProgram(renderer->program);

    // Матрица перевода из координат в clip-space
    glUniformMatrix4fv(
        renderer->uProjectionLoc,
        1,
        GL_FALSE,
        renderer->projection
    );

    glBindVertexArray(renderer->vao);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
}

void build_from_sprite(kscene *scene, kvertex *vertices, GLuint *indices, unsigned int *index_count, unsigned int *vertex_count) {
    *vertex_count = 0;
    *index_count = 0;
    // Проходим по спрайтам сцены
    for (int i = 0; i < scene->sprite_count; ++i) {
        ksprite *sprite = scene->sprites[i];
        kcolor white = (kcolor){ 1.0f, 1.0f, 1.0f, 1.0f };

        // Формируем вершины и треугольники из спрайтов
        // x0 y0
        vertices[*vertex_count].position = sprite->position;
        vertices[*vertex_count].color = white;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 0.0f };
        (*vertex_count)++;
        // x0 y1
        vertices[*vertex_count].position = (vec2){ sprite->position.x, sprite->position.y + sprite->size.y };
        vertices[*vertex_count].color = white;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 1.0f };
        (*vertex_count)++;
        // x1 y0
        vertices[*vertex_count].position = (vec2){ sprite->position.x + sprite->size.x, sprite->position.y };
        vertices[*vertex_count].color = white;
        vertices[*vertex_count].uv = (vec2){ 1.0f, 0.0f };
        (*vertex_count)++;
        // x1 y1
        vertices[*vertex_count].position = (vec2){ sprite->position.x + sprite->size.x, sprite->position.y + sprite->size.y };
        vertices[*vertex_count].color = white;
        vertices[*vertex_count].uv = (vec2){ 1.0f, 1.0f };
        (*vertex_count)++;

        unsigned int base = 4 * i;
        indices[(*index_count)++] = base;     //00
        indices[(*index_count)++] = base + 1; //01
        indices[(*index_count)++] = base + 3; //11
        indices[(*index_count)++] = base;     //00
        indices[(*index_count)++] = base + 2; //10
        indices[(*index_count)++] = base + 3; //11
    }
}