
set(BOOST_BUILD_DIR     "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/boost")
set(BOOST_INCLUDE_DIR   "${BOOST_BUILD_DIR}/include")
set(BOOST_LIB_DIR       "${BOOST_BUILD_DIR}/lib")

if(BOOST_INCLUDE_DIR)
    set(BOOST_FOUND TRUE)
else()
    set(BOOST_FOUND FALSE)
endif()

foreach(Component ${Boost_FIND_COMPONENTS})

    if(${Component} MATCHES "Unit_Test")
        find_library(BOOST_UNIT_TEST_LIB NAMES boost_unit_test_framework PATHS "${BOOST_LIB_DIR}" NO_DEFAULT_PATH)
        find_path(BOOST_UNIT_TEST_INCLUDE unit_test.hpp "${BOOST_INCLUDE_DIR}/boost/test" NO_DEFAULT_PATH)   
        if( NOT (BOOST_UNIT_TEST_LIB AND BOOST_UNIT_TEST_INCLUDE))
            set(BOOST_FOUND FALSE)
        endif()
    endif()

    if(${Component} MATCHES "Filesystem")
        find_library(BOOST_FILESYSTEM_LIB NAMES boost_filesystem PATHS "${BOOST_LIB_DIR}" NO_DEFAULT_PATH)
        find_path(BOOST_FILESYSTEM_INCLUDE filesystem.hpp "${BOOST_INCLUDE_DIR}/boost" NO_DEFAULT_PATH)
        if( NOT (BOOST_FILESYSTEM_LIB AND BOOST_FILESYSTEM_INCLUDE))
            set(BOOST_FOUND FALSE)
        endif()
    endif()

    if(${Component} MATCHES "System")
        find_library(BOOST_SYSTEM_LIB NAMES boost_system PATHS "${BOOST_LIB_DIR}" NO_DEFAULT_PATH)
        find_path(BOOST_SYSTEM_INCLUDE config.hpp "${BOOST_INCLUDE_DIR}/boost/system" NO_DEFAULT_PATH)
        if( NOT (BOOST_SYSTEM_LIB AND BOOST_SYSTEM_INCLUDE))
            set(BOOST_FOUND FALSE)
        endif()
    endif()

endforeach()

if(Boost_FIND_REQUIRED AND NOT BOOST_FOUND)
    message(FATAL_ERROR "Could not find the required boost headers or libraries.")
endif()