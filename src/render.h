#pragma once

#include "core.h"

framebuff framebuff_create(int width, int heigth);

framebuff framebuff_draw_pixel(framebuff *fb, vec2 pos);

framebuff framebuff_destroy(framebuff *fb);