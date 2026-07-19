#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void imgui_init(void* window);
void imgui_begin(void);
void imgui_end(void);
void imgui_shutdown(void);
void imgui_test_window(void);

#ifdef __cplusplus
}
#endif