
set(PROTOBUF_BUILD_DIR   "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/Protobuf")

find_library(PROTOBUF_LIBRARY NAMES protobuf protobuf-lite PATHS "${PROTOBUF_BUILD_DIR}/src/.libs/")

if(Protobuf_FIND_REQUIRED AND NOT PROTOBUF_FOUND)
    message(FATAL_ERROR "Could not find Protocol Buffers libraries.")
endif()