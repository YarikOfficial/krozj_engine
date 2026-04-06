#include "kengine.h"
#include <stdio.h>

#define WINDOW_WIDTH  (640)
#define WINDOW_HEIGHT (480)

static GLuint compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);

    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, 1024, NULL, log);
        printf("shader error:\n%s\n", log);
        glDeleteShader(s); // Важно удалить некорректный шейдер!
        return 0; // Возвращаем 0 в случае ошибки компиляции.
    }
    return s;
}


void test_draw_triangle(float verts[], size_t size) {
    static GLuint program = 0;
    static GLuint vao = 0;
    static GLuint vbo = 0;

    if (program == 0) {
        const char *vs =
            "#version 330 core\n"
            "layout(location=0) in vec2 pos;\n"
            "void main(){ gl_Position = vec4(pos,0,1); }\n";

        const char *fs =
            "#version 330 core\n"
            "out vec4 color;\n"
            "void main(){ color = vec4(1,0,0,1); }\n";

        GLuint v = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(v, 1, &vs, NULL);
        glCompileShader(v);

        GLuint f = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(f, 1, &fs, NULL);
        glCompileShader(f);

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

void kengine_update(float dt) {
    static float verts[] = {
        -0.5f, -0.7f,
            0.5f, -0.5f,
            0.0f,  0.5f
    };
    printf("mouse: %d %d %d, fps: %0.1f\n", kengine.mouse_x, kengine.mouse_y, kengine.mouse_down, 1 / dt);
    if (kengine.mouse_down) {
        verts[0] += 0.1f * dt;
    }
    test_draw_triangle(verts, sizeof(verts));
}

int main() {
    kengine_init();

    kengine_create_window("Test", WINDOW_WIDTH, WINDOW_HEIGHT);

    kengine_run();

    kengine_shutdown();

    return 0;
}