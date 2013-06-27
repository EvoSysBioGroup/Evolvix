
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
        find_library(BOOST_UNIT_TEST_LIBRARY NAMES boost_unit_test_framework PATHS "${BOOST_LIB_DIR}")
        if(NOT BOOST_UNIT_TEST_LIBRARY)
            set(BOOST_FOUND FALSE)
        endif()
    endif()
endforeach()

if(Boost_FIND_REQUIRED AND NOT BOOST_FOUND)
    message(FATAL_ERROR "Could not find the required boost headers or libraries.")
endif()