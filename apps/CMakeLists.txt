add_subdirectory(editor)

add_executable(Eng main.cpp)

target_link_libraries(Eng PRIVATE
  OpenGLEngine
  Editor)
