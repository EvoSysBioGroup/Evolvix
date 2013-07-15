
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

file(GLOB Parser_Test_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(Parser_Tests ${Parser_Test_CPP_Files})

include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf")

include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Output/Source" 
"${EVOLVIX_BUILD_INTREP_DIR}/Interface_Output/bin")

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Input/Source" 
"${EVOLVIX_BUILD_INTREP_DIR}/Interface_Input/bin")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Source" 
"${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/bin")

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Protobuf/" "${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/bin/")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Source/" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/bin/")

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Transformer/Source/" "${EVOLVIX_BUILD_INTREP_DIR}/Interface_Transformer/bin")

target_link_libraries(Parser_Tests
                      ${BOOST_LIBS}
                      TSM_Lib
                      Interface_Transformer_Lib
                      Evolvix_Parser_Library
                      ${MUPARSER_LIB}
                      Interface_Output_Lib
                      Interface_Input_Lib
                      Evolvix_Protobuf_Lib
                      SSA_SDM_Lib)