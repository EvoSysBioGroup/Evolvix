
project(SSA_SDM_Lib)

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


target_link_libraries(SSA_SDM_Lib 
                      ${MUPARSER_LIB}
                      ${PROTOBUF_LIBS})

