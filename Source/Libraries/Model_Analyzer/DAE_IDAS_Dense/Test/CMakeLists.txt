
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")

project(DAE_IDAS_Dense_Tests)

#Include project header dirs
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Source" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Lib")

add_executable(DAE_IDAS_Dense_Tests "./DAE_IDAS_Dense_Test.cpp")

target_link_libraries(DAE_IDAS_Dense_Tests DAE_IDAS_Dense_Lib)
