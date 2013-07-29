
PROJECT(Internal_Representation)

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Source/Protobuf" "${EVOLVIX_BUILD_INTREP_DIR}/Protobuf")

file(GLOB Internal_Rep_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Internal_Rep_Lib OBJECT STATIC 
	"${EVOLVIX_HEADER_DIR}/Internal_Rep.hpp" 
	${Internal_Rep_CPP_Files}
)

target_link_libraries(Internal_Rep_Lib
    Evolvix_Protobuf_Lib
)


add_dependencies(Internal_Rep_Lib boost)

