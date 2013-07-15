
foreach(Component ${Boost_FIND_COMPONENTS})

    if(${Component} MATCHES "Unit_Test")
        find_library(BOOST_UNIT_TEST_LIB NAMES boost_unit_test_framework PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)
        if( NOT BOOST_UNIT_TEST_LIB )
            set(BOOST_FOUND FALSE)
        endif()
    endif()

    if(${Component} MATCHES "Filesystem")
        find_library(BOOST_FILESYSTEM_LIB NAMES boost_filesystem PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)
        if( NOT BOOST_FILESYSTEM_LIB )
            set(BOOST_FOUND FALSE)
        endif()
    endif()

    if(${Component} MATCHES "System")
        find_library(BOOST_SYSTEM_LIB NAMES boost_system PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)
        if( NOT BOOST_SYSTEM_LIB )
            set(BOOST_FOUND FALSE)
        endif()
    endif()

endforeach(Component ${Boost_FIND_COMPONENTS})

SET(BOOST_LIBS "${BOOST_UNIT_TEST_LIB}" "${BOOST_FILESYSTEM_LIB}" "${BOOST_SYSTEM_LIB}")

if(Boost_FIND_REQUIRED AND NOT BOOST_LIBS)
    message(FATAL_ERROR "Could not find the required boost libraries.")
endif(Boost_FIND_REQUIRED AND NOT BOOST_LIBS)