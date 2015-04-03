set(NODE_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/node-v0.12.0")

pip_install(gyp_installed "git+https://chromium.googlesource.com/external/gyp.git" gyp)

add_custom_target(outnode
  DEPENDS gyp_installed
  WORKING_DIRECTORY ${NODE_SRC_DIR}
  COMMAND gyp --no-parallel --depth . -f cmake
)
