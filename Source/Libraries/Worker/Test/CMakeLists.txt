cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/Worker_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/Worker_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/Worker_Test")

project(Worker)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/include/")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Worker/Source" "${ROOT_DIR}/Build/Libraries/Worker/bin/Worker_Library")
add_subdirectory("${ROOT_DIR}/Source/Libraries/Model_Analyzer/DAE_IDAS_Dense/Source" "${ROOT_DIR}/Build/Libraries/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Library")
add_subdirectory("${ROOT_DIR}/Source/Libraries/Internal_Rep/Interface/Source" "${ROOT_DIR}/Build/Libraries/Internal_Rep/Interface/bin/Interface_Library")
add_subdirectory("${ROOT_DIR}/Source/Libraries/Query/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Query/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(Worker_Test "./Worker_Test.cpp")

#target_link_libraries(Worker_Test Worker_Library)
#target_link_libraries(Worker_Test TSM_Library)
#target_link_libraries(Worker_Test Interface_Library)
#target_link_libraries(Worker_Test DAE_IDAS_Dense_Library)
#target_link_libraries(Worker_Test "${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/Build/libs/libboost_unit_test_framework.a")
#target_link_libraries(Worker_Test "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/Evolvix_build/lib/libmuparser.a")
#target_link_libraries(Worker_Test "${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_idas.a")
#target_link_libraries(Worker_Test "${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_nvecserial.a")