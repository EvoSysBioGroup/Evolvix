
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

add_subdirectory("${EVOLVIX_SOURCE_WORKER_DIR}/Source" "${EVOLVIX_BUILD_WORKER_DIR}/lib")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Source" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Lib")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Source" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/bin/SSA_SDM_Lib")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Source" "${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/bin/TSM_Lib")



#Include project header dir
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/")

include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

add_executable(Worker_Tests_SSA_SDM  "${CMAKE_CURRENT_SOURCE_DIR}/SSA_SDM_Worker_Test.cpp")
add_executable(Worker_Tests_DAE_IDAS "${CMAKE_CURRENT_SOURCE_DIR}/DAE_IDAS_Dense_Worker_Test.cpp")

add_executable(Worker_SSA_SDM  "${CMAKE_CURRENT_SOURCE_DIR}/../Source/Worker_main.cpp")
add_executable(Worker_DAE_IDAS "${CMAKE_CURRENT_SOURCE_DIR}/../Source/Worker_main.cpp")

find_package(muParser REQUIRED)
find_package(IDAS REQUIRED)

SET(Common_Worker_Components Worker_Lib SSA_SDM_Lib DAE_IDAS_Dense_Lib Evolvix_Protobuf_Lib TSM_Lib Interface_Output_Lib "${MUPARSER_LIB}" "${PROTOBUF_LIBS}")

target_link_libraries(Worker_Tests_SSA_SDM
    ${Common_Worker_Components}
	${BOOST_UNIT_TEST_LIB})

target_link_libraries(Worker_Tests_DAE_IDAS 
    ${Common_Worker_Components}
	${BOOST_UNIT_TEST_LIB})
    
target_link_libraries(Worker_SSA_SDM 
    ${Common_Worker_Components}
	${BOOST_FILESYSTEM_LIB}
	${BOOST_SYSTEM_LIB}
)

target_link_libraries(Worker_DAE_IDAS 
    ${Common_Worker_Components}
	${BOOST_FILESYSTEM_LIB}
	${BOOST_SYSTEM_LIB}
)

