

add_library(azro STATIC src/platform.cpp src/window.cpp src/gl/gl.cpp src/gl/buffer.cpp 
src/gl/vertexArray.cpp src/gl/shaderProgram.cpp src/renderer.cpp src/frame_timer.cpp
src/gl/texture.cpp src/input.cpp)
target_include_directories(azro PUBLIC include)
target_include_directories(azro PRIVATE src)
target_compile_features(azro PUBLIC cxx_std_20)
target_link_libraries(azro PRIVATE SDL3::SDL3)
target_link_libraries(azro PRIVATE azro_warnings)

add_executable(input_test tests/input_test.cpp)
target_link_libraries(input_test PRIVATE azro azro_warnings)
add_test(NAME input_test COMMAND input_test)

target_link_libraries(input_test PRIVATE azro azro_warnings doctest::doctest_with_main)

