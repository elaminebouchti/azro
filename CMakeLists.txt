cmake_minimum_required(VERSION 3.25)
project(azro LANGUAGES CXX)

find_package(SDL3 REQUIRED CONFIG)
enable_testing()

add_library(azro_warnings INTERFACE)
target_compile_options(azro_warnings INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -Wnon-virtual-dtor)
add_subdirectory(azro)
add_subdirectory(games/sandbox)
add_subdirectory(games/laser_duel)

