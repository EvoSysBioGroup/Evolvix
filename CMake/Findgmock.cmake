
find_library(GMOCK_LIB      NAMES gmock      PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)
find_library(GMOCK_MAIN_LIB NAMES gmock_main PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)

if(gmock_FIND_REQUIRED)
    if(NOT GMOCK_LIB)
        MESSAGE(FATAL_ERROR "Could not find the google mock library.")
    endif()

    if(NOT GMOCK_MAIN_LIB)
        MESSAGE(FATAL_ERROR "Could not find the google mock_main library.")
    endif()
endif()