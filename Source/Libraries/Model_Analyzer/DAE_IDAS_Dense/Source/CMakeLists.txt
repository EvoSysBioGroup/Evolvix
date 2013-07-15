

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the DAE_IDAS_Dense library
set(Model_Analyzer_Header "${EVOLVIX_HEADER_DIR}/Model_Analyzer/Mock_Model_Analyzer.hpp")
file(GLOB DAE_IDAS_Dense_Headers "${EVOLVIX_HEADER_DIR}/Model_Analyzer/DAE_IDAS_Dense/*.hpp")

#Include project header dirs
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")

include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")


#Gather all the .cpp files for the DAE_IDAS_Dense Library
file(GLOB DAE_IDAS_Dense_CPP_FILES "./*.cpp")

#Construct the library
add_library(DAE_IDAS_Dense_Lib STATIC 
	${DAE_IDAS_Dense_Headers} 
	${Model_Header} 
	${DAE_IDAS_Dense_CPP_FILES})
	
target_link_libraries(DAE_IDAS_Dense_Lib "${EVOLVIX_BUILD_DEPS_DIR}/lib/libsundials_idas.a")
target_link_libraries(DAE_IDAS_Dense_Lib "${EVOLVIX_BUILD_DEPS_DIR}/lib/libsundials_nvecserial.a")
target_link_libraries(DAE_IDAS_Dense_Lib ${MUPARSER_LIB})
