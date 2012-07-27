

# Loewe 2012-07-10 CMakeList.txt file for producing Evolvix_Library



# Make sure the compiler can find include files from our ANTLR library. 
include_directories (../../Dependencies/ANTLR_C_Library/libantlr3c-3.4/include) 
include_directories (../../Dependencies/ANTLR_C_Library/libantlr3c-3.4/) 
#######include_directories (${Simulator007_SOURCE_DIR}/ANTLRv3.3) 



# Make sure the linker can find the ANTLR library once it is built. 
link_directories (../../Dependencies/ANTLR_C_Library/libantlr3c-3.4/Build/) 
#######link_directories (${Simulator007_BINARY_DIR}/ANTLRv3.3) 


# Make sure the compiler can find include files from our BOOST library. 
include_directories (${Simulator007_SOURCE_DIR}/BOOST) 
include_directories (${Simulator007_SOURCE_DIR}/BOOST/boost) 
include_directories (${Simulator007_SOURCE_DIR}/BOOST/multi_index) 
include_directories (${Simulator007_SOURCE_DIR}/BOOST/multi_index/detail) 
# Make sure the linker can find the BOOST libraries once it is built. 
link_directories (${Simulator007_BINARY_DIR}/../Binaries-External/BOOST-libraries) 


# include the main include files as well
include_directories (${Simulator007_SOURCE_DIR}/EMain/ANTLR-output-symlink) 
include_directories (${Simulator007_SOURCE_DIR}/EMain) 




# define set of sources
set ( EMain_sources 
main.cpp
solve_ODE_GSL_RungeKutta4.cpp
solve_ODE_GSL_RungeKutta4.h
model_ODE.cpp
model_ODE.h
produce_ODE_model_from_model_in_BOOST.cpp
produce_ODE_model_from_model_in_BOOST.h
model_parsed_in_BOOST.cpp
model_parsed_in_BOOST.h
produce_model_in_BOOST_from_parser_output.cpp
produce_model_in_BOOST_from_parser_output.h
parser-calling-code.c
parser-calling-code.h
ANTLR-output-symlink/eLanguageLexer.cANTLR-output-symlink/eLanguageParser.c
ANTLR-output-symlink/eLanguageLexer.hANTLR-output-symlink/eLanguageParser.h
)




# Add executable called "EMain_exe" that is built from the source files 
# ${EMain_sources}. The extensions are automatically found. 
add_executable (EMain_exe ${EMain_sources}) 

# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
add_dependencies(EMain_exe ANTLR_v_3_4)

# Link the executable to the ANTLR library. 
target_link_libraries (EMain_exe ANTLR_v_3_4) 


