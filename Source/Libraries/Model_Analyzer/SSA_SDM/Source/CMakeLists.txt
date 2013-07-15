
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

project(SSA_SDM)

#Gather all the header files for the SSA_SDM library
set(Model_Analyzer_Header "${EVOLVIX_HEADER_DIR}/Model_Analyzer/Model_Analyzer.hpp")
set(Types_Header "${EVOLVIX_HEADER_DIR}/Types.hpp")
file(GLOB SSA_SDM_Headers "${EVOLVIX_HEADER_DIR}/Model_Analyzer/SSA_SDM/*.hpp")

#Gather all the .cpp files for the SDM Library
file(GLOB SSA_SDM_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

#Construct the library
add_library(SSA_SDM_Lib STATIC
    ${Model_Analyzer_Header}
    ${Types_Header}
    ${SSA_SDM_Headers}  
    ${SSA_SDM_CPP_Files})


include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf")

include_directories(${EVOLVIX_BUILD_DEPS_DIR}/include)

target_link_libraries(SSA_SDM_Lib 
                      ${MUPARSER_LIB}
                      ${PROTOBUF_LIBS})

