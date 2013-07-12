
###
### CMakeList.txt file for producing the Evolvix_Worker Executable
###
### This binary ultimately parses e files and executes the simulations in them.
###

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")


#####
#Include project header dirs

include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_SOURCE_INTREP_DIR}/Protobuf/")


#####
#Include all the dependency packages

include_directories("${PROTOBUF_INCLUDE_DIR}")
include_directories("${BOOST_INCLUDE_DIR}")


include_directories ("${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR/ANTLR_Cpp_Library/include/")


# include ANTLR output
include_directories ("${EVOLVIX_BUILD_PARSER_DIR}") 


#################### This Compilation Unit: The Evolvix Worker ######################

## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Coordinator_Sources 
	"${EVOLVIX_SOURCE_DIR}/Evolvix_Headers/Types.hpp"
	"${EVOLVIX_SOURCE_DIR}/Coordinator/Source/Main.cpp"
	"${EVOLVIX_SOURCE_DIR}/Coordinator/Source/Run_Multiple_Simulations.sh"
)



#Construct executables
add_executable( Coordinator ${Evolvix_Coordinator_Sources})



# Link the Coordinator to its various libraries (that link to other libraries...). 
target_link_libraries (
		Coordinator
		Evolvix_Parser_Library
	    Interface_Input_Lib
        Interface_Output_Lib
        Interface_Transformer_Lib
	    Evolvix_Protobuf_Lib
		Lex_Cast_Lib
		"${PROTOBUF_LIB_DIR}/libprotobuf.a"
		"${PROTOBUF_LIB_DIR}/libprotoc.a"
		"${BOOST_LIB_DIR}/libboost_filesystem.a"
		"${BOOST_LIB_DIR}/libboost_system.a"
)