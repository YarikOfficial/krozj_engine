#pragma once

#include "core.h"

window* window_create(const char *title, int width, int heigth);

void window_reset_input(window *w);

void window_swap(window *w);

void window_pick(window *w);

void window_destroy(window *w);