# METADATA
cmake_minimum_required(VERSION 3.20)
project(Kengine LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# OPTIONS
option(TRACY "Enable Tracy" OFF)
option(ASAN "Enable AddressSanitizer" OFF)

# COMPILE OPTIONS
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    $<$<CONFIG:Debug>:-ggdb>
    $<$<CONFIG:Debug>:-O0>
    $<$<CONFIG:Release>:-O3>
    $<$<CONFIG:Release>:-DNDEBUG>
)

# OpenGL
find_package(OpenGL REQUIRED)

# SUBMODULES
add_subdirectory(external/glfw)
add_subdirectory(external/tracy)
add_subdirectory(external/cimgui)

# KENGINE
add_library(kengine STATIC
    src/kengine/collision.c
    src/kengine/entity.c
    src/kengine/imgui_layer.c
    src/kengine/glfw_callbacks.c
    src/kengine/kengine.c
    src/kengine/renderer.c
    src/kengine/scene.c
    src/kengine/window.c

    external/cimgui/imgui/backends/imgui_impl_glfw.cpp
    external/cimgui/imgui/backends/imgui_impl_opengl3.cpp

    src/glad/gl.c
)
target_link_libraries(kengine 
    PRIVATE
        glfw
        OpenGL::GL
        cimgui
)
target_include_directories(kengine 
    PUBLIC
        include
        external/glfw/include
        external/cimgui
        external/cimgui/imgui
        external/cimgui/imgui/backends
)
target_compile_definitions(kengine PRIVATE
    CIMGUI_USE_GLFW
    CIMGUI_USE_OPENGL3
)

# TEST TARGET
add_executable(ktest tests/tests.c)
target_link_libraries(ktest kengine)

# SANDBOX TARGET
add_executable(ksandbox sandbox/gravity_grid.c)
target_link_libraries(ksandbox kengine)

# ASAN OPTION
function(enable_asan target)
    if(ASAN)
        target_compile_options(${target} PRIVATE
            -fsanitize=address
            -fno-omit-frame-pointer
        )
        target_link_options(${target} PRIVATE
            -fsanitize=address
        )
    endif()
endfunction()

enable_asan(kengine)
enable_asan(ksandbox)
enable_asan(ktest)

# TRACY OPTION
if(TRACY)
    set(TRACY_ENABLE ON CACHE BOOL "Enable Tracy profiling" FORCE)
    target_link_libraries(kengine PUBLIC Tracy::TracyClient)

    set(TRACY_PROFILER
        ${CMAKE_SOURCE_DIR}/external/tracy/profiler/build/tracy-profiler
    )

    add_custom_target(tracy-profiler
        COMMAND ${TRACY_PROFILER}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
endif()
