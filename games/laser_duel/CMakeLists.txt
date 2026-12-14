add_library(laser_duel_core STATIC core/src/board.cpp core/src/commands.cpp core/src/history.cpp)
target_include_directories(laser_duel_core PUBLIC core/include)
target_compile_features(laser_duel_core PUBLIC cxx_std_20)
target_link_libraries(laser_duel_core PRIVATE azro_warnings)

add_executable(laser_duel main.cpp)
target_link_libraries(laser_duel PRIVATE laser_duel_core azro azro_warnings)

add_executable(board_test tests/board_test.cpp)
target_link_libraries(board_test PRIVATE laser_duel_core azro_warnings doctest::doctest_with_main)
add_test(NAME board_test COMMAND board_test)

add_executable(history_test tests/history_test.cpp)
target_link_libraries(history_test PRIVATE laser_duel_core azro_warnings doctest::doctest_with_main)
add_test(NAME history_test COMMAND history_test)



