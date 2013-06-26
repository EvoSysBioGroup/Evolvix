cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

#Gather all the header files for the DAE_IDAS_Dense library
set(Evolvix_Headers_Dir "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers")
set(Model_Analyzer_Header "${Evolvix_Headers_Dir}/Model_Analyzer/Mock_Model_Analyzer.hpp")
file(GLOB DAE_IDAS_Dense_Headers "${Evolvix_Headers_Dir}/Model_Analyzer/DAE_IDAS_Dense/*.hpp")

#Include all the headers
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/include/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.5.0/src/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")

#Gather all the .cpp files for the DAE_IDAS_Dense Library
file(GLOB DAE_IDAS_Dense_CPP_FILES "./*.cpp")

#Construct the library
add_library(DAE_IDAS_Dense_Library STATIC 
	${DAE_IDAS_Dense_Headers} 
	${Model_Header} 
	${DAE_IDAS_Dense_CPP_FILES})
	
target_link_libraries(DAE_IDAS_Dense_Library "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_idas.a")
target_link_libraries(DAE_IDAS_Dense_Library "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_nvecserial.a")
target_link_libraries(DAE_IDAS_Dense_Library ${MUPARSER_LIBRARY})

find_package(muParser REQUIRED)
include_directories("${MUPARSER_INCLUDE_DIR}")
target_link_libraries(DAE_IDAS_Dense_Library ${MUPARSER_LIBRARY})