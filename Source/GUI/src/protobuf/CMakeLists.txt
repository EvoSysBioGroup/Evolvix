file(GLOB header_files "${CMAKE_CURRENT_BINARY_DIR}/*.h")
file(GLOB source_files "${CMAKE_CURRENT_BINARY_DIR}/*.cc")
add_library(evolvix_protobuf_lib ${header_files} ${source_files})
target_link_libraries(evolvix_protobuf_lib ${protobuf_lib})
