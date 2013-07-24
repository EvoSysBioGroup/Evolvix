
project(Internal_Rep_Tests)

add_executable(Internal_Rep_Tests "${CMAKE_CURRENT_SOURCE_DIR}/Internal_Rep_Tests.cpp")

target_link_libraries(Internal_Rep_Tests
    Internal_Rep_Lib
    ${BOOST_UNIT_TEST_LIB}
)

ADD_TEST(Internal_Rep_Tests     Internal_Rep_Tests)

