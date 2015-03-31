cmake_minimum_required(VERSION 3.0)

set(NODE_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/node-v0.12.0")


execute_process(
  WORKING_DIRECTORY "${NODE_SRC_DIR}"
  COMMAND python configure
)

if(WIN32)
  
else()
  set(NODE_BIN "${NODE_SRC_DIR}/out/Release/node")
  add_custom_command(OUTPUT "${NODE_BIN}"
    COMMAND make -j 9    
  )
  add_executable(NODE ALIAS "${NODE_BIN}")
  add_custom_target(npm
    COMMAND NODE --version )
endif()

