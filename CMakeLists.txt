cmake_minimum_required(VERSION 3.5)
project(GameEngine)

add_library(entt INTERFACE)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")


include_directories(external/imgui external/imgui/backends)

set(IMGUI_SOURCES
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_demo.cpp
    external/imgui/backends/imgui_impl_sdl3.cpp
    external/imgui/backends/imgui_impl_sdlrenderer3.cpp
)

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
find_package(SDL3_image REQUIRED)

add_executable(GameEngine 
    ./src/main.cpp
    ${IMGUI_SOURCES}
    ./src/engine.cpp
    ./src/texture.cpp
    ./src/worldMap.cpp
    ./src/gameStates.cpp
    ./src/player.cpp
)

target_link_libraries(GameEngine PRIVATE 
  SDL3::SDL3
  SDL3_image::SDL3_image
)
