#pragma once

#include "core.h"

window* window_create(const char *title, int width, int heigth);

int window_swap(window *w);

void window_destroy(window *w);