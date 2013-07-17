
project(DAE_IDAS_Dense_Tests)

#Include project header dirs
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Source" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense_Lib")

add_executable(DAE_IDAS_Dense_Tests "./DAE_IDAS_Dense_Test.cpp")

target_link_libraries(DAE_IDAS_Dense_Tests DAE_IDAS_Dense_Lib)

ADD_TEST(DAE_IDAS_Dense_Tests   DAE_IDAS_Dense_Tests)
