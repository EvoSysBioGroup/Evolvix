#compile my code, including the tests
file(GLOB header_files "${PROJECT_ROOT_DIR}/include/mlmc/*")
file(GLOB source_files "*.cpp")
file(GLOB test_files "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

add_library(utils_lib ${header_files} ${source_files})
target_link_libraries(utils_lib
	${Boost_LIBRARIES}
    ${zeromq_lib}
    evolvix_protobuf_lib
)

add_executable(utils_tests ${test_files})
add_test(utils_tests utils_tests)
target_link_libraries(utils_tests utils_lib gmock gmock_main gtest)
