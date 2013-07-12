
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

project(SSA_SDM_Tests)

file(GLOB SSA_SDM_Test_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(SSA_SDM_Tests ${SSA_SDM_Test_CPP_Files})

include_directories("${EVOLVIX_ROOT_DIR}/Source/")
include_directories("${EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

find_package(Protobuf)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories("${MUPARSER_INCLUDE_DIR}")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface_Output/Source" 
"${EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Interface_Output/bin")

add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Libraries/Query/TimeSeries_Amounts_Manager/Source" 
"${EVOLVIX_ROOT_DIR}/Build/Libraries/Query/TimeSeries_Amounts_Manager/bin")

add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Protobuf/" "${EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/bin/")

target_link_libraries(SSA_SDM_Tests
                      SSA_SDM_Lib
                      ${BOOST_UNIT_TEST_LIB}
                      TSM_Lib
                      Interface_Output_Lib
                      Evolvix_Protobuf_Lib)