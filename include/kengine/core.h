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