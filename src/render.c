#include <kengine/render.h>

#include <stdlib.h>
#include <string.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

static char* load_shader(const char *filename) {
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

void load_texture(const char *filename, unsigned char **data, int *width, int *height) {
    int channels;

    *data = stbi_load(
        filename,
        width,
        height,
        &channels,
        4
    );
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

static void build_from_sprite(kscene *scene, kvertex *vertices, GLuint *indices, unsigned int *index_count, unsigned int *vertex_count);

GLuint t; // ВРЕМЕННо
krenderer* render_init() {
    krenderer *renderer = malloc(sizeof(krenderer));

    // Генерируем шейдеры и загружаем программу
    GLuint v = compile_shader(GL_VERTEX_SHADER, "shaders/basic.vert");
    GLuint f = compile_shader(GL_FRAGMENT_SHADER, "shaders/basic.frag");

    renderer->program = glCreateProgram();
    glAttachShader(renderer->program, v);
    glAttachShader(renderer->program, f);
    glLinkProgram(renderer->program);

    glDeleteShader(v);
    glDeleteShader(f);

    // Генерируем VAO VBO EBO
    glGenBuffers(1, &renderer->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);

    glGenBuffers(1, &renderer->ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    
    glGenVertexArrays(1, &renderer->vao);
    glBindVertexArray(renderer->vao);

    // Загружаем текстуры
    int twidth, theight;
    unsigned char *tdata;
    load_texture("textures/texture.png", &tdata, &twidth, &theight);

    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, twidth, theight, 0, GL_RGBA, GL_UNSIGNED_BYTE, tdata);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(tdata);

    // Определяем юниформ переменную матрицы проекции
    renderer->uProjectionLoc = glGetUniformLocation(renderer->program, "uProjection");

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

void render_update_tmatrix(krenderer *renderer, kscene *scene) {
    vec2 size = scene->camera.size;
    vec2 pos = scene->camera.position;
    // Генерируем матрицу ортографической проекции
    float projection[16] = {
        2.0f / size.x,                       0,                                            0, 0,
        0,                                   2.0f / size.y,                                0, 0,
        0,                                   0,                                           -1, 0,
        (2.0f * -pos.x) / size.x,            (2.0f * -pos.y) / size.y,                     0, 1
    };
    memcpy(renderer->projection, projection, sizeof(projection));
}

void render_scene(krenderer *renderer, kscene *scene) {
    kvertex *vertices = malloc(sizeof(kvertex) * scene->sprite_count * 4);
    GLuint *indices = malloc(6 * sizeof(GLuint) * scene->sprite_count);
    unsigned int vertex_count = 0;
    unsigned int index_count = 0;

    build_from_sprite(scene, vertices, indices, &index_count, &vertex_count);

    // Отрисовка с помощью программы
    glUseProgram(renderer->program);

    // Обновляем буффер новыми данными
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kvertex) * vertex_count, vertices, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * index_count, indices, GL_DYNAMIC_DRAW);

    free(vertices);
    free(indices);

    // Текстуры
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, t);
    GLuint tLoc = glGetUniformLocation(renderer->program, "uTexture");
    glUniform1i(tLoc, 0);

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

        // Формируем вершины и треугольники из спрайтов
        // x0 y0
        vertices[*vertex_count].position = (vec2){  sprite->position.x - 0.5f * sprite->size.x, 
                                                    sprite->position.y - 0.5f * sprite->size.y };
        vertices[*vertex_count].color = COLOR_RED;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 0.0f };
        (*vertex_count)++;
        // x0 y1
        vertices[*vertex_count].position = (vec2){  sprite->position.x - 0.5f * sprite->size.x, 
                                                    sprite->position.y + 0.5f * sprite->size.y };
        vertices[*vertex_count].color = COLOR_GREEN;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 1.0f };
        (*vertex_count)++;
        // x1 y0
        vertices[*vertex_count].position = (vec2){  sprite->position.x + 0.5f * sprite->size.x, 
                                                    sprite->position.y - 0.5f * sprite->size.y };
        vertices[*vertex_count].color = COLOR_BLUE;
        vertices[*vertex_count].uv = (vec2){ 1.0f, 0.0f };
        (*vertex_count)++;
        // x1 y1
        vertices[*vertex_count].position = (vec2){  sprite->position.x + 0.5f * sprite->size.x, 
                                                    sprite->position.y + 0.5f * sprite->size.y };
        vertices[*vertex_count].color = COLOR_CYAN;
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