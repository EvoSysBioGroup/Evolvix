
set(PROTOBUF_BUILD_DIR   "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/Protobuf")
set(PROTOBUF_LIB_DIR     "${PROTOBUF_BUILD_DIR}/lib")
set(PROTOBUF_INCLUDE_DIR "${PROTOBUF_BUILD_DIR}/include")

find_library(PROTOBUF_LIB NAMES protobuf protobuf-lite PATHS "${PROTOBUF_LIB_DIR}" NO_DEFAULT_PATH)

if(PROTOBUF_INCLUDE_DIR AND PROTOBUF_LIB)
    set(PROTOBUF_FOUND TRUE)
else() 
    set(PROTOBUF_FOUND FALSE)
endif()


if(Protobuf_FIND_REQUIRED AND NOT PROTOBUF_FOUND)
    message(FATAL_ERROR "Could not find Protocol Buffers libraries.")
endif()