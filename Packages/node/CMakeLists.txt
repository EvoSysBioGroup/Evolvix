include(ProcessorCount)
ProcessorCount(NUM_PROCS)






set(NODE_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/node-v0.12.0")


execute_process(
  WORKING_DIRECTORY "${NODE_SRC_DIR}"
  COMMAND python configure
)

if(WIN32)
  
else()
  add_custom_target(node
    COMMAND make -j ${NUM_PROCS}
    WORKING_DIRECTORY "${NODE_SRC_DIR}"
  )
  add_executable(NODE_BINARY IMPORTED GLOBAL)
  add_dependencies(NODE_BINARY node)
  set_target_properties(NODE_BINARY PROPERTIES
    IMPORTED_LOCATION "${NODE_SRC_DIR}/out/Release/node"
  )
endif()

set(NPM_SRC "${NODE_SRC_DIR}/deps/npm/bin/npm-cli.js")
add_custom_target(npm
  COMMAND NODE_BINARY "${NPM_SRC}" install npm
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)

