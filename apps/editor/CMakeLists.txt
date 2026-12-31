file(GLOB_RECURSE EDITOR_SOURCES
    CONFIGURE_DEPENDS
    "*.cpp"
)
add_library(Editor STATIC ${EDITOR_SOURCES})

target_include_directories(Editor
    PRIVATE
        src
        ui
    PUBLIC
        include
)
target_compile_definitions(Editor
    PRIVATE
        EDITOR_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets"
        EDITOR_LAYOUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/editor_layout.ini"
)

target_link_libraries(Editor
    PRIVATE
        OpenGLEngine
)

if (MSVC)
    target_compile_options(Editor PRIVATE /W4 /WX)
else()
  target_compile_options(Editor PRIVATE -Wall -Wextra -Wpedantic)
endif()
