set(BOOST_VERSION "1_52_0")

set(BOOST_INCLUDE_DIR "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/boost/boost_${BOOST_VERSION}")

if(BOOST_INCLUDE_DIR)
    set(BOOST_FOUND TRUE)
else()
    set(BOOST_FOUND FALSE)
endif()

foreach(Component ${Boost_FIND_COMPONENTS})
    if(${Component} MATCHES "Unit_Test")
        find_library(BOOST_UNIT_TEST_LIBRARY NAMES libboost_unit_test_framework.a PATHS "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/boost/boost_${BOOST_VERSION}/Build/libs")
        if(NOT BOOST_UNIT_TEST_LIBRARY)
            set(BOOST_FOUND FALSE)
        endif()
    endif()
endforeach()

if(Boost_FIND_REQUIRED AND NOT BOOST_FOUND)
    message(FATAL_ERROR "Could not find the required boost headers or libraries.")
endif()