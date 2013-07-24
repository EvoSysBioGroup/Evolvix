
find_library(GTEST_LIB NAMES gtest           PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)
find_library(GTEST_MAIN_LIB NAMES gtest_main PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)

if(gtest_FIND_REQUIRED)
    if(NOT GTEST_LIB)
        MESSAGE(FATAL_ERROR "Could not find the google test libraries.")
    endif()
    
    if(NOT GTEST_MAIN_LIB)
        MESSAGE(FATAL_ERROR "Could not find the google test libraries.")
    endif()
endif()