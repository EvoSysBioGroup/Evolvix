#compile my code, including the tests
file(GLOB header_files "${PROJECT_ROOT_DIR}/include/mlmc/*")
file(GLOB source_files "*.cpp")
list(REMOVE_ITEM source_files "${CMAKE_CURRENT_SOURCE_DIR}/server_main.cpp")
file(GLOB test_files "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

add_subdirectory("quest_storage")
add_subdirectory("utils")

add_library(evolvix_server_lib ${header_files} ${source_files})
target_link_libraries(evolvix_server_lib
    quest_storage_lib
    utils_lib
	${CMAKE_THREAD_LIBS_INIT}
	${hiredis_lib}
)

add_executable(evolvix_server "${CMAKE_CURRENT_SOURCE_DIR}/server_main.cpp")
target_link_libraries(evolvix_server evolvix_server_lib)

add_executable(evolvix_server_tests ${test_files})
add_test(evolvix_server_tests evolvix_server_tests)
target_link_libraries(evolvix_server_tests evolvix_server_lib gmock gmock_main gtest)

add_custom_command(
    TARGET evolvix_server
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/quest_storage/quest_index.sql ${CMAKE_CURRENT_BINARY_DIR}/quest_index.sql
)

add_custom_command(
    TARGET evolvix_server_tests
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/quest_storage/tests/clear_quest_storage.sh ${CMAKE_CURRENT_BINARY_DIR}/clear_quest_storage.sh
)
