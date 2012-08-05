

# Loewe 2012-07-29 CMakeList.txt file for producing Evolvix_Library
# Loewe 2012-08-05 adjusted name of Evolvix_Parsed_Model.h

set(RootDir "../../../..") # Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.

# Make sure the compiler can find include files from our ANTLR library. 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 
include_directories ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 

# call the CMake file for the ANTLR runtime
add_subdirectory ("${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/" "ANTLR_C_Library")

# Make sure the linker can find the ANTLR library once it is built. 
link_directories ("${RootDir}/Build/Dependencies/ANTLR") 
            # older versions:
            ### link_directories (../../Dependencies/ANTLR_C_Library/libantlr3c-3.4/Build/) 
            #######link_directories (${Simulator007_BINARY_DIR}/ANTLRv3.3) 



# Make sure the compiler can find include files from our Boost library. 
include_directories ("${RootDir}/Source/Dependencies/Free/boost/boost_1_50_0/") 

            # specify paths in headers.. (include boost/...)
            # include_directories ("${RootDir}/Dependencies/Free/boost/boost_1_50_0/boost/") 
            # include_directories (${Simulator007_SOURCE_DIR}/BOOST/multi_index) 
            # include_directories (${Simulator007_SOURCE_DIR}/BOOST/multi_index/detail) 


            # Make sure the linker can find the BOOST libraries once they are built. 
            # not needed at the moment since we don't need to precompile so far
            # link_directories (${Simulator007_BINARY_DIR}/../Binaries-External/BOOST-libraries) 


# include the main include files as well
include_directories ("${RootDir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/") 
include_directories ("${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/") 
include_directories ("${RootDir}/Source/Evolvix_Headers/") 
include_directories (/usr/include/sys/) 


            # include_directories (${Simulator007_SOURCE_DIR}/EMain/ANTLR-output-symlink) 
            # include_directories (${Simulator007_SOURCE_DIR}/EMain) 



## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Parser_Library_sources 
./ANTLR/output/Evolvix_LanguageParser.h
./ANTLR/output/Evolvix_LanguageParser.c
./ANTLR/output/Evolvix_LanguageLexer.h
./ANTLR/output/Evolvix_LanguageLexer.c
./MoveData_From_ANTLR_To_ModelParsed.cpp
"${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/MoveData_From_ANTLR_To_ModelParsed.h"
./ANTLR_call_to_start_parsing.c
"${RootDir}/Source/Evolvix_Headers/Evolvix_Parser/ANTLR_call_to_start_parsing.h"
"${RootDir}/Source/Evolvix_Headers/Evolvix_Parsed_Model.h"
)

# not needed files
    # main.cpp
    # solve_ODE_GSL_RungeKutta4.cpp
    # solve_ODE_GSL_RungeKutta4.h
    # model_ODE.cpp
    # model_ODE.h
    # produce_ODE_model_from_model_in_BOOST.cpp
    # produce_ODE_model_from_model_in_BOOST.h

# migrated files
    # ANTLR-output-symlink/eLanguageLexer.c
    # ANTLR-output-symlink/eLanguageParser.c
    # ANTLR-output-symlink/eLanguageLexer.h
    # ANTLR-output-symlink/eLanguageParser.h
    # model_parsed_in_BOOST.cpp
    # model_parsed_in_BOOST.h
    # produce_model_in_BOOST_from_parser_output.cpp
    # produce_model_in_BOOST_from_parser_output.h
    # parser-calling-code.c
    # parser-calling-code.h

# unclear if needed
    # "${RootDir}/Source/Evolvix_Headers/Evolvix_Parser.hpp"





# Add executable called "EMain_exe" that is built from the source files 
# ${Evolvix_Parser_Library_sources}. The extensions are automatically found. 
# add_executable (EMain_exe ${Evolvix_Parser_Library_sources}) 


set(LIBRARY_OUTPUT_DIRECTORY "${RootDir}/Build/Libraries/Evolvix_Language/")
add_library ( Evolvix_Parser_Library STATIC ${Evolvix_Parser_Library_sources} )



# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
add_dependencies( Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library )


# Link the Evolvix_Parser_Library to the ANTLR library. 
target_link_libraries (Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library) 



