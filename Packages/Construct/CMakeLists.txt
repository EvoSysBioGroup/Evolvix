cmake_minimum_required(VERSION 2.8)

file(GLOB source NodeState.cpp ConstructInternalNode.cpp)
file(GLOB headers NodeState.hpp ConstructInternalNode.hpp)
include_directories(${EVOLVIX_SOURCE_GTEST_DIR}/include
	${EVOLVIX_SOURCE_GTEST_DIR})
add_library(construct_lib ${headers} ${source})
add_executable(construct_tests NodeStateTest.cpp)
target_link_libraries(construct_tests construct_lib gtest gtest_main)
add_test(construct_tests construct_tests)

add_custom_command(
    TARGET construct_tests
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/words.txt
                                     ${EVOLVIX_BUILD_PACKAGES_DIR}/Construct/words.txt
)