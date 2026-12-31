add_subdirectory(editor)
add_subdirectory(NightShift)

add_executable(Eng main.cpp)

target_link_libraries(Eng PRIVATE
  OpenGLEngine
  Editor
  NightShiftApp)
