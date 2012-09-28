

# Loewe 2012-07-29 CMakeList.txt file for producing Evolvix_Library
# Loewe 2012-08-05 adjusted name of Evolvix_Parsed_Model.h

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 





set(RootDir "../../../..") # Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.

# Make sure the compiler can find include files from our ANTLR library. 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 

# call the CMake file for the ANTLR runtime
add_subdirectory ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/" "ANTLR_C_Library")

# Make sure the linker can find the ANTLR library once it is built. 
link_directories ("${RootDir}/Build/Dependencies/ANTLR") 


# Make sure the compiler can find include files from our Boost library. 
include_directories ("${RootDir}/Source/Dependencies/Free/boost/boost_1_51_0/") 

# include the main include files as well

include_directories ("${RootDir}/Source/") 

	#include_directories ("${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/") 
	#include_directories ("${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Parser/") 
	#include_directories ("${RootDir}/Source/Evolvix_Headers/Evolvix_Language/") 

## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Parser_Library_sources 

./ANTLR/output/Evolvix_LanguageParser.h
./ANTLR/output/Evolvix_LanguageParser.c

./ANTLR/output/Evolvix_LanguageLexer.h
./ANTLR/output/Evolvix_LanguageLexer.c

"${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Evolvix_File_Initial_Parsing.h"
./Evolvix_File_Initial_Parsing.c

"${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.h"
./Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.cpp


"${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h"


)

set(LIBRARY_OUTPUT_DIRECTORY "${RootDir}/Build/Libraries/Evolvix_Language/")
add_library ( Evolvix_Parser_Library STATIC ${Evolvix_Parser_Library_sources} )

# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
add_dependencies( Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library )

# Link the Evolvix_Parser_Library to the ANTLR library. 
target_link_libraries (Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library) 



