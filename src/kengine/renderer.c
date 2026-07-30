#include <kengine/renderer.h>
#include <kengine/entity.h>
#include <kengine/scene.h>

//#define STBI_ONLY_PNG
#define STBI_NO_BMP
#define STBI_NO_PSD
#define STBI_NO_TGA
#define STBI_NO_GIF
#define STBI_NO_HDR
#define STBI_NO_PIC
#define STBI_NO_PNM
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

static char* load_shader(const char *filename);
static GLuint compile_shader(GLenum type, const char* src);
static void attributes_init(krenderer *r);
static void buffers_init(krenderer *r);
static void program_init(krenderer *r);
static void framebuffer_init(krenderer *r);
static void draw_entities(ktexture_manager *tm, krenderer *r, kscene *s, float alpha);
static void build_from_entities(kecs *ecs, kentity *entities, int entity_count, float alpha, kvertex *vertices, GLuint *indices, unsigned int *index_count, unsigned int *vertex_count);

krenderer* renderer_init() {
    krenderer *r = calloc(1, sizeof(krenderer));

    // Включаем полупрозрачность
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    // Генерируем фреймбуфер
    framebuffer_init(r);
    // Генерируем шейдеры и загружаем программу
    program_init(r);
    // Генерируем VAO VBO EBO
    buffers_init(r);
    // Генерируем атрибуты
    attributes_init(r);

    return r;
}

void renderer_shutdown(krenderer *r){
    glDeleteFramebuffers(1, &r->fbo);
    glDeleteBuffers(1, &r->vbo);
    glDeleteBuffers(1, &r->ebo);
    glDeleteVertexArrays(1, &r->fbo);
    free(r);
}

void renderer_draw(ktexture_manager *tm, krenderer *r, kscene *s, float alpha) {
    // Рисуем в фреймбуфер (Pass 1)
    glBindFramebuffer(GL_FRAMEBUFFER, r->fbo);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glBindVertexArray(r->vao);
    draw_entities(tm, r, s, alpha);

    // Рисуем в окно (Pass 2)
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, r->screen_texture);

    glUseProgram(r->screen_program);
    glUniform1f( // Время
        r->screen_u_time_loc,
        s->update_time
    );

    glBindVertexArray(r->screen_vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void renderer_update_screen_texture(krenderer *r, int width, int height) {
    glBindTexture(GL_TEXTURE_2D, r->screen_texture);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        NULL
    );
    glBindTexture(GL_TEXTURE_2D, 0);
}

void renderer_update_2Dmatrix(krenderer *r, kscene *s) {
    vec3 position = s->camera.position;
    vec2 size = s->camera.size;
    float far = s->camera.far;
    float near = s->camera.near;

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
    memcpy(r->projection, projection, sizeof(projection));
}

GLuint renderer_load_texture(ktexture_manager *tm, const char* path) {
    // Проверяем наличие в менеджере текстур
    for (int i = 0; i < tm->texture_count; ++i) {
        if (strcmp(path, tm->textures[i].path) == 0) {
            return tm->textures[i].id;       
        }
    }

    if (tm->texture_count + 1 >= RENDERER_TEXTURE_LIMIT)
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

    glTexImage2D(
        GL_TEXTURE_2D, 
        0, 
        GL_RGBA, 
        width, 
        height, 
        0, 
        GL_RGBA, 
        GL_UNSIGNED_BYTE, 
        data
    );
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    // Добавляем запись в менеджер
    ktexture *texture = &tm->textures[tm->texture_count];
    texture->width = width;
    texture->height = height;
    texture->id = t;
    texture->path = malloc(strlen(path) + 1);
    strcpy(texture->path, path);
    tm->texture_count++;

    return t;
}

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

static void framebuffer_init(krenderer *r) {
    // Постпроцессинг шейдеры
    {
        GLuint v = compile_shader(GL_VERTEX_SHADER, "shaders/screen.vert");
        GLuint f = compile_shader(GL_FRAGMENT_SHADER, "shaders/screen.frag");

        r->screen_program = glCreateProgram();
        glAttachShader(r->screen_program, v);
        glAttachShader(r->screen_program, f);
        glLinkProgram(r->screen_program);

        glDeleteShader(v);
        glDeleteShader(f);

        // Время
        r->screen_u_time_loc = glGetUniformLocation(r->screen_program, "uTime");
    }

    // Создаем буфер
    glGenFramebuffers(1, &r->fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, r->fbo);

    {
        // Создаем текстуру
        glGenTextures(1, &r->screen_texture);
        glBindTexture(GL_TEXTURE_2D, r->screen_texture);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA,
            CAMERA_DEFAULT_WIDTH,
            CAMERA_DEFAULT_HEIGHT,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            NULL
        );

        // Выставляем параметры текстуры
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        // Присоединяем текстуру к буферу
        glFramebufferTexture2D(
            GL_FRAMEBUFFER, 
            GL_COLOR_ATTACHMENT0, 
            GL_TEXTURE_2D, 
            r->screen_texture, 
            0
        );  
    }

    // FULLSCREEN QUAD
    {
        // Создаем VAO
        glGenVertexArrays(1, &r->screen_vao);
        glBindVertexArray(r->screen_vao);

        // Создаем VBO
        glGenBuffers(1, &r->screen_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, r->screen_vbo);
        kscreen_vertex v[6];
        v[0] = (kscreen_vertex){.position={-1, -1}, .uv = {0, 0}};
        v[1] = (kscreen_vertex){.position={1, -1}, .uv = {1, 0}};
        v[2] = (kscreen_vertex){.position={1, 1}, .uv = {1, 1}};
        v[3] = (kscreen_vertex){.position={-1, -1}, .uv = {0, 0}};
        v[4] = (kscreen_vertex){.position={1, 1}, .uv = {1, 1}};
        v[5] = (kscreen_vertex){.position={-1, 1}, .uv = {0, 1}};
        glBufferData(
            GL_ARRAY_BUFFER, 
            sizeof(kscreen_vertex) * 6, 
            v, 
            GL_STATIC_DRAW
        );

        // Включаем атрибуты
        // 0. XY-Координаты
        glVertexAttribPointer(
            0, 
            2, 
            GL_FLOAT, 
            GL_FALSE, 
            sizeof(kscreen_vertex), 
            (void*)offsetof(kscreen_vertex, position)
        );
        glEnableVertexAttribArray(0);
        // 1. UV-Координаты
        glVertexAttribPointer(
            1, 
            2, 
            GL_FLOAT, 
            GL_FALSE, 
            sizeof(kscreen_vertex), 
            (void*)offsetof(kscreen_vertex, uv)
        );
        glEnableVertexAttribArray(1);
    }

    // Отвязываемся
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

static void program_init(krenderer *r) {
    GLuint v = compile_shader(GL_VERTEX_SHADER, "shaders/basic.vert");
    GLuint f = compile_shader(GL_FRAGMENT_SHADER, "shaders/basic.frag");

    r->program = glCreateProgram();
    glAttachShader(r->program, v);
    glAttachShader(r->program, f);
    glLinkProgram(r->program);

    glDeleteShader(v);
    glDeleteShader(f);
}

static void buffers_init(krenderer *r) {
    // VAO (Инструкция по чтению VBO)
    glGenVertexArrays(1, &r->vao);
    glBindVertexArray(r->vao);

    // VBO (Данные о вертексах)
    glGenBuffers(1, &r->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, r->vbo);

    // EBO (Треугольники из индексов)
    glGenBuffers(1, &r->ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r->ebo);
}

static void attributes_init(krenderer *r) {
    // Определяем юниформ переменную матрицы проекции
    r->u_projection_loc = glGetUniformLocation(r->program, "uProjection");
    
    // Даем время
    r->u_time_loc = glGetUniformLocation(r->program, "uTime");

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
}

static void build_from_entities(kecs *ecs, kentity *entities, 
                                int entity_count, float alpha, 
                                kvertex *vertices, GLuint *indices, 
                                unsigned int *index_count, 
                                unsigned int *vertex_count) {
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
        vertices[*vertex_count].position = (vec3){  position_render.x - transform->half_size.x, 
                                                    position_render.y - transform->half_size.y,
                                                    transform->depth };
        vertices[*vertex_count].color = render->color;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 0.0f };
        (*vertex_count)++;
        // x0 y1
        vertices[*vertex_count].position = (vec3){  position_render.x - transform->half_size.x, 
                                                    position_render.y + transform->half_size.y,
                                                    transform->depth };

        vertices[*vertex_count].color = render->color;
        vertices[*vertex_count].uv = (vec2){ 0.0f, 1.0f };
        (*vertex_count)++;
        // x1 y0
        vertices[*vertex_count].position = (vec3){  position_render.x + transform->half_size.x, 
                                                    position_render.y - transform->half_size.y,
                                                    transform->depth };

        vertices[*vertex_count].color = render->color;
        vertices[*vertex_count].uv = (vec2){ 1.0f, 0.0f };
        (*vertex_count)++;
        // x1 y1
        vertices[*vertex_count].position = (vec3){  position_render.x + transform->half_size.x, 
                                                    position_render.y + transform->half_size.y,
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

static void draw_entities(ktexture_manager *tm, krenderer *r, kscene *s, float alpha) {
    // Пройти по спрайтам и разделить по текстурам
    kbatch batches[RENDERER_TEXTURE_LIMIT] = {};
    for (int i = 0; i < tm->texture_count; ++i) {
        batches[i].entities = malloc(s->ecs.entity_count * sizeof(ktransform));
        batches[i].entity_count = 0;
        batches[i].texture_id = tm->textures[i].id;

        for (int r = 0; r < s->ecs.render_count; ++r) {
            // Находим совпадение с текстурой из менеджера
            if (tm->textures[i].id == s->ecs.render[r].texture) {
                kentity entity = s->ecs.render_to_entity[r];
                batches[i].entities[batches[i].entity_count++] = entity;
            }
        }
    }

    // Отрисовать по текстурам
    for (int i = 0; i < tm->texture_count; ++i) {
        if (batches[i].entity_count == 0) continue;

        kvertex *vertices = malloc(sizeof(kvertex) * batches[i].entity_count * 4);
        GLuint *indices = malloc(sizeof(GLuint) * batches[i].entity_count * 6);
        unsigned int vertex_count = 0;
        unsigned int index_count = 0;

        build_from_entities(
            &s->ecs, batches[i].entities, 
            batches[i].entity_count, alpha, 
            vertices, indices, 
            &index_count, &vertex_count
        );

        // Отрисовка с помощью программы
        glUseProgram(r->program);

        // Обновляем буффер новыми данными
        glBindBuffer(GL_ARRAY_BUFFER, r->vbo);
        glBufferData(
            GL_ARRAY_BUFFER, 
            sizeof(kvertex) * vertex_count, 
            vertices, 
            GL_DYNAMIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r->ebo);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER, 
            sizeof(GLuint) * index_count, 
            indices, 
            GL_DYNAMIC_DRAW
        );

        free(vertices);
        free(indices);

        // Текстуры
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, batches[i].texture_id);
        // GLuint tLoc = glGetUniformLocation(r->program, "uTexture");
        // glUniform1i(tLoc, 0);

        // Матрица перевода из координат в clip-space
        glUniformMatrix4fv(
            r->u_projection_loc,
            1,
            GL_FALSE,
            r->projection
        );

        // Время
        glUniform1f(
            r->u_time_loc,
            s->update_time
        );

        glBindVertexArray(r->vao);
        glDrawElements(
            GL_TRIANGLES, 
            index_count, 
            GL_UNSIGNED_INT, 
            0
        );
    }

    for (int i = 0; i < tm->texture_count; ++i) {
        free(batches[i].entities);
    }
}