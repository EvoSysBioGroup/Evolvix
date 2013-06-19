set(MUPARSER_VERSION "2_2_3")

set(MUPARSER_INCLUDE_DIR "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v${MUPARSER_VERSION}/include/")
message(STATUS "ASDF ${MUPARSER_INCLUDE_DIR}")
find_library(MUPARSER_LIBRARY NAMES libmuparser.a libmuparserd.a PATHS "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v${MUPARSER_VERSION}/Evolvix_Build/lib/")

if(MUPARSER_INCLUDE_DIR AND MUPARSER_LIBRARY)
    set(MUPARSER_FOUND TRUE)
else()
    set(MUPARSER_FOUND FALSE)
endif()