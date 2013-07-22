
find_library(GMOCK_LIB NAMES gmock PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)

IF(gmock_FIND_REQUIRED)
    IF(NOT GMOCK_LIB)
	    MESSAGE(FATAL_ERROR "Could not find the google mock libraries.")
	ENDIF()
ENDIF()