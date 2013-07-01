cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(SSA_SDM)

#Gather all the header files for the SSA_SDM library
set(Evolvix_Headers_Dir "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers")
set(Model_Analyzer_Header "${Evolvix_Headers_Dir}/Model_Analyzer/Model_Analyzer.hpp")
set(Types_Header "${Evolvix_Headers_Dir}/Types.hpp")
file(GLOB SSA_SDM_Headers "${Evolvix_Headers_Dir}/Model_Analyzer/SSA_SDM/*.hpp")

#Gather all the .cpp files for the SDM Library
file(GLOB SSA_SDM_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

#Construct the library
add_library(SSA_SDM_Lib STATIC
    ${Model_Analyzer_Header}
    ${Types_Header}
    ${SSA_SDM_Headers}  
    ${SSA_SDM_CPP_Files})
    
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface_Output/Source" 
"$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Interface_Output/bin")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Query/TimeSeries_Amounts_Manager/Source" 
"$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Query/TimeSeries_Amounts_Manager/bin")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Protobuf/" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/bin/")


include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

find_package(Protobuf)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories(${MUPARSER_INCLUDE_DIR})

target_link_libraries(SSA_SDM_Lib 
                      ${MUPARSER_LIB}
                      TSM_Lib
                      Interface_Output_Lib
                      Evolvix_Protobuf_Lib
                      ${PROTOBUF_LIB})

