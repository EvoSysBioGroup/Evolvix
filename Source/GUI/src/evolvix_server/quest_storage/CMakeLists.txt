#compile my code, including the tests
file(GLOB header_files "${PROJECT_ROOT_DIR}/include/mlmc/*")
file(GLOB source_files "*.cpp")
file(GLOB test_files "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

add_library(quest_storage_lib ${header_files} ${source_files})
target_link_libraries(quest_storage_lib
	${Boost_LIBRARIES}
	${sqlite3_lib}
	${CMAKE_DL_LIBS} #sqlite3_lib is dynamic
)

add_executable(quest_storage_tests ${test_files})
add_test(quest_storage_tests quest_storage_tests)
target_link_libraries(quest_storage_tests quest_storage_lib utils_lib gmock gmock_main gtest)

add_custom_command(
	TARGET quest_storage_tests
    PRE_BUILD	
	COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/quest_index.sql ${CMAKE_CURRENT_BINARY_DIR}/quest_index.sql
)

add_custom_command(
	TARGET quest_storage_tests
	POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/tests/clear_quest_storage.sh ${CMAKE_CURRENT_BINARY_DIR}/clear_quest_storage.sh
)
