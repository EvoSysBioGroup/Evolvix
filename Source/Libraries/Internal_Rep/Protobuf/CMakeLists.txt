

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

file(GLOB Evolvix_Protobuf_Headers "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/*.h")
file(GLOB Evolvix_Protobut_CC_Files "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/*.cc")
source_group("Evolvix_Protobuf\\Headers" FILES ${Evolvix_Proto_Headers})
source_group("Evolvix_Protobuf\\Source" FILES ${Evolvix_Proto_CC})

add_library(Evolvix_Protobuf_Lib STATIC 
	${Evolvix_Protobuf_Headers}
	${Evolvix_Protobut_CC_Files})

include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

target_link_libraries(Evolvix_Protobuf_Lib
    "${PROTOBUF_LIBS}"
)
    