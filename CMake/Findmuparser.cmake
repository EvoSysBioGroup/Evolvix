
find_library(MUPARSER_LIB NAMES muparser muparserd PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)

if(muParser_FIND_REQUIRED AND NOT MUPARSER_LIB)
    message(FATAL_ERROR "Could not find muparser in ${EVOLVIX_BUILD_DEPS_DIR}/lib")
endif()