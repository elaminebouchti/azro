add_library(laser_duel_core STATIC core/src/board.cpp)
target_include_directories(laser_duel_core PUBLIC core/include)
target_compile_features(laser_duel_core PUBLIC cxx_std_20)
target_link_libraries(laser_duel_core PRIVATE azro_warnings)

add_executable(laser_duel main.cpp)
target_link_libraries(laser_duel PRIVATE laser_duel_core azro azro_warnings)

add_executable(board_test tests/board_test.cpp)
target_link_libraries(board_test PRIVATE laser_duel_core azro_warnings)
add_test(NAME board_test COMMAND board_test)

add_executable(input_test tests/input_test.cpp)
target_link_libraries(input_test PRIVATE azro azro_warnings)
add_test(NAME input_test COMMAND input_test)
