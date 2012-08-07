

# Loewe 2012-07-29 CMakeList.txt file for producing Evolvix_Language

######################################################
##
##	Evolvix_Language library package CMakelists
##
######################################################

# Set the root directory to be at Top Level Evolvix folder so we can navigate from the top down
set(RootDir "../../..")

# Remove the old clutter and start fresh
file(REMOVE_RECURSE ${RootDir}/Build/Libraries/Evolvix_Language/)
file(REMOVE_RECURSE ${RootDir}/Tests/Libraries/Evolvix_Language/)

# Add the clean dirs back in
file(MAKE_DIRECTORY ${RootDir}/Build/Libraries/Evolvix_Language/)
file(MAKE_DIRECTORY ${RootDir}/Tests/Libraries/Evolvix_Language/)


# Make sure the compiler can find include files from our ANTLR library. 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 


# call the CMake file for the ANTLR runtime
add_subdirectory ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/" "ANTLR_C_Library")


# Make sure the linker can find the ANTLR library once it is built. 
link_directories ("${RootDir}/Build/Dependencies/ANTLR")


# Make sure the compiler can find include files from our Boost library. 
include_directories ("${RootDir}/Source/Dependencies/Free/boost/boost_1_50_0/") 


# Include the standard headers
include_directories (/usr/include/sys/) 


# include the Evolvix_Language header locations as well
include_directories ("./Evolvix_Parser/ANTLR/output/") 
include_directories ("${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/") 
include_directories ("${RootDir}/Source/Evolvix_Headers/") 




## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Parser_Library_sources 
./Evolvix_Parser/ANTLR/output/Evolvix_LanguageParser.h
./Evolvix_Parser/ANTLR/output/Evolvix_LanguageParser.c
./Evolvix_Parser/ANTLR/output/Evolvix_LanguageLexer.h
./Evolvix_Parser/ANTLR/output/Evolvix_LanguageLexer.c
./Evolvix_Parser/MoveData_From_ANTLR_To_ModelParsed.cpp
"${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/MoveData_From_ANTLR_To_ModelParsed.h"
./Evolvix_Parser/ANTLR_call_to_start_parsing.c
"${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/ANTLR_call_to_start_parsing.h"
"${RootDir}/Source/Evolvix_Headers/Evolvix_Parsed_Model_type.h"
)


# Add executable called "EMain_exe" that is built from the source files 
# ${Evolvix_Parser_Library_sources}. The extensions are automatically found. 
# add_executable (EMain_exe ${Evolvix_Parser_Library_sources}) 

file(MAKE_DIRECTORY ${RootDir}/Tests/Libraries/Evolvix_Language/Evolvix_Parser/)
set(CMAKE_BINARY_DIR ${RootDir}/Tests/Libraries/Evolvix_Language/Evolvix_Parser/)

set(LIBRARY_OUTPUT_DIRECTORY "${RootDir}/Build/Libraries/Evolvix_Language/")
add_library ( Evolvix_Parser_Library STATIC ${Evolvix_Parser_Library_sources} )



# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
add_dependencies( Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library )


# Link the Evolvix_Parser_Library to the ANTLR library. 
target_link_libraries (Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library) 



