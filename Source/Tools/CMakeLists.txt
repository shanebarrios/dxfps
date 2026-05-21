find_package(directxtex CONFIG REQUIRED)

file(GLOB_RECURSE TOOLS_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(AssetConverter
    ${TOOLS_FILES}
)

target_link_libraries(AssetConverter PRIVATE Engine Microsoft::DirectXTex)

set_target_properties(AssetConverter PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# target_include_directories(AssetConverter PRIVATE $<TARGET_PROPERTY:Microsoft::DirectXTex,INTERFACE_INCLUDE_DIRECTORIES>)
