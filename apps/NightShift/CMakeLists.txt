add_library(NightShiftApp application.cpp world.cpp)
target_link_libraries(NightShiftApp PUBLIC OpenGLEngine)
target_include_directories(NightShiftApp PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(NightShiftApp PRIVATE NIGHT_SHIFT_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(NightShift main.cpp)
target_link_libraries(NightShift PRIVATE NightShiftApp)
