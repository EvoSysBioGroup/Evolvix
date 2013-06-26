set(MUPARSER_VERSION "2_2_3")

set(MUPARSER_INCLUDE_DIR "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v${MUPARSER_VERSION}/include/")
set(MUPARSER_BUILD_DIR   "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/muparser")

find_library(MUPARSER_LIBRARY NAMES libmuparser.a libmuparserd.a PATHS "${MUPARSER_BUILD_DIR}/lib/")

if(MUPARSER_INCLUDE_DIR AND MUPARSER_LIBRARY)
    set(MUPARSER_FOUND TRUE)
else()
    set(MUPARSER_FOUND FALSE)
endif()

if(muParser_FIND_REQUIRED AND NOT MUPARSER_FOUND)
    message(FATAL_ERROR "Could not find muparser.")
endif()