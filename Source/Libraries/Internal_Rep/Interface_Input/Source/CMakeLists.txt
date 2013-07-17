
file(GLOB Interface_Input_Headers "${EVOLVIX_HEADER_INTREP_DIR}/Interface_Input.hpp")
file(GLOB Interface_Input_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Input_Lib STATIC 
	${Interface_Input_Headers} 
	${Interface_Input_CPP_Files})
	
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")

