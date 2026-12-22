cmake_minimum_required(VERSION 3.20)
project(RosseVelt CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(deps/imgui)

add_executable(RosseVelt WIN32 main.cpp ui.cpp cheat.cpp)
target_include_directories(RosseVelt PRIVATE deps/imgui deps/imgui/backends)
target_link_libraries(RosseVelt PRIVATE imgui d3d11 dxgi dwmapi user32)
set_target_properties(RosseVelt PROPERTIES WIN32_EXECUTABLE TRUE)
