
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
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

MESSAGE("CMAKE_MODULE_PATH=${CMAKE_MODULE_PATH}")

