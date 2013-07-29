
file(GLOB Evolvix_Protobuf_Headers "${EVOLVIX_HEADER_INTREP_DIR}/Evolvix_Protobuf*.h")
file(GLOB Evolvix_Protobut_CC_Files "${EVOLVIX_SOURCE_INTREP_DIR}/Source/Protobuf/Evolvix_Protobuf*.cc")
source_group("Evolvix_Protobuf\\Headers" FILES ${Evolvix_Proto_Headers})
source_group("Evolvix_Protobuf\\Source" FILES ${Evolvix_Proto_CC})

add_library(Evolvix_Protobuf_Lib STATIC 
	${Evolvix_Protobuf_Headers}
	${Evolvix_Protobut_CC_Files})

include_directories("${EVOLVIX_HEADER_INTREP_DIR}")

target_link_libraries(Evolvix_Protobuf_Lib
    ${PROTOBUF_LIBS}
)
    