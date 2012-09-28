

# Loewe 2012-08-05 CMakeList.txt file for producing the evolvix library - test files
# Loewe 2012-09-27 Adjust to new cmake...


# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 




cmake_minimum_required (VERSION 2.8) 


# The name of our project is "Evolvix_Parser_Library_test". CMakeLists files in this project can 
# refer to the root source directory of the project as ${Evolvix_Parser_Library_test_SOURCE_DIR} and 
# to the root binary directory of the project as ${Evolvix_Parser_Library_test_BINARY_DIR}. 
project (Evolvix_Parser_Library_test)



## The following does not work yet --- LL
# std C libraries
# find_package(stdlibs REQUIRED)


# Recurse into the specified subdirectories. This does not actually 
# cause another cmake executable to run. The same process will walk through 
# the project's entire directory structure. 
add_subdirectory ("../Evolvix_Parser" "Evolvix_Parser") 





# Make sure the compiler can find include files from our ANTLR library. 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 

# Make sure the compiler can find include files from our Boost library. 
include_directories ("${RootDir}/Source/Dependencies/Free/boost/boost_1_51_0/") 

# include the main include files as well
include_directories (/usr/include/sys/) 
include_directories ("${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/") 
include_directories ("${RootDir}/Source/") 

# above is the new policy, below what I had in the code unitl Sept 2012
#include_directories ("${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/") 
#include_directories ("${RootDir}/Source/Evolvix_Headers/") 







# define set of sources
set ( Evolvix_Parser_Library_test_sources 
./main.cpp
./Deletable/Evolvix_IR_Test_Function.cpp
../../../Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Evolvix_Internal_Representation_Generate_ODEs.h
../../../Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Evolvix_File_Initial_Parsing.h 
)

# ../Evolvix_Parser//ANTLR/output/Evolvix_LanguageParser.h
# ../Evolvix_Parser//ANTLR/output/Evolvix_LanguageParser.c
# ../Evolvix_Parser//ANTLR/output/Evolvix_LanguageLexer.h
# ../Evolvix_Parser//ANTLR/output/Evolvix_LanguageLexer.c
# ../Evolvix_Parser//MoveData_From_ANTLR_To_ModelParsed.cpp
# "${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/MoveData_From_ANTLR_To_ModelParsed.h"
# ../Evolvix_Parser//ANTLR_call_to_start_parsing.c
# "${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/ANTLR_call_to_start_parsing.h"
# "${RootDir}/Source/Evolvix_Headers/Evolvix_Parsed_Model.h"


# Add executable called "Evolvix_Parser_Library_test" that is built from the source files 
# ${Evolvix_Parser_Library_test_sources}. The extensions are automatically found. 
add_executable (Evolvix_Parser_Library_test  ${Evolvix_Parser_Library_test_sources}) 


# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
add_dependencies(Evolvix_Parser_Library_test Evolvix_Parser_Library)

# Link the executable to the ANTLR library. 
target_link_libraries (Evolvix_Parser_Library_test Evolvix_Parser_Library) 





