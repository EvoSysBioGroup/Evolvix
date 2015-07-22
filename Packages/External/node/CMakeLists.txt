
# Tanner Engbretson 2015-06-01

#### 
#
#  This file only specifies the name of the target, 
#  not the name of the binary created.
#
#  The binary name needs to be changed in the node original build files.
#   - Problem with moving after build => then make / XCode do not know 
#     that the file is still there; copying it makes consistency problems...
#   - potential solution: CPack time...



include(ProcessorCount)
ProcessorCount(NUM_PROCS)

set(NODE_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/node-v0.12.0")

execute_process(
  WORKING_DIRECTORY "${NODE_SRC_DIR}"
  COMMAND python configure
)

if(WIN32)
  add_custom_target(node
    COMMAND vcbuild.bat noprojgen nosign x64
    WORKING_DIRECTORY "${NODE_SRC_DIR}"
  )
else()
  add_custom_target(node
    COMMAND make -j ${NUM_PROCS}
    WORKING_DIRECTORY "${NODE_SRC_DIR}"
  )
endif()

add_executable(NODE_BINARY IMPORTED GLOBAL)
add_dependencies(NODE_BINARY node)

if(WIN32)
  set_target_properties(NODE_BINARY PROPERTIES
    IMPORTED_LOCATION "${NODE_SRC_DIR}/Release/node.exe"
  )
else()
  set_target_properties(NODE_BINARY PROPERTIES
    IMPORTED_LOCATION "${NODE_SRC_DIR}/out/Release/node"
  )
endif()

set(NPM_SRC "${NODE_SRC_DIR}/deps/npm/bin/npm-cli.js")
add_custom_target(npm
  COMMAND NODE_BINARY "${NPM_SRC}" install npm
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)
add_executable(NPM_BINARY IMPORTED GLOBAL)
add_dependencies(NPM_BINARY npm)
set_target_properties(NPM_BINARY PROPERTIES
  IMPORTED_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/node_modules/.bin/npm"
)
