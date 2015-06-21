
find_package(PythonInterp REQUIRED)

if(${PYTHON_VERSION_MAJOR} GREATER 2)
    message(WARNING "Node is not currently compatible with Python version 3 or greater. Bypassing node configuration. The GUI will not be available.")
    return()
endif()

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
