
###
### CMakeList.txt file for producing the Evolvix_Worker Executable
###
### This binary ultimately parses e files and executes the simulations in them.
###


project ( Evolvix_Worker )


### Change log for this file.
# 2012-11-18 LLoewe Created file from CMakeList.txt for Evolvix_InternalFormat Library
#


cmake_minimum_required(VERSION 2.8)

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 



# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")


# include the main include files as well
include_directories ("${Root_Dir}/Source/")



#################### Protocol Buffers ######################

#### Generic ####

# Make sure the compiler can find include files from the Protocol Buffers library    
include_directories ("${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/include/") 
## Protocol Buffers as a runtime library is built independently...

# Make sure the linker can find the Protocol Buffers library once it is built. 
#link_directories ("${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/lib") 

#### Evolvix Specific ####


# include Protocol Buffers output
include_directories ("${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/") 



#################### Boost ######################

# Make sure the compiler can find include files from our Boost library. 
include_directories ("${Root_Dir}/Source/Dependencies/Free/boost/boost_1_51_0/") 



#################### ANTLR ######################

# Make sure the linker can find the ANTLR library once it is built. 
#link_directories ("${Root_Dir}/Build/Dependencies/ANTLR") 




# Make sure the compiler can find include files from the ANTLR C library as well as antlr3config.h  
include_directories ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 
include_directories ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 


# include ANTLR output
include_directories ("${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/") 


## call the CMake file for the ANTLR runtime not necessary, as we will call a library that will call this.?????
#
#if (NOT TARGET ANTLR_C_Library)
	add_subdirectory ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/" "ANTLR_C_Library" )  
#endif() 



# CMake complained if I just added the subdirectories with the target that was already called by a lower target. 
#          CMake Error at /Users/LL/LLRepositories/Evolvix-working/Source/Dependencies/Free/ANTLR_C_Library/CMakeLists.txt:49 (add_library):
#            add_library cannot create target "ANTLR_v_3_4_C_Runtime_Library" because
#            another target with the same name already exists.  The existing target is a
#            static library created in source directory
#            "/Users/LL/LLRepositories/Evolvix-working/Source/Dependencies/Free/ANTLR_C_Library".
#            See documentation for policy CMP0002 for more details.
#            
#          http://stackoverflow.com/questions/8439631/cmake-multiple-subprojects-using-the-same-static-library
#          A simple solution is to guard the add_subdirectory calls in both the client and the server CMake list file with an if using a TARGET conditional, i.e.:
#          		if (NOT TARGET plugin)
#          		    add_subdirectory("${CMAKE_SOURCE_DIR}/common/libplugin")
#          		endif() 
#          This prevents the libplugin sub-directory from being added more than once.
#          http://stackoverflow.com/questions/8439631/cmake-multiple-subprojects-using-the-same-static-library


#################### Evolvix_Parser library ######################


add_subdirectory ("${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_Parser/" "Evolvix_Parser_Library" )  

#link_directories ("${Root_Dir}/Build/Libraries/Evolvix_Language/Evolvix_Parser/") 


#################### Evolvix_InternalRepresentation library ######################


add_subdirectory ("${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/" "Evolvix_InternalFormat_Library" )  

#link_directories ("${Root_Dir}/Build/Libraries/Evolvix_Language/Evolvix_InternalFormat/") 








#################### This Compilation Unit: The Evolvix Worker ######################


## add headers below to make CMake add headers to projects.
# define set of sources
# No GLOB on this occasion; there are only few files.
set ( Evolvix_Worker_sources 

"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.cpp"

      "${Root_Dir}/Source/Worker/Evolvix_Worker_Main.cpp"




#
## Wrapper Classes that hide the ProtocolBuffer classes
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.cpp"
#"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.h"
#      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.cpp"


## The Automatically generated ProtocolBuffer classes
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Part.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Part.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Law.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Law.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Link_Action_To_Part.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Link_Action_To_Part.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Action.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Action.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query_TimeSeriesCount.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query_TimeSeriesCount.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Data_Variable.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Data_Variable.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Task.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Task.pb.cc"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__WorkUnit.pb.h"
#"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__WorkUnit.pb.cc"


)





#  use the following for a library
##Construct the library
#add_library(Evolvix_Parser_Library STATIC 
#    ${Evolvix_InternalFormat_Library_sources} 
#)



#Construct executables
add_executable( Evolvix_Worker     ${Evolvix_Worker_sources}  )


# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
#add_dependencies( Evolvix_InternalFormat_Library ANTLR_v_3_4_C_Runtime_Library )


add_dependencies( Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library )
add_dependencies( Evolvix_Worker Evolvix_Parser_Library  )
add_dependencies( Evolvix_Worker Evolvix_InternalFormat_Library  )

#include (CHECK_LIBRARY_EXISTS)
#check_library_exists ( ANTLR_v_3_4_C_Runtime_Library )
find_library ( variable ANTLR_v_3_4_C_Runtime_Library )
message ( "${variable}" )



# Link the Evolvix_Worker to its various libraries (that link to other libraries...). 
target_link_libraries (
		Evolvix_Worker
		Evolvix_Parser_Library
		Evolvix_InternalFormat_Library
		ANTLR_v_3_4_C_Runtime_Library     # "${Root_Dir}/Build/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR_C_Library/bin/Debug/libANTLR_v_3_4_C_Runtime_Library.a" 
		"${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/lib/libprotobuf.a"
) 


# what didn't work to include antlr:
## "${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/.libs/libantlr3c.a"  # 
		### "${Root_Dir}/Build/Libraries/Evolvix_Language/Evolvix_Parser/bin/Debug/libEvolvix_Parser_Library.a" # Evolvix_Parser_Library  



# Link the Evolvix_Parser_Library to the ANTLR library. 
# target_link_libraries (Evolvix_Parser_Library ANTLR_v_3_4_C_Runtime_Library) 








