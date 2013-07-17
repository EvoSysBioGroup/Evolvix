
file(GLOB Interface_Output_Headers "${EVOLVIX_HEADER_INTREP_DIR}/Interface_Output.hpp")
file(GLOB Interface_Output_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Output_Lib STATIC 
	${Interface_Output_Headers} 
	${Interface_Output_CPP_Files})
	
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")


