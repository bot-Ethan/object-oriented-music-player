cmake_minimum_required(VERSION 3.20)

project(ObjectOrientedMusicPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(music_player main.cpp)
target_compile_options(music_player PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    add_executable(playlist_tests tests.cpp)
    target_compile_options(playlist_tests PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME playlist_tests COMMAND playlist_tests)
endif()
