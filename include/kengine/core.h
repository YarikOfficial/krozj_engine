#pragma once

#include <stdbool.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

// В этом файле хранятся все общие объекты, 
// А так же ключевые библиотеки

typedef struct {
    float x;
    float y;
} vec2;

typedef struct {
    float r;
    float g;
    float b;
    float a;
} kcolor;

#define COLOR_WHITE ((kcolor){1.0f, 1.0f, 1.0f, 1.0f})
#define COLOR_BLACK ((kcolor){0.0f, 0.0f, 0.0f, 1.0f})
#define COLOR_RED   ((kcolor){1.0f, 0.0f, 0.0f, 1.0f})
#define COLOR_GREEN ((kcolor){0.0f, 1.0f, 0.0f, 1.0f})
#define COLOR_BLUE  ((kcolor){0.0f, 0.0f, 1.0f, 1.0f})