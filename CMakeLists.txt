cmake_minimum_required(VERSION 3.16)

project(Civilization LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib REQUIRED)

file(GLOB SOURCES CONFIGURE_DEPENDS
    characters/*.cpp
    world/*.cpp
    simulation/*.cpp
)

add_library(simulation 
  simulation/simulation.cpp
  ${SOURCES}
)

add_executable(civilization main.cpp ${SOURCES})
add_executable(vis visualizer.cpp ${SOURCES})

target_link_libraries(civilization PRIVATE simulation)
target_link_libraries(vis PRIVATE raylib)
