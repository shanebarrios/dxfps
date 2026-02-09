cmake_minimum_required(VERSION 3.15...4.0)

project(DXPlayground VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SRC_FILES
    "${CMAKE_SOURCE_DIR}/Source/*.cpp"
    "${CMAKE_SOURCE_DIR}/Source/*.h"
    "${CMAKE_SOURCE_DIR}/Source/*.inl")

add_executable(App)

if (WIN32)
    set_target_properties(App PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_libraries(App PRIVATE d3d12 dxgi D3DCompiler)
else()
    message(FATAL_ERROR "Only Windows is supported!")
endif()

if (MSVC)
    # set_target_properties(App PROPERTIES LINK_FLAGS "/PROFILE")
    target_link_options(App PRIVATE /PROFILE)
    target_compile_options(App PRIVATE /W4 /GR- /EHsc-)
endif()

target_sources(App PRIVATE ${SRC_FILES})

