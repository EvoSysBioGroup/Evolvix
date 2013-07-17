
###
### CMakeList.txt file for producing the Coordinator Executable
###
### This binary ultimately parses e files and executes the simulations in them.
###


#####
#Include project header dirs


#####
#Include all the dependency packages
include_directories("${EVOLVIX_HEADER_ANTLR_DIR}")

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
add_executable(Coordinator ${Evolvix_Coordinator_Sources})

# Link the Coordinator to its various libraries (that link to other libraries...). 
target_link_libraries (
		Coordinator
		Evolvix_Parser_Library
	    Interface_Input_Lib
        Interface_Output_Lib
        Interface_Transformer_Lib
	    Evolvix_Protobuf_Lib
		Lex_Cast_Lib
		"${PROTOBUF_LIBS}"
		"${BOOST_LIBS}"
)