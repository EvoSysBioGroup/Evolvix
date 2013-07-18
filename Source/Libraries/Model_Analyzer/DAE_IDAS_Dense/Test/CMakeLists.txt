
project(DAE_IDAS_Dense_Tests)

add_executable(DAE_IDAS_Dense_Tests "./DAE_IDAS_Dense_Test.cpp")

target_link_libraries(DAE_IDAS_Dense_Tests DAE_IDAS_Dense_Lib)

ADD_TEST(DAE_IDAS_Dense_Tests   DAE_IDAS_Dense_Tests)
