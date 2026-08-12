#include <kengine/imgui_layer.h>

void imgui_init(void* window)
{
    igCreateContext(NULL);

    igStyleColorsDark(NULL);

    ImGui_ImplGlfw_InitForOpenGL(
        (GLFWwindow*)window,
        true
    );

    ImGui_ImplOpenGL3_Init("#version 330");
}

void imgui_begin(void)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();

    igNewFrame();
}

void imgui_end(void)
{
    igRender();

    ImGui_ImplOpenGL3_RenderDrawData(
        igGetDrawData()
    );
}

void imgui_shutdown(void)
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    igDestroyContext(NULL);
}