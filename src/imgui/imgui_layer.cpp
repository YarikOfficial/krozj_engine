#include <imgui/imgui_layer.h>

#include <GLFW/glfw3.h>
#include <stdio.h>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"


void imgui_init(void* window)
{
    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    ImGui::StyleColorsDark();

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

    ImGui::NewFrame();
}


void imgui_end(void)
{
    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(
        ImGui::GetDrawData()
    );
}


void imgui_shutdown(void)
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();
}

void imgui_test_window(void)
{
    ImGui::Begin("Kengine Debug");

    ImGui::Text("Hello from ImGui!");

    static float value = 0.0f;
    ImGui::SliderFloat("Value", &value, 0.0f, 1.0f);

    if (ImGui::Button("Button"))
    {
        printf("Clicked!\n");
    }

    ImGui::End();
}
