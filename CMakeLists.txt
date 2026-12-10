cmake_minimum_required(VERSION 3.21...4.1)
project(DXPlayground VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    set(CMAKE_CXX_FLAGS "/nologo /GR- /EHsc- /EHa- /W4 /Oi")
    set(CMAKE_CXX_FLAGS_DEBUG "/MDd /Od /Zi /RTC1 /FS /Ob0")
    set(CMAKE_CXX_FLAGS_RELEASE "/MD /O2 /GL")
else()
    message(FATAL_ERROR "Only MSVC is supported!")
endif()

if (NOT WIN32)
    message(FATAL_ERROR "Only Windows is supported!")
endif()


file(GLOB_RECURSE ENGINE_FILES "${CMAKE_SOURCE_DIR}/Source/*.cpp")
list(FILTER ENGINE_FILES EXCLUDE REGEX ".*/Tools/.*\\.cpp$")
list(FILTER ENGINE_FILES EXCLUDE REGEX ".*/Win32Main\\.cpp$")

add_library(Engine STATIC ${ENGINE_FILES})
target_include_directories(Engine PUBLIC "${CMAKE_SOURCE_DIR}/Source")
target_link_libraries(Engine PUBLIC d3d12 dxgi D3DCompiler)

find_package(imgui CONFIG REQUIRED)
target_link_libraries(Engine PRIVATE imgui::imgui)

if (WIN32)
    add_executable(App WIN32 "${CMAKE_SOURCE_DIR}/Source/Platform/Win32/Win32Main.cpp")
endif()
# Other OS 

target_link_libraries(App PRIVATE Engine)

if (MSVC)
    target_link_options(App PRIVATE /PROFILE)
endif()

set(SHADER_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Shaders")
set(SHADER_BUILD_PATH "${CMAKE_CURRENT_BINARY_DIR}/Shaders")

file(MAKE_DIRECTORY ${SHADER_BUILD_PATH})
file(GLOB_RECURSE SHADER_SRCS "${SHADER_PATH}/*.hlsl")
set_source_files_properties(${SHADER_SRCS} PROPERTIES 
    VS_SHADER_MODEL "6.6"
    VS_SHADER_FLAGS "/I \"${CMAKE_SOURCE_DIR}/Source\"")

set(CSO_FILES "")
foreach(SHADER_SRC ${SHADER_SRCS})
    get_filename_component(SHADER_NAME ${SHADER_SRC} NAME_WE)

    string(REGEX MATCH "VS$" IS_VS "${SHADER_NAME}")
    string(REGEX MATCH "PS$" IS_PS "${SHADER_NAME}")
    string(REGEX MATCH "GS$" IS_GS "${SHADER_NAME}")
    string(REGEX MATCH "CS$" IS_CS "${SHADER_NAME}")
    string(REGEX MATCH "HS$" IS_HS "${SHADER_NAME}")
    string(REGEX MATCH "DS$" IS_DS "${SHADER_NAME}")

    set(CSO_OUT "${SHADER_BUILD_PATH}/${SHADER_NAME}.cso")

    if(IS_VS)
        set(SHADER_TARGET "vs_6_6")
        set(SHADER_ENTRY "VS")
    elseif(IS_PS)
        set(SHADER_TARGET "ps_6_6")
        set(SHADER_ENTRY "PS")
    elseif(IS_GS)
        set(SHADER_TARGET "gs_6_6")
        set(SHADER_ENTRY "GS")
    elseif(IS_CS)
        set(SHADER_TARGET "cs_6_6")
        set(SHADER_ENTRY "CS")
    elseif(IS_HS)
        set(SHADER_TARGET "hs_6_6")
        set(SHADER_ENTRY "HS")
    elseif(IS_DS)
        set(SHADER_TARGET "ds_6_6")
        set(SHADER_ENTRY "DS")
    else()
        message(FATAL_ERROR "Unexpected shader filename '${SHADER_NAME}' — must end in VS/PS/GS/CS/HS/DS")
    endif()

    add_custom_command(
        OUTPUT ${CSO_OUT}
        COMMAND dxc "${SHADER_SRC}" /nologo /Zi $<IF:$<CONFIG:DEBUG>,/Od,/O3> /Qembed_debug /T ${SHADER_TARGET} /E ${SHADER_ENTRY} /Fo "${CSO_OUT}" /I "${CMAKE_SOURCE_DIR}/Source"
        DEPENDS "${SHADER_SRC}"
        COMMENT "Compiling shader ${SHADER_NAME} -> ${SHADER_NAME}.cso"
        VERBATIM
    )
    list(APPEND CSO_FILES ${CSO_OUT})
endforeach()

add_custom_target(Shaders ALL DEPENDS ${CSO_FILES})
add_dependencies(App Shaders)

set(ASSETS_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/Assets")
set(ASSETS_LINK "${CMAKE_CURRENT_BINARY_DIR}/Assets")

add_custom_target(Assets ALL
    COMMAND ${CMAKE_COMMAND} -E create_symlink "${ASSETS_SOURCE}" "${ASSETS_LINK}"
    COMMENT "Symlinking Assets folder"
)
add_dependencies(App Assets)

add_subdirectory(Source/Tools)
