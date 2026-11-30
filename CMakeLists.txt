cmake_minimum_required(VERSION 3.21)
project(Arvauspeli LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# The game itself (run this one with "Run in terminal" to play)
add_executable(arvauspeli main.cpp Game.cpp Game.h)

# Automatic tests (Qt Creator: Tools > Tests > Run All Tests)
enable_testing()
find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(tst_game tests/tst_game.cpp Game.cpp Game.h)
target_include_directories(tst_game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(tst_game PRIVATE Qt6::Test)

# Each test case is registered separately so that CTest reports them one by one.
# Format: COMMAND tst_game "function:data tag" (data tags are in tests/tst_game.cpp)
add_test(NAME "classStructure"                  COMMAND tst_game "classStructure")
add_test(NAME "fullGame: max 10, ascending"     COMMAND tst_game "fullGame:max 10, guesses 1,2,3...")
add_test(NAME "fullGame: max 10, descending"    COMMAND tst_game "fullGame:max 10, guesses 10,9,8...")
add_test(NAME "fullGame: max 1"                 COMMAND tst_game "fullGame:max 1, guess 1")
add_test(NAME "fullGame: max 100, ascending"    COMMAND tst_game "fullGame:max 100, guesses 1,2,3...")
add_test(NAME "fullGame: max 37, descending"    COMMAND tst_game "fullGame:max 37, guesses 37,36,35...")
