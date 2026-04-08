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

    if (program == 0) {
        GLuint v = compile_shader(GL_VERTEX_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.vert");
        GLuint f = compile_shader(GL_FRAGMENT_SHADER, "/home/yarik/Projects/Code/krozj_engine/shaders/basic.frag");

        program = glCreateProgram();
        glAttachShader(program, v);
        glAttachShader(program, f);
        glLinkProgram(program);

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
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void render_scene(kscene *scene) {
    static GLuint vao = 0;
    static GLuint vbo = 0;

    // Обновляем буффер новыми данными
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    //glBufferData(GL_ARRAY_BUFFER, size, verts, GL_DYNAMIC_DRAW);

    // Отрисовка с помощью программы
    //glUseProgram(program);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void render_object(kobject *object) {
    object->position;
    object->rotation;
    object->size;
}