

# Loewe 2012-07-29 CMakeList.txt file for producing the ANTLR 3.4 runtime library


# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 



# Create a library called "ANTLR_v_3_4_C_Runtime_Library", which is needed
# for using any ANTLR generated parser at runtime.
# includes the source files specified below. 


set(RootDir "../../../..") # Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.

# Not needed now ?
# set(LibraryBasePath "${RootDir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4") 
# The extension is already found. Any number of sources could be listed here. 




# define set of sources relative to CMakeList.txt file
set ( ANTLR_C_runtime_sources 
./libantlr3c-3.4/src/antlr3baserecognizer.c./libantlr3c-3.4/src/antlr3basetree.c./libantlr3c-3.4/src/antlr3basetreeadaptor.c./libantlr3c-3.4/src/antlr3bitset.c./libantlr3c-3.4/src/antlr3collections.c./libantlr3c-3.4/src/antlr3commontoken.c./libantlr3c-3.4/src/antlr3commontree.c./libantlr3c-3.4/src/antlr3commontreeadaptor.c./libantlr3c-3.4/src/antlr3commontreenodestream.c./libantlr3c-3.4/src/antlr3convertutf.c./libantlr3c-3.4/src/antlr3cyclicdfa.c./libantlr3c-3.4/src/antlr3debughandlers.c./libantlr3c-3.4/src/antlr3encodings.c./libantlr3c-3.4/src/antlr3exception.c./libantlr3c-3.4/src/antlr3filestream.c./libantlr3c-3.4/src/antlr3inputstream.c./libantlr3c-3.4/src/antlr3intstream.c./libantlr3c-3.4/src/antlr3lexer.c./libantlr3c-3.4/src/antlr3parser.c./libantlr3c-3.4/src/antlr3rewritestreams.c./libantlr3c-3.4/src/antlr3string.c./libantlr3c-3.4/src/antlr3tokenstream.c./libantlr3c-3.4/src/antlr3treeparser.c)


# Make sure the compiler can find include files from the ANTLR C library as well as antlr3config.h  
include_directories (./libantlr3c-3.4/include) 
include_directories (./libantlr3c-3.4/) 
include_directories (/usr/include/sys/) 


set(LIBRARY_OUTPUT_DIRECTORY "${RootDir}/Build/Dependencies/ANTLR")
add_library ( ANTLR_v_3_4_C_Runtime_Library STATIC ${ANTLR_C_runtime_sources} )



##old add_library ("${RootDir}/Build/Dependencies/ANTLR"  ${ANTLR_C_runtime_sources} )
