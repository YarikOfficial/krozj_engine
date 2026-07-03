#include <kengine/render.h>
#include <kengine/entity.h>

#define STBI_ONLY_PNG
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

static void build_from_entities(kecs *ecs, kentity *entities, int entity_count, float alpha, kvertex *vertices, GLuint *indices, unsigned int *index_count, unsigned int *vertex_count);

krenderer* render_init() {
    krenderer *renderer = malloc(sizeof(krenderer));

    // Включаем полупрозрачность
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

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

    // Определяем юниформ переменную матрицы проекции
    renderer->uProjectionLoc = glGetUniformLocation(renderer->program, "uProjection");

    // Включаем атрибуты
    // 0. XY-Координаты
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, position));
    glEnableVertexAttribArray(0);
    // 1. UV-Координаты
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, uv));
    glEnableVertexAttribArray(1);
    // 2. Цвет
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(kvertex), (void*)offsetof(kvertex, color));
    glEnableVertexAttribArray(2);

    return renderer;
}

void render_update_2Dmatrix(krenderer *renderer, vec2 size, vec3 position, float far, float near) {
    // Положение мира относительно камеры
    float tx = (2.0f * -position.x) / size.x;
    float ty = (2.0f * -position.y) / size.y;
    float tz = -(far + near) / (far - near);

    // Генерируем матрицу ортографической проекции
    float projection[16] = {
        2.0f / size.x,   0,                 0,                   0,
        0,               2.0f / size.y,     0,                   0,
        0,               0,                -2.0f / (far - near), 0,
        tx,              ty,                tz,                  1
    };
    memcpy(renderer->projection, projection, sizeof(projection));
}

GLuint render_load_texture(ktexture_manager *texture_manager, const char* path) {
    // Проверяем наличие в менеджере текстур
    for (int i = 0; i < texture_manager->texture_count; ++i) {
        if (strcmp(path, texture_manager->textures[i].path) == 0) {
            return texture_manager->textures[i].id;       
        }
    }

    if (texture_manager->texture_count + 1 >= RENDER_TEXTURE_LIMIT)
        return 0;

    // Загружаем текстуры
    stbi_set_flip_vertically_on_load(1);
    int width = 0, height = 0, channels = 0;
    unsigned char *data = stbi_load(path, &width, &height, &channels, 4);
    if (!data) {
        printf("failed to load texture: %s\n", path);
        return 0;
    }

    GLuint t;
    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    // Добавляем запись в менеджер
    ktexture *texture = &texture_manager->textures[texture_manager->texture_count];
    texture->width = width;
    texture->height = height;
    texture->id = t;
    texture->path = malloc(strlen(path) + 1);
    strcpy(texture->path, path);
    texture_manager->texture_count++;

    return t;
}

void render_entities(krenderer *renderer, ktexture_manager *texture_manager, kecs *ecs, uint32_t entity_count, float alpha) {
    // Пройти по спрайтам и разделить по текстурам
    kbatch batches[RENDER_TEXTURE_LIMIT] = {};
    for (int i = 0; i < texture_manager->texture_count; ++i) {
        batches[i].entities = malloc(entity_count * sizeof(ktransform));
        batches[i].entity_count = 0;
        batches[i].texture_id = texture_manager->textures[i].id;

        for (int r = 0; r < entity_count; ++r) {
            // Находим совпадение с текстурой из менеджера
            if (texture_manager->textures[i].id == ecs->render[r].texture) {
                kentity entity = ecs->render_to_entity[r];
                batches[i].entities[batches[i].entity_count++] = entity;
            }
        }
    }

    // Отрисовать по текстурам
    for (int i = 0; i < texture_manager->texture_count; ++i) {
        if (batches[i].entity_count == 0) continue;

        kvertex *vertices = malloc(sizeof(kvertex) * batches[i].entity_count * 4);
        GLuint *indices = malloc(sizeof(GLuint) * batches[i].entity_count * 6);
        unsigned int vertex_count = 0;
        unsigned int index_count = 0;

        build_from_entities(
            ecs, batches[i].entities, 
            batches[i].entity_count, alpha, 
            vertices, indices, 
            &index_count, &vertex_count);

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
        glBindTexture(GL_TEXTURE_2D, batches[i].texture_id);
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

    for (int i = 0; i < texture_manager->texture_count; ++i) {
        free(batches[i].entities);
    }
}

static void build_from_entities(kecs *ecs, kentity *entities, int entity_count, float alpha, kvertex *vertices, GLuint *indices, unsigned int *index_count, unsigned int *vertex_count) {
    *vertex_count = 0;
    *index_count = 0;
    // Проходим по спрайтам сцены
    for (int i = 0; i < entity_count; ++i) {
        ktransform *transform = entity_get_transform(ecs, entities[i]);
        krender *render = entity_get_render(ecs, entities[i]);

        vec2 position_render = {
            transform->position_previous.x * (1.0 - alpha) + transform->position.x * alpha,
            transform->position_previous.y * (1.0 - alpha) + transform->position.y * alpha
        };

        // Формируем вершины и треугольники из спрайтов
        // x0 y0
        vertices[*vertex_count].position = (vec3){  position_render.x - 0.5f * transform->size.x, 
                                                    position_render.y - 0.5f * transform->size.y,
                                                    transform->depth };
        vertices[*vertex_count].color = render->color;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 0.0f };
        (*vertex_count)++;
        // x0 y1
        vertices[*vertex_count].position = (vec3){  position_render.x - 0.5f * transform->size.x, 
                                                    position_render.y + 0.5f * transform->size.y,
                                                    transform->depth };

        vertices[*vertex_count].color = render->color;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 1.0f };
        (*vertex_count)++;
        // x1 y0
        vertices[*vertex_count].position = (vec3){  position_render.x + 0.5f * transform->size.x, 
                                                    position_render.y - 0.5f * transform->size.y,
                                                    transform->depth };

        vertices[*vertex_count].color = render->color;
        vertices[*vertex_count].uv = (vec2){ 1.0f, 0.0f };
        (*vertex_count)++;
        // x1 y1
        vertices[*vertex_count].position = (vec3){  position_render.x + 0.5f * transform->size.x, 
                                                    position_render.y + 0.5f * transform->size.y,
                                                    transform->depth };

        vertices[*vertex_count].color = render->color;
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
