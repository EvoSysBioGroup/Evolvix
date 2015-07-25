cmake_minimum_required (VERSION 3.1.0)
PROJECT (ZLIB_EXAMPLES)

#-----------------------------------------------------------------------------
# Setup include Directories
#-----------------------------------------------------------------------------
INCLUDE_DIRECTORIES (${ZLIB_SOURCE_DIR})

#-----------------------------------------------------------------------------
# Add Tests
#-----------------------------------------------------------------------------

#-- Adding test for enough
add_executable (enough enough.c)
TARGET_NAMING (enough ${LIB_TYPE})
TARGET_C_PROPERTIES (enough ${LIB_TYPE} " " " ")
target_link_libraries (enough ${ZLIB_LIB_TARGET})

add_test (NAME enough COMMAND $<TARGET_FILE:enough>)

#-- Adding test for fitblk
add_executable (fitblk fitblk.c)
TARGET_NAMING (fitblk ${LIB_TYPE})
TARGET_C_PROPERTIES (fitblk ${LIB_TYPE} " " " ")
target_link_libraries (fitblk ${ZLIB_LIB_TARGET})

#add_test (NAME fitblk COMMAND $<TARGET_FILE:fitblk> #)

#-- Adding test for gun
if (NOT WIN32)
  add_executable (gun gun.c)
  TARGET_NAMING (gun ${LIB_TYPE})
  TARGET_C_PROPERTIES (gun ${LIB_TYPE} " " " ")
  target_link_libraries (gun ${ZLIB_LIB_TARGET})
endif (NOT WIN32)

#add_test (NAME gun COMMAND $<TARGET_FILE:gun> file1 file2)

#-- Adding test for gzappend
add_executable (gzappend gzappend.c)
TARGET_NAMING (gzappend ${LIB_TYPE})
TARGET_C_PROPERTIES (gzappend ${LIB_TYPE} " " " ")
target_link_libraries (gzappend ${ZLIB_LIB_TARGET})

add_test (NAME gzappend COMMAND $<TARGET_FILE:gzappend>)

#-- Adding test for gzjoin
add_executable (gzjoin gzjoin.c)
TARGET_NAMING (gzjoin ${LIB_TYPE})
TARGET_C_PROPERTIES (gzjoin ${LIB_TYPE} " " " ")
target_link_libraries (gzjoin ${ZLIB_LIB_TARGET})

add_test (NAME gzjoin COMMAND $<TARGET_FILE:gzjoin>)

#-- Adding test for gzlog
#add_executable (gzlog gzlog.c)
#TARGET_NAMING (gzlog ${LIB_TYPE})
#TARGET_C_PROPERTIES (gzlog ${LIB_TYPE} " " " ")
#target_link_libraries (gzlog ${ZLIB_LIB_TARGET})
#
#add_test (NAME gzlog COMMAND $<TARGET_FILE:gzlog>)

#-- Adding test for zpipe
add_executable (zpipe zpipe.c)
TARGET_NAMING (zpipe ${LIB_TYPE})
TARGET_C_PROPERTIES (zpipe ${LIB_TYPE} " " " ")
target_link_libraries (zpipe ${ZLIB_LIB_TARGET})

#add_test (NAME zpipe COMMAND $<TARGET_FILE:zpipe> file1 file2)

#-- Adding test for zran
add_executable (zran zran.c)
TARGET_NAMING (zran ${LIB_TYPE})
TARGET_C_PROPERTIES (zran ${LIB_TYPE} " " " ")
target_link_libraries (zran ${ZLIB_LIB_TARGET})

#add_test (NAME zran COMMAND $<TARGET_FILE:zran> file)

######################################################
#  examples for 64 bits
######################################################
if (HAVE_OFF64_T)
  #-- Adding test for enough64
  add_executable (enough64 enough.c)
  TARGET_NAMING (enough64 ${LIB_TYPE})
  TARGET_C_PROPERTIES (enough64 ${LIB_TYPE} "-D_FILE_OFFSET_BITS=64" " ")
  target_link_libraries (enough64 ${ZLIB_LIB_TARGET})

  add_test (NAME enough64 COMMAND $<TARGET_FILE:enough64>)

  #-- Adding test for fitblk64
  add_executable (fitblk64 fitblk.c)
  TARGET_NAMING (fitblk64 ${LIB_TYPE})
  TARGET_C_PROPERTIES (fitblk64 ${LIB_TYPE} "-D_FILE_OFFSET_BITS=64" " ")
  target_link_libraries (fitblk64 ${ZLIB_LIB_TARGET})

#  add_test (NAME fitblk64 COMMAND $<TARGET_FILE:fitblk64> #)
endif (HAVE_OFF64_T)
