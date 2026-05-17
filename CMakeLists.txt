cmake_minimum_required(VERSION 3.15...4.1)

project(DXPlayground VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    # Note: RTTI and exceptions are turned off
    set(CMAKE_CXX_FLAGS "/nologo /GR- /EHsc- /EHa- /W4 /Oi")
    set(CMAKE_CXX_FLAGS_DEBUG "/MDd /Od /Zi /RTC1 /FS /Ob0")
    set(CMAKE_CXX_FLAGS_RELEASE "/MD /O2 /GL")
else()
    message(FATAL_ERROR "Only MSVC is supported!")
endif()

function(glob_sources subdir out)
    file(GLOB_RECURSE tmp
        "${CMAKE_SOURCE_DIR}/Source/${subdir}/*.cpp"
        "${CMAKE_SOURCE_DIR}/Source/${subdir}/*.h") 
    set(${out} ${tmp} PARENT_SCOPE)
endfunction()

glob_sources("Platform" PLATFORM_FILES)
glob_sources("Core" CORE_FILES)
glob_sources("Graphics" GRAPHICS_FILES)
glob_sources("Lib" LIB_FILES)
glob_sources("Tools" TOOLS_FILES)
set(SRC_FILES ${PLATFORM_FILES} ${CORE_FILES} ${GRAPHICS_FILES} ${LIB_FILES} ${TOOLS_FILES})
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
    target_link_options(App PRIVATE /PROFILE)
endif()

target_sources(App PRIVATE ${SRC_FILES})
target_include_directories(App PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source")
set_target_properties(App PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

set(SHADER_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Shaders")
set(SHADER_BUILD_PATH "${CMAKE_CURRENT_BINARY_DIR}/Shaders")

file(GLOB_RECURSE SHADER_SRCS "${SHADER_PATH}/*.hlsl")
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
        message(FATAL_ERROR "Unexpected shader filename! Must end in one of VS/GS/PS")
    endif()

    add_custom_command(
        OUTPUT ${CSO_OUT}
        COMMAND dxc ${SHADER_SRC} /Od /Zi /T ${SHADER_TARGET} /E ${SHADER_ENTRY} /Fo ${CSO_OUT} /Qembed_debug /I "${CMAKE_SOURCE_DIR}/Source"
        DEPENDS ${SHADER_SRC}
    )
    list(APPEND CSO_FILES ${CSO_OUT})
endforeach()

add_custom_target(
    SHADERS
    ALL
    DEPENDS ${CSO_FILES}
)

add_dependencies(App SHADERS)

set(ASSETS_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/Assets")
set(ASSETS_LINK "${CMAKE_CURRENT_BINARY_DIR}/Assets")
add_custom_target(link_target ALL COMMAND ${CMAKE_COMMAND} -E create_symlink ${ASSETS_SOURCE} ${ASSETS_LINK} )

# TODO: When more platforms are supported, conditionally compile in platform specific code
