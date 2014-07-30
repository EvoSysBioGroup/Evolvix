# There should be some project level tests here. _Should_!
#add_test(TestName Exename arg1 arg2 ... )

set(MOCHA ${CMAKE_CURRENT_SOURCE_DIR}/node_modules/.bin/mocha)

add_test(webserver_test ${MOCHA} "${CMAKE_CURRENT_SOURCE_DIR}/test/test_webserver.js")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/lib/")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/public/js/")
