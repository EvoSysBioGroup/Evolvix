
set(IDAS_BUILD_DIR   "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/IDAS")
set(IDAS_LIB_DIR     "${IDAS_BUILD_DIR}/lib/")
set(IDAS_INCLUDE_DIR "${IDAS_BUILD_DIR}/include/")

find_library(IDAS_LIBRARY NAMES sundials_idas PATHS "${IDAS_LIB_DIR}" NO_DEFAULT_PATH)

if(IDAS_INCLUDE_DIR AND IDAS_LIBRARY)
    set(IDAS_FOUND TRUE)
else()
    set(IDAS_FOUND FALSE)
endif()


if(IDAS_FIND_REQUIRED AND NOT IDAS_FOUND)
    message(FATAL_ERROR "Could not find Sundial IDAS libraries.")
endif()