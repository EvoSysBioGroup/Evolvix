
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Worker/Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Libraries/Model_Analyzer/DAE_IDAS_Dense/Source" "${EVOLVIX_ROOT_DIR}/Build/Libraries/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Lib")
add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Libraries/Model_Analyzer/SSA_SDM/Source" "${EVOLVIX_ROOT_DIR}/Build/Libraries/Model_Analyzer/SSA_SDM/bin/SSA_SDM_Lib")
add_subdirectory("${EVOLVIX_ROOT_DIR}/Source/Libraries/Query/TimeSeries_Amounts_Manager/Source" "${EVOLVIX_ROOT_DIR}/Build/Libraries/Query/TimeSeries_Amounts_Manager/bin/TSM_Lib")



#Include project header dir
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/")

#Include all the dependency packages

find_package(IDAS REQUIRED)
include_directories("${IDAS_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories(${MUPARSER_INCLUDE_DIR})

include_directories("${BOOST_INCLUDE_DIR}")
include_directories("${PROTOBUF_INCLUDE_DIR}")




add_executable(Worker_Tests_SSA_SDM  "${CMAKE_CURRENT_SOURCE_DIR}/SSA_SDM_Worker_Test.cpp")
add_executable(Worker_Tests_DAE_IDAS "${CMAKE_CURRENT_SOURCE_DIR}/DAE_IDAS_Dense_Worker_Test.cpp")

add_executable(Worker_SSA_SDM  "${EVOLVIX_ROOT_DIR}/Source/Worker/Source/Worker_main.cpp")
add_executable(Worker_DAE_IDAS "${EVOLVIX_ROOT_DIR}/Source/Worker/Source/Worker_main.cpp")

target_link_libraries(Worker_Tests_SSA_SDM
    Worker_Lib
    Evolvix_Protobuf_Lib
    DAE_IDAS_Dense_Lib
    SSA_SDM_Lib
    TSM_Lib
    Interface_Output_Lib
	${BOOST_UNIT_TEST_LIB})

target_link_libraries(Worker_Tests_DAE_IDAS 
    Worker_Lib
    Evolvix_Protobuf_Lib
    DAE_IDAS_Dense_Lib
    SSA_SDM_Lib
    TSM_Lib
    Interface_Output_Lib
	${BOOST_UNIT_TEST_LIB})
    
target_link_libraries(Worker_SSA_SDM 
    Worker_Lib
    Evolvix_Protobuf_Lib
    DAE_IDAS_Dense_Lib
    SSA_SDM_Lib
    TSM_Lib
    Interface_Output_Lib
	${BOOST_FILESYSTEM_LIB}
	${BOOST_SYSTEM_LIB}
)

target_link_libraries(Worker_DAE_IDAS 
    Worker_Lib
    Evolvix_Protobuf_Lib
    DAE_IDAS_Dense_Lib
    SSA_SDM_Lib
    TSM_Lib
    Interface_Output_Lib
	${BOOST_FILESYSTEM_LIB}
	${BOOST_SYSTEM_LIB}
)

