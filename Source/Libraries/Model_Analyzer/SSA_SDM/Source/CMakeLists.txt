cmake_minimum_required(VERSION 2.8.11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the SSA_SDM library
set(Evolvix_Headers_Dir "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers")
set(Model_Analyzer_Header "${Evolvix_Headers_Dir}/Model_Analyzer/Model_Analyzer_Abstract.hpp")
file(GLOB SSA_SDM_Headers "${Evolvix_Headers_Dir}/Model_Analyzer/SSA_SDM/*.hpp")

#Gather all the .cpp files for the SDM Library
file(GLOB SSA_SDM_CPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

#Construct the library
add_library(SSA_SDM_Library STATIC
    ${Model_Analyzer_Header}
    ${SSA_SDM_Headers}  
    ${SSA_SDM_CPP_FILES})