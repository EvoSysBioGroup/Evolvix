cmake_minimum_required(VERSION 2.8.10)
cmake_policy(SET CMP0015 NEW)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(Parser_Tests)

file(GLOB Parser_Test_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(Parser_Tests ${Parser_Test_CPP_Files})

include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf")

find_package(Boost COMPONENTS Unit_Test Filesystem System REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

find_package(Protobuf)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories("${MUPARSER_INCLUDE_DIR}")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface_Output/Source" 
"$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Interface_Output/bin")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface_Input/Source" 
"$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Interface_Input/bin")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Query/TimeSeries_Amounts_Manager/Source" 
"$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Query/TimeSeries_Amounts_Manager/bin")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Protobuf/" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/bin/")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Model_Analyzer/SSA_SDM/Source/" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Model_Analyzer/SSA_SDM/bin/")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface_Transformer/Source/" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Interface_Transformer/bin")

target_link_libraries(Parser_Tests
                      ${BOOST_UNIT_TEST_LIB}
                      ${BOOST_FILESYSTEM_LIB}
                      ${BOOST_SYSTEM_LIB}
                      TSM_Lib
                      Interface_Transformer_Lib
                      Evolvix_Parser_Library
                      ${MUPARSER_LIB}
                      Interface_Output_Lib
                      Interface_Input_Lib
                      Evolvix_Protobuf_Lib
                      SSA_SDM_Lib)