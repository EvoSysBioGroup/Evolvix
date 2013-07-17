
file(GLOB Interface_Transformer_Headers   "${EVOLVIX_HEADER_INTREP_DIR}/Interface_Transformer.hpp")
file(GLOB Interface_Transformer_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Transformer_Lib STATIC 
	${Interface_Transformer_Headers} 
	${Interface_Transformer_CPP_Files})
	
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")



