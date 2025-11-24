cmake_minimum_required(VERSION 3.5)
project(opengl_evaluation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui)

file(GLOB SRC_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

if(EXISTS ${IMGUI_DIR})
    list(APPEND SRC_FILES
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
    )
    include_directories(${IMGUI_DIR} ${IMGUI_DIR}/backends)
endif()

add_executable(OpenGL ${SRC_FILES})

target_include_directories(OpenGL PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(OpenGL PRIVATE IMGUI_IMPL_OPENGL_LOADER_GLEW)

target_link_libraries(OpenGL PRIVATE glfw GLEW GLU GL)

if(EXISTS ${IMGUI_DIR})
    message(STATUS "ImGui found in ${IMGUI_DIR} -> ImGui sources added to target")
else()
    message(STATUS "ImGui not found in ${IMGUI_DIR}. If you want ImGui, git clone it into external/imgui")
endif()
