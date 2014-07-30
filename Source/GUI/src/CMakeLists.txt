execute_process(COMMAND cp ${CMAKE_CURRENT_SOURCE_DIR}/test.sh ${CMAKE_BINARY_DIR}/test.sh)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/protobuf")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/evolvix_server")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/evolvix_gui")
