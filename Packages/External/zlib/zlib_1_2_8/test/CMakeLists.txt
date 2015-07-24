cmake_minimum_required (VERSION 3.1.0)
PROJECT (ZLIB_TEST)

#-----------------------------------------------------------------------------
# Setup include Directories
#-----------------------------------------------------------------------------
INCLUDE_DIRECTORIES (${ZLIB_SOURCE_DIR})

#-----------------------------------------------------------------------------
# Add Tests
#-----------------------------------------------------------------------------

#-- Adding test for example
add_executable (zlib_example example.c)
TARGET_NAMING (zlib_example ${LIB_TYPE})
TARGET_C_PROPERTIES (zlib_example ${LIB_TYPE} " " " ")
target_link_libraries (zlib_example ${ZLIB_LIB_TARGET})

add_test (NAME zlib_example COMMAND $<TARGET_FILE:zlib_example>)

#-- Adding test for infcover
#add_executable (infcover infcover.c)
#TARGET_NAMING (infcover ${LIB_TYPE})
#TARGET_C_PROPERTIES (infcover ${LIB_TYPE} " " " ")
#target_link_libraries (infcover ${ZLIB_LIB_TARGET})
#
#add_test (NAME infcover COMMAND $<TARGET_FILE:infcover>)

#-- Adding test for minigzip
add_executable (minigzip ../minigzip.c)
TARGET_NAMING (minigzip ${LIB_TYPE})
TARGET_C_PROPERTIES (minigzip ${LIB_TYPE} " " " ")
target_link_libraries (minigzip ${ZLIB_LIB_TARGET})

#add_test (NAME minigzip COMMAND $<TARGET_FILE:minigzip>)


if (HAVE_OFF64_T)
  #-- Adding test for example64
  add_executable (zlib_example64 ../example.c)
  TARGET_NAMING (zlib_example64 ${LIB_TYPE})
  TARGET_C_PROPERTIES (zlib_example64 ${LIB_TYPE} "-D_FILE_OFFSET_BITS=64" " ")
  target_link_libraries (zlib_example64 ${ZLIB_LIB_TARGET})

  add_test (NAME zlib_example64 COMMAND $<TARGET_FILE:zlib_example64>)

  #-- Adding test for minigzip64
  add_executable (minigzip64 ../minigzip.c)
  TARGET_NAMING (minigzip64 ${LIB_TYPE})
  TARGET_C_PROPERTIES (minigzip64 ${LIB_TYPE} "-D_FILE_OFFSET_BITS=64" " ")
  target_link_libraries (minigzip64 ${ZLIB_LIB_TARGET})

#  add_test (NAME minigzip64 COMMAND $<TARGET_FILE:minigzip64>)
endif (HAVE_OFF64_T)
