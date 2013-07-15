
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")

project(TimeSeries_Counts_Manager)

#Include all the headers
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
include_directories("${EVOLVIX_SOURCE_DIR}")

add_subdirectory("../Source/" "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Library")

add_executable(TSM_Test "./TSM_test.cpp")

target_link_libraries(TSM_Test TSM_Library)