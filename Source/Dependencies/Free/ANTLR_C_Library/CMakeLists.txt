

# Loewe 2012-07-29 CMakeList.txt file for producing the ANTLR 3.4 runtime library


# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 

cmake_minimum_required (VERSION 2.8) 

set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
#set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
#set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
#set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${Root_Dir}/Build/Dependencies/ANTLR")   
#file(REMOVE_RECURSE "${CMAKE_CURRENT_BINARY_DIR}/")



# Create a library called "ANTLR_v_3_4_C_Runtime_Library", which is needed
# for using any ANTLR generated parser at runtime.
# includes the source files specified below. 


###### this breaks ANTLR:
##### Make sure the compiler can find include files from the ANTLR C library as well as antlr3config.h  
####include_directories ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 
####include_directories ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 
####include_directories (/usr/include/sys/) 



#Gather all the header files for the ANTLR library
file(GLOB ANTLR_Config_Headers "${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/*.h")
file(GLOB ANTLR_Core_Headers "${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/*.h")


#Gather all the .cpp files for the ANTLR Library
file(GLOB ANTLR_FILES "${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/src/*.c")


##### this may save antlr..... ################ TBD
# Make sure the compiler can find include files from the ANTLR C library as well as antlr3config.h  
include_directories (./libantlr3c-3.4/include) 
include_directories (./libantlr3c-3.4/) 
include_directories (/usr/include/sys/) 



#Construct the library
add_library(ANTLR_v_3_4_C_Runtime_Library STATIC 
    ${ANTLR_Config_Headers} 
	${ANTLR_Core_Headers} 
	${ANTLR_FILES} 
)





