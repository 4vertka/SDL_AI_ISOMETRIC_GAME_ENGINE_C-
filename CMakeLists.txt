cmake_minimum_required(VERSION 3.5)
project(GameEngine)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
find_package(SDL3_image REQUIRED)

add_executable(GameEngine ./src/main.cpp ./src/engine.cpp ./src/texture.cpp ./src/worldMap.cpp)

target_link_libraries(GameEngine PRIVATE 
  SDL3::SDL3
  SDL3_image::SDL3_image
)
