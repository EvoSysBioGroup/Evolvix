cmake_minimum_required(VERSION 2.8)

set(Root "../../../../../../../")
project("Test")

include_directories("${Root}/Source/Dependencies/Free/boost/boost_1_50_0/")
include_directories("${Root}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include")
include_directories("${Root}/Source/Dependencies/Free/muparser/muparser_v2_2_2/lib")
include_directories("../../Source")

#adds folder so we call the CMake file that adds the library of the SDM source code
add_subdirectory("../../Source" "SDM Library Build")

add_executable(TestMain ../Source/main.cpp)

#target_link_libraries("${Root}/Source/Dependencies/Free/muparser/muparser_v2_2_2/lib/#libmuparser.dylib" UNKNOWN IMPORTED)

target_link_libraries(TestMain libmuparser.dylib)
target_link_libraries(TestMain Sorting_Direct_Method)