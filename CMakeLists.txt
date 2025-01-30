cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME OpenGLProject)

project(${PROJECT_NAME})

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add GLFW
add_subdirectory(third_party/glfw)
include_directories(third_party/glfw/include)

# Add GLAD
add_library(glad STATIC third_party/glad/src/glad.c)
target_include_directories(glad PUBLIC third_party/glad/include)

# Add ImGUI
add_library(imgui
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_opengl3.cpp
    third_party/imgui/backends/imgui_impl_glfw.cpp
)
target_include_directories(imgui PUBLIC third_party/imgui third_party/imgui/backends)


include_directories(src)
include_directories(src/rendering)
include_directories(src/graphics_types)
include_directories(src/static)
include_directories(src/legacy)
include_directories(src/light)

include_directories(third_party)
include_directories(
    third_party/imgui
    third_party/imgui/backends
)

# Source files
file(GLOB_RECURSE SOURCES
    "src/*.cpp" "src/*.hpp"
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE imgui)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw glad)
target_include_directories(${PROJECT_NAME} PRIVATE include)

# Platform-specific settings for GLFW
if (WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE opengl32)
elseif (APPLE)
    find_library(COCOA_LIBRARY Cocoa)
    find_library(IOKIT_LIBRARY IOKit)
    find_library(COREVIDEO_LIBRARY CoreVideo)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${COCOA_LIBRARY} ${IOKIT_LIBRARY} ${COREVIDEO_LIBRARY})
elseif (UNIX)
    target_link_libraries(${PROJECT_NAME} PRIVATE GL X11 pthread dl)
endif()

add_custom_target(copy-files ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/res
    ${CMAKE_BINARY_DIR}/res
)