
file(GLOB Lex_Cast_Headers   "${EVOLVIX_SOURCE_DIR}/Evolvix_Headers/Tool/Lex_Cast.hpp")
file(GLOB Lex_Cast_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Lex_Cast_Lib STATIC 
	${Lex_Cast_Headers} 
	${Lex_Cast_CPP_Files})
	
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

add_dependencies(Lex_Cast_Lib boost)
