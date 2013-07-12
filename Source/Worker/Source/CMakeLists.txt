

# Now bring in all the global project variables
# This needs to be set relative to the initially called listsfile since the root path isn't set yet.
# The full project root path will be handled in the following file.
INCLUDE("${CMAKE_CURRENT_LIST_DIR}/../../../CMake/Evolvix_Global_Config.cmake")


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the Worker library
file(GLOB Worker_Headers "${EVOLVIX_SOURCE_DIR}/Evolvix_Headers/*.hpp")

#Gather all the .cpp files for the Worker Library
file(GLOB Worker_CPP_Files "./Worker.cpp")

#Construct the library
add_library(Worker_Lib STATIC 
	${Worker_Headers} 
	${Worker_CPP_Files})

#Include project header dir
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/Protobuf/include")

MESSAGE("CMAKE_MODULE_PATH=${CMAKE_MODULE_PATH}")

#Include all the dependency packages
find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(IDAS REQUIRED)
include_directories("${IDAS_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories(${MUPARSER_INCLUDE_DIR})
