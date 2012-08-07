
##########################################################################################
##
##	Project Name:        
##
##  Project Description: 
##
##########################################################################################




##########################################################################################
#
#  General project setup.
#

# Sets the minimum version of CMake that should run this script.  Earlier version will exit.
CMAKE_MINIMAL_REQUIRED (9.9)  #  <- CHANGE THIS
#        *CHANGE THIS* |^^^|
#  (2.8.1 is current as of when this template was written)


# The name of your project
PROJECT        ("***Your_Project_Name***")  #  <- CHANGE THIS
# *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^|


# This policy tells CMake that relative paths in LINK_DIRECTORIES() should be treated as relative to CMAKE_CURRENT_SOURCE_DIR
# This behavior was different in versions prior to 2.8.1, where they were treated as relative to CMAKE_CURRENT_BUILD_DIR
cmake_policy(SET CMP0015 NEW)

#
#*****************************************************************************************





##########################################################################################
#
#  Set the directory path variables that we will use often
#

# Set the root directory to be at Top Level Evolvix folder so we can navigate from the top down
SET(Evolvix_root_path "${CMAKE_CURRENT_SOURCE_DIR}/../../..")  #  <- *CHANGE THIS*
#                                 *CHANGE THIS*  |^^^^^^^^^|
# Count the number of sub-directories below the main Evolvix folder, and that's the # of /.. to use.
# So if your project is in Evolvix/Source/Libraries/_your/project/path, then you should change the
#                                 |---1--|----2----|--3--|---4---|--5-|
# above line to /../../../../..

# Set the sub-project relative path within the Build, Test, and Source folders
SET(Project_Relative_Path  "_your/project/path")  #  <- *CHANGE THIS*
#            *CHANGE THIS* |^^^^^^^^^^^^^^^^^^|

# Set the project specific Build, Tests, and Source paths
SET(Project_Base_Path      "${Evolvix_root_path}/Source/${Project_Relative_Path}")
SET(Project_Source_Path    "${Evolvix_root_path}/Source/${Project_Relative_Path}/Source")
SET(Project_Build_Path     "${Evolvix_root_path}/Build/${Project_Relative_Path}")
SET(Project_Tests_Path     "${Evolvix_root_path}/Tests/${Project_Relative_Path}")

# Set the Evolvix_Headers dir
SET(Evolvix_Headers_Path   "${Evolvix_root_path}/Evolvix_Headers")

# Set dependency base paths
SET(Free_Deps_Path         "${Evolvix_root_path}/Source/Dependencies/Free")
SET(GPL_Deps_Path          "${Evolvix_root_path}/Source/Dependencies/GPL")
SET(NonFree_Deps_Path      "${Evolvix_root_path}/Source/Dependencies/NonFree")

#
#*****************************************************************************************





##########################################################################################
#
#  Add dependencies to your project

#-----------------------------------------------------------------------------------------
#
#  EXAMPLE: Add a dependency that your project needs if it can be built with CMake
#           The dependency will be built when this runs by using the ADD_SUBDIRECTORY call.
#

# Name:        Dependency Example #1
# Description: This dependency let's us ...
ADD_SUBDIRECTORY ("${Free_deps_path}/Your/Dependencies/Number1/")  #  <- CHANGE THIS
#   *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|


#-----------------------------------------------------------------------------------------
#
#  EXAMPLE: Add a dependency with a pre-built library
#           Includes the headers and tells the linker where the binary files are
#

# Name:        Dependency Example #2
# Description: This dependency let's us ...
INCLUDE_DIRECTORIES ("${Free_deps_path}/_Your/Dependencies/Number2/include/")  #  <- CHANGE THIS
#      *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|

# Include the build path for Dependency #2
TARGET_LINK_LIBRARIES ("${Free_deps_path}/_Your/Dependencies/Number2/build/")  #  <- CHANGE THIS
#        *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|



#-----------------------------------------------------------------------------------------
#
#  EXAMPLE: These are examples of header only dependencies
#

# Include the files for dependency #3.  This let's us use this feature...
INCLUDE_DIRECTORIES ("${Free_deps_path}/_Your/Dependencies/Number3/include/")  #  <- CHANGE THIS
#      *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|

# Include the files for dependency #...  This let's us use that feature...
INCLUDE_DIRECTORIES ("${Free_deps_path}/_Your/Dependencies/Number3/include/")  #  <- CHANGE THIS
#      *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|

#
#*****************************************************************************************




##########################################################################################
#
#  Finally, add the locations for Evolvix related headers and source if necessary

# include the header locations for the main Evolvix_Headers location and any sub-projects your project needs as well
INCLUDE_DIRECTORIES ("${Evolvix_Headers_Path}/") 
INCLUDE_DIRECTORIES ("${Evolvix_Headers_Path}/_Your_Project/")                    #  <- CHANGE THIS
#                              *CHANGE THIS* |^^^^^^^^^^^^^|
INCLUDE_DIRECTORIES ("${Evolvix_Headers_Path}/_Other_Projects_As_Necessary.../")  #  <- CHANGE THIS
#                              *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|

#
#*****************************************************************************************



##########################################################################################
#
#  Identify all the files that are necessary to the project
#

# Capture a list of all the header files for your project
FILE(GLOB Project_Headers_List "${Evolvix_Headers_Path}/_your_project/*.hpp")  #  <- CHANGE THIS
#                                        *CHANGE THIS* |^^^^^^^^^^^^^|
LIST(APPEND Project_Headers_List "${Evolvix_Headers_Path}/_your_project.hpp")  #  <- CHANGE THIS
#                                          *CHANGE THIS* |^^^^^^^^^^^^^|

# Capture a list of all the source files for the project
FILE(GLOB_RECURSE Project_Source_Files "${Project_Source_Path}/*.cpp")

# Add other files
LIST(APPEND Project_Headers_List "path1/file1.hpp" "path2/file.hpp" "...")  #  <- CHANGE THIS
#                  *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|
LIST(APPEND Project_Source_List "path3/file3.cpp" "path4/file4.cpp" "...")  #  <- CHANGE THIS
#                 *CHANGE THIS* |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|

#
#*****************************************************************************************


# Set the output dirs so that all build files go into the appropriate Build directory
SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${Project_Build_Path}")
SET(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${Project_Build_Path}")
SET(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${Project_Build_Path}")


# Build the library (only use with library projects!)
ADD_LIBRARY(Project_Library STATIC "${Project_Headers_List}" "${Project_Source_Files}")


# Check to see if this is the first level where CMake was called from.
# And if it is, then build the IDE/make system.
IF("${PROJECT_NAME}" EQUAL "${CMAKE_PROJECT_NAME}")

	# Delete the entire directories where content is dynamically generated
	# This is in here so that the dirs are not removed when building just for the library.
	FILE(REMOVE_RECURSE "${Project_Build_Path}/")
	FILE(REMOVE_RECURSE "${Project_Tests_Path}/")

	# Set the executable path so the IDE builds the final binary in the Tests directory
	SET(EXECUTABLE_OUTPUT_PATH "${Project_Tests_Path}")

	# Copy the input files for the tests
	FILE(COPY "${Project_Base_Path}/Test/Test_Input" DESTINATION "${Project_Tests_Path}/Test_Input"

	# Capture a list of all the files for testing the project
	FILE(GLOB_RECURSE Project_Test_Header_Files "${Project_Base_Path}/Test/*.hpp")
	FILE(GLOB_RECURSE Project_Test_Source_Files "${Project_Base_Path}/Test/*.cpp")

	# Specify the executable that will be used for development and testing
	ADD_EXECUTABLE(TestMain "${Project_Test_Source_Files}" "${Project_Test_Header_Files}")
	TARGET_LINK_LIBRARIES(TestMain Project_Library)
	
	#This line came from the internets.  Supposed to work to move executable post-build. Try if needed.
	#INSTALL(TARGETS TestMain DESTINATION ${Project_Tests_Path})
ENDIF("${PROJECT_NAME}" EQUAL "${CMAKE_PROJECT_NAME}")
