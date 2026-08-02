#include <kengine/renderer.h>
#include <kengine/entity.h>
#include <kengine/scene.h>

#define STBI_NO_BMP
#define STBI_NO_PSD
#define STBI_NO_TGA
#define STBI_NO_GIF
#define STBI_NO_HDR
#define STBI_NO_PIC
#define STBI_NO_PNM
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

static void draw_scene(krenderer *r, kscene *s, float alpha);
static void draw_screenquad(GLuint fbo, GLuint vao, GLuint *texture_input, 
                            GLuint texture_input_count, kshader *shader,
                            ku_custom *u_custom);
static void draw_postprocessing(krenderer *r);
static char* load_shader(const char *filename);
static GLuint compile_shader(GLenum type, const char* src);
static void scene_mesh_init(krenderer *r);
static void scene_pass_init(krenderer *r);
static void postprocess_mesh_init(krenderer *r);
static void build_entity_quad(kscene *s, kentity e, float alpha, 
                              kvertex *vertices, GLuint *indices);
static void u_custom_apply(ku_custom *uc);

// RENDERER FLOW
krenderer* renderer_init() {
    krenderer *r = calloc(1, sizeof(krenderer));

    // Настройки
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    // Загружаем стандартные ресурсы
    renderer_load_texture(r, "textures/default.png");
    renderer_load_shader(r, "shaders/sprite/default.vert", "shaders/sprite/default.frag");
    r->final_shader = renderer_load_shader(r, "shaders/screen/default.vert", "shaders/screen/default.frag");

    // Инициализация
    scene_mesh_init(r);
    scene_pass_init(r);

    postprocess_mesh_init(r);

    return r;
}

void renderer_shutdown(krenderer *r) {
    for (int t = 0; t < r->textures.count; ++t) {
        free(r->textures.array[t].path);
    }
    for (int t = 0; t < r->shaders.count; ++t) {
        free(r->shaders.array[t].path_fragment);
        free(r->shaders.array[t].path_vertex);
    }
    free(r);
}

void renderer_frame(krenderer *r, kscene *s, float alpha) {
    draw_scene(r, s, alpha);

    draw_postprocessing(r);
}

kindex_pass renderer_add_postprocess_pass(krenderer *r,
                                  const char *vertex_path,
                                  const char *fragment_path,
                                  GLuint *texture_input,
                                  uint8_t texture_input_count,
                                  GLuint *texture_output,
                                  uint8_t texture_output_count) 
{
    if (r->postprocess_pass_count >= RENDERER_PASS_LIMIT) 
        return INVALID_INDEX;

    uint32_t s = renderer_load_shader(r, vertex_path, fragment_path);
    if (!s) return INVALID_INDEX;

    // Выбираем слот постпроцесса
    int idx = r->postprocess_pass_count++;
    krender_pass *p = &r->postprocess_passes[idx];

    // Выставляем входные текстуры
    for (int i = 0; i < texture_input_count; ++i) {
        p->texture_input[i] = texture_input[i];

        char name[32];
        sprintf(name, "uTexture%d", i);

        kshader *shader = &r->shaders.array[s];
        shader->u_texture_loc[i] = glGetUniformLocation(shader->program, name);
    }
    p->texture_input_count = texture_input_count;
    
    // Выставляем шейдер
    p->shader = s;

    // Создаем буфер
    glGenFramebuffers(1, &p->fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, p->fbo);

    // Создаем текстуру
    for (int i = 0; i < texture_output_count; ++i) {
        glGenTextures(1, &p->texture_output[i]);
        glBindTexture(GL_TEXTURE_2D, p->texture_output[i]);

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
            GL_COLOR_ATTACHMENT0 + i, 
            GL_TEXTURE_2D, 
            p->texture_output[i], 
            0
        );

        // Выводим выходы обратно
        texture_output[i] = p->texture_output[i];
    }
    p->texture_output_count = texture_output_count;

    // Отвязываемся
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    return idx;
}

// RENDERER LOADING
kindex_texture renderer_load_texture(krenderer *r, const char* path) {
    // Проверяем наличие в менеджере текстур
    for (int idx = 0; idx < r->textures.count; ++idx)
        if (strcmp(path, r->textures.array[idx].path) == 0)
            return idx;       

    if (r->textures.count >= RENDERER_TEXTURE_LIMIT) return 0;

    // Загружаем текстуры
    stbi_set_flip_vertically_on_load(1);
    int width = 0, height = 0, channels = 0;
    unsigned char *data = stbi_load(path, &width, &height, &channels, 4);
    if (!data) {
        printf("failed to load texture: %s\n", path);
        return 0;
    }

    // Создаем буфер
    GLuint buf;
    glGenTextures(1, &buf);
    glBindTexture(GL_TEXTURE_2D, buf);

    // Загружаем текстуру в буфер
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

    stbi_image_free(data);

    // Задаем фильтрацию текстуры
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Добавляем запись в менеджер
    uint32_t idx = r->textures.count++;
    ktexture *t = &r->textures.array[idx];
    t->width = width;
    t->height = height;
    t->id = buf;
    t->path = malloc(strlen(path) + 1);
    strcpy(t->path, path);

    return idx;
}

kindex_shader renderer_load_shader(krenderer *r, const char* path_vertex, const char* path_fragment) {
    // Проверяем наличие в менеджере шейдеров
    for (int idx = 0; idx < r->shaders.count; ++idx)
        if (strcmp(path_fragment, r->shaders.array[idx].path_fragment) == 0 &&
            strcmp(path_vertex, r->shaders.array[idx].path_vertex) == 0)
            return idx;       

    if (r->shaders.count >= RENDERER_SHADER_LIMIT)
        return 0;

    // Создаем программу
    GLuint p = glCreateProgram();

    GLuint v = compile_shader(GL_VERTEX_SHADER, path_vertex);
    GLuint f = compile_shader(GL_FRAGMENT_SHADER, path_fragment);

    if (!v || !f) return 0;

    glAttachShader(p, v);
    glAttachShader(p, f);
    glLinkProgram(p);

    glDeleteShader(v);
    glDeleteShader(f);
    
    // Создаем запись
    uint32_t idx = r->shaders.count++;
    kshader *s = &r->shaders.array[idx];
    s->program = p;
    s->path_fragment = malloc(strlen(path_fragment) + 1);
    s->path_vertex = malloc(strlen(path_vertex) + 1);
    strcpy(s->path_vertex, path_vertex);
    strcpy(s->path_fragment, path_fragment);

    // Создаем локации
    s->u_time_loc = glGetUniformLocation(s->program, "uTime");
    s->u_texture_loc[0] = glGetUniformLocation(s->program, "uTexture0");
    s->u_projection_loc = glGetUniformLocation(s->program, "uProjection");
    
    return idx;
}

void renderer_uniform_create(krenderer *r, kindex_shader s, ku_custom *u_custom, const char *name) {
    for (int i = 0; i < u_custom->count; ++i) {
        if (strcmp(u_custom->array[i].name, name) == 0) {
            return;
        }
    }
    if (u_custom->count >= RENDERER_U_CUSTOM_LIMIT)
        return;
    
    kuniform *u = &u_custom->array[u_custom->count++];
    strncpy(u->name, name, RENDERER_U_NAME_LIMIT);

    kshader *shader = &r->shaders.array[s];
    u->location = glGetUniformLocation(shader->program, name);
}

void renderer_uniform_set(ku_custom *u_custom, const char *name, ku_value value) {
    for (int i = 0; i < u_custom->count; ++i) {
        kuniform *u = &u_custom->array[i];
        if (strcmp(u->name, name) == 0) {
            u->value = value;
            break;
        }
    }
}

// RENDERER RESIZE
void renderer_resize_framebuffer(krenderer *r, int width, int height) {
    glBindTexture(GL_TEXTURE_2D, r->scene_pass.texture_output[0]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    
    for (int i = 0; i < r->postprocess_pass_count; ++i)
    for (int j = 0; j < r->postprocess_passes[i].texture_output_count; ++j) {
        glBindTexture(GL_TEXTURE_2D, r->postprocess_passes[i].texture_output[j]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                    GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    }

    // Отвязываемся 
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

// STATICS
static void draw_scene(krenderer *r, kscene *s, float alpha) {
    // Подвязываемся
    glBindFramebuffer(GL_FRAMEBUFFER, r->scene_pass.fbo);
    glBindVertexArray(r->scene_mesh.vao);
    glActiveTexture(GL_TEXTURE0);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Проходим по всем рисуемым энтити
    for (int i = 0; i < s->ecs.render_count; ++i) {
        kvertex vertices[4];
        GLuint indices[6];

        krender *er = &s->ecs.render[i];
        kentity e = s->ecs.render_to_entity[i];

        // Считаем вертексы и индексы для буферов
        build_entity_quad(s, e, alpha, vertices, indices);

        // Подключаем шейдер нужного энтити
        glUseProgram(r->shaders.array[er->shader].program);

        // Обновляем VBO
        glBindBuffer(GL_ARRAY_BUFFER, r->scene_mesh.vbo);
        glBufferData(
            GL_ARRAY_BUFFER, 
            sizeof(kvertex) * 4, 
            vertices, 
            GL_DYNAMIC_DRAW
        );

        // Обновляем EBO
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r->scene_mesh.ebo);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER, 
            sizeof(GLuint) * 6, 
            indices, 
            GL_DYNAMIC_DRAW
        );

        // Подключаем текстуру энтити
        glBindTexture(GL_TEXTURE_2D, r->textures.array[er->texture].id);
        glUniform1i(r->shaders.array[er->shader].u_texture_loc[0], 0);

        // Передаем матрицу перевода из координат в clip-space
        glUniformMatrix4fv(
            r->shaders.array[er->shader].u_projection_loc,
            1,
            GL_FALSE,
            r->projection
        );

        // Передаем время
        glUniform1f(
            r->shaders.array[er->shader].u_time_loc,
            s->update_time
        );

        // Обновляем входные параметры
        ku_custom *uc = &er->u_custom;
        u_custom_apply(uc);

        // Рисуем
        glDrawElements(
            GL_TRIANGLES, 
            6, 
            GL_UNSIGNED_INT, 
            0
        );
    }
}

static void draw_screenquad(GLuint fbo, GLuint vao, GLuint *texture_input, 
                            GLuint texture_input_count, kshader *shader,
                            ku_custom *u_custom)
{
    // Подключаем фреймбуфер
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Заполняем текстуры
    for (int i = 0; i < texture_input_count; ++i) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, texture_input[i]);
    }
    // Подключаем шейдер
    glUseProgram(shader->program);
    glBindVertexArray(vao);
    // Обновляем входные данные
    u_custom_apply(u_custom);
    // Обновляем входные ссылки на текстуры
    for (int i = 0; i < texture_input_count; ++i) {
        glUniform1i(shader->u_texture_loc[i], i);
    }
    // Отрисовываем
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

static void draw_postprocessing(krenderer *r) {
    // Проходим по постпроцессинг{у
    if (r->postprocess_pass_count > 0) {
        for (int i = 0; i < r->postprocess_pass_count; ++i) {
            draw_screenquad(
                r->postprocess_passes[i].fbo,
                r->postprocess_mesh.vao, 
                r->postprocess_passes[i].texture_input, 
                r->postprocess_passes[i].texture_input_count, 
                &r->shaders.array[r->postprocess_passes[i].shader],
                &r->postprocess_passes[i].u_custom
            );
        }
        // Финальная отрисовка на экран
        draw_screenquad(
            0,
            r->postprocess_mesh.vao, 
            r->postprocess_passes[r->postprocess_pass_count - 1].texture_output, 
            r->postprocess_passes[r->postprocess_pass_count - 1].texture_output_count, 
            &r->shaders.array[r->final_shader],
            &r->postprocess_passes[r->postprocess_pass_count - 1].u_custom
        );
    }
    else {
        // Рисуем напрямую без постпроцессинга
        draw_screenquad(
            0,
            r->postprocess_mesh.vao, 
            r->scene_pass.texture_output, 
            r->scene_pass.texture_output_count,
            &r->shaders.array[r->final_shader],
            &r->scene_pass.u_custom
        );
    }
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

static void scene_mesh_init(krenderer *r) {
    // VAO
    glGenVertexArrays(1, &r->scene_mesh.vao);
    glBindVertexArray(r->scene_mesh.vao);
    // VBO
    glGenBuffers(1, &r->scene_mesh.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, r->scene_mesh.vbo);
    // EBO
    glGenBuffers(1, &r->scene_mesh.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r->scene_mesh.ebo);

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

    // Отвязываемся
    glBindVertexArray(0);
}

static void scene_pass_init(krenderer *r) {
    krender_pass *p = &r->scene_pass;

    // Не имеет своего шейдера
    p->shader = -1;

    // Не имеет входных текстур, одна выходная текстура
    p->texture_input_count = 0;
    p->texture_output_count = 1;

    // Создаем буфер
    glGenFramebuffers(1, &p->fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, p->fbo);

    // Создаем текстуру
    glGenTextures(1, &p->texture_output[0]);
    glBindTexture(GL_TEXTURE_2D, p->texture_output[0]);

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
        p->texture_output[0], 
        0
    );  

    // Отвязываемся
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

static void postprocess_mesh_init(krenderer *r) {
    // VAO
    glGenVertexArrays(1, &r->postprocess_mesh.vao);
    glBindVertexArray(r->postprocess_mesh.vao);
    // VBO
    glGenBuffers(1, &r->postprocess_mesh.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, r->postprocess_mesh.vbo);
    kpostprocess_vertex v[4];
    v[0] = (kpostprocess_vertex){.position={-1, -1}, .uv = {0, 0}};
    v[1] = (kpostprocess_vertex){.position={1, -1}, .uv = {1, 0}};
    v[2] = (kpostprocess_vertex){.position={1, 1}, .uv = {1, 1}};
    v[3] = (kpostprocess_vertex){.position={-1, 1}, .uv = {0, 1}};
    glBufferData(
        GL_ARRAY_BUFFER, 
        sizeof(kpostprocess_vertex) * 4, 
        v, 
        GL_STATIC_DRAW
    );
    // EBO
    GLuint indices[6] = {0, 1, 2, 2, 3, 0};
    glGenBuffers(1, &r->postprocess_mesh.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r->postprocess_mesh.ebo);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER, 
        sizeof(GLuint) * 6, 
        indices, 
        GL_STATIC_DRAW
    );

    // Включаем атрибуты
    // 0. XY-Координаты
    glVertexAttribPointer(
        0, 
        2, 
        GL_FLOAT, 
        GL_FALSE, 
        sizeof(kpostprocess_vertex), 
        (void*)offsetof(kpostprocess_vertex, position)
    );
    glEnableVertexAttribArray(0);
    // 1. UV-Координаты
    glVertexAttribPointer(
        1, 
        2, 
        GL_FLOAT, 
        GL_FALSE, 
        sizeof(kpostprocess_vertex), 
        (void*)offsetof(kpostprocess_vertex, uv)
    );
    glEnableVertexAttribArray(1);

    // Отвязываемся
    glBindVertexArray(0);
}

void build_entity_quad(kscene *s, kentity e, float alpha, 
                       kvertex *vertices, GLuint *indices) 
{
    ktransform *transform = entity_get_transform(&s->ecs, e);
    krender *render = entity_get_render(&s->ecs, e);

    vec2 position_render = {
        transform->position_previous.x * (1.0 - alpha) + transform->position.x * alpha,
        transform->position_previous.y * (1.0 - alpha) + transform->position.y * alpha
    };

    // Вертексы
    int vertex_count = 0;
    // Формируем вершины и треугольники из спрайтов
    // x0 y0
    vertices[vertex_count].position = (vec3){  position_render.x - transform->half_size.x, 
                                                position_render.y - transform->half_size.y,
                                                transform->depth };
    vertices[vertex_count].color = render->color;
    vertices[vertex_count].uv = (vec2){ 0.0f, 0.0f };
    (vertex_count)++;
    // x0 y1
    vertices[vertex_count].position = (vec3){  position_render.x - transform->half_size.x, 
                                                position_render.y + transform->half_size.y,
                                                transform->depth };

    vertices[vertex_count].color = render->color;
    vertices[vertex_count].uv = (vec2){ 0.0f, 1.0f };
    (vertex_count)++;
    // x1 y0
    vertices[vertex_count].position = (vec3){  position_render.x + transform->half_size.x, 
                                                position_render.y - transform->half_size.y,
                                                transform->depth };

    vertices[vertex_count].color = render->color;
    vertices[vertex_count].uv = (vec2){ 1.0f, 0.0f };
    (vertex_count)++;
    // x1 y1
    vertices[vertex_count].position = (vec3){  position_render.x + transform->half_size.x, 
                                                position_render.y + transform->half_size.y,
                                                transform->depth };

    vertices[vertex_count].color = render->color;
    vertices[vertex_count].uv = (vec2){ 1.0f, 1.0f };
    (vertex_count)++;

    // Индексы
    int index_count = 0;
    unsigned int base = 4 * 0;
    indices[(index_count)++] = base;     //00
    indices[(index_count)++] = base + 1; //01
    indices[(index_count)++] = base + 3; //11
    indices[(index_count)++] = base;     //00
    indices[(index_count)++] = base + 2; //10
    indices[(index_count)++] = base + 3; //11
}

static void u_custom_apply(ku_custom *uc) {
    for (int i = 0; i < uc->count; ++i) {
        kuniform *u = &uc->array[i];
        switch (u->value.type)
        {
        case U_VALUE_1F:
            glUniform1f(u->location, u->value.x);
            break;
        case U_VALUE_2F:
            glUniform2f(u->location, u->value.x, u->value.y);
            break;
        case U_VALUE_3F:
            glUniform3f(u->location, u->value.x, u->value.y, 
                                        u->value.z);
            break;
        case U_VALUE_4F:
            glUniform4f(u->location, u->value.x, u->value.y, 
                                        u->value.z, u->value.w);
            break;
        default: 
            break;
        }
    }
}