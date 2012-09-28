

# Loewe 2012-07-29 CMakeList.txt file for producing Evolvix_Library
# Loewe 2012-08-05 adjusted name of Evolvix_Parsed_Model.h
# Loewe 2012-09-27 Completely Rewritten


cmake_minimum_required(VERSION 2.8)

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 



# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${RootDir}/Build/Libraries/Evolvix_Language/")
#file(REMOVE_RECURSE "${CMAKE_CURRENT_BINARY_DIR}/")



# Make sure the compiler can find include files from our ANTLR library. 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 



# call the CMake file for the ANTLR runtime
add_subdirectory ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/" )   # "ANTLR_C_Library"

# Make sure the linker can find the ANTLR library once it is built. 
link_directories ("${RootDir}/Build/Dependencies/ANTLR") 


# Make sure the compiler can find include files from our Boost library. 
include_directories ("${RootDir}/Source/Dependencies/Free/boost/boost_1_51_0/") 

# include the main include files as well
include_directories ("${RootDir}/Source/")

# include ANTLR output
include_directories ("${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/") 





# Make sure the compiler can find include files from the ANTLR C library as well as antlr3config.h  
include_directories ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/*.h") 
include_directories ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/*.h") 
include_directories (/usr/include/sys/) 







## add headers below to make CMake add headers to projects.
# define set of sources
# No GLOB on this occasion; there are only few files.
set ( Evolvix_Parser_Library_sources 

"${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/Evolvix_LanguageParser.h"
"${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/Evolvix_LanguageParser.c"

"${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/Evolvix_LanguageLexer.h"
"${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/Evolvix_LanguageLexer.c"

"${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Evolvix_File_Initial_Parsing.h"
"${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/Evolvix_File_Initial_Parsing.c"

"${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.h"
"${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.cpp"


"${RootDir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h"

)






#Construct the library
add_library(Evolvix_Parser_Library STATIC 
    ${Evolvix_Parser_Library_sources} 
)


# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
add_dependencies( Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library )

# Link the Evolvix_Parser_Library to the ANTLR library. 
target_link_libraries (Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library) 



