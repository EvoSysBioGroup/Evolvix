
project(Internal_Rep_Tests)

add_executable(Internal_Rep_Tests "${CMAKE_CURRENT_SOURCE_DIR}/Internal_Rep_Tests.cpp")

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Input/Source"       "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Input")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Output/Source"      "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Output")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Transformer/Source" "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Transformer")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Protobuf"                     "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf")

target_link_libraries(Internal_Rep_Tests
    Interface_Input_Lib
    Interface_Output_Lib
    Interface_Transformer_Lib
    Evolvix_Protobuf_Lib
    ${BOOST_UNIT_TEST_LIB}
)

ADD_TEST(Internal_Rep_Tests     Internal_Rep_Tests)

