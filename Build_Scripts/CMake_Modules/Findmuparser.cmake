set(MUPARSER_BUILD_DIR   "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/muparser")
set(MUPARSER_INCLUDE_DIR "${MUPARSER_BUILD_DIR}/include/")
set(MUPARSER_LIB_DIR     "${MUPARSER_BUILD_DIR}/lib/")

find_library(MUPARSER_LIB NAMES muparser muparserd PATHS "${MUPARSER_LIB_DIR}" NO_DEFAULT_PATH)

if(MUPARSER_INCLUDE_DIR AND MUPARSER_LIB)
    set(MUPARSER_FOUND TRUE)
else()
    set(MUPARSER_FOUND FALSE)
endif()

if(muParser_FIND_REQUIRED AND NOT MUPARSER_FOUND)
    message(FATAL_ERROR "Could not find muparser.")
endif()