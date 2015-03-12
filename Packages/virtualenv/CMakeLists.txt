set(VIRTUALENV_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/virtualenv-12.0.7)
set(VIRTUALENV_BIN_DIR "${CMAKE_CURRENT_BINARY_DIR}/bin" CACHE INTERNAL "")

find_package(PythonInterp)

add_custom_target(virtualenv
  WORKING_DIRECTORY "${VIRTUALENV_SRC_DIR}"
  COMMAND ${PYTHON_EXECUTABLE} virtualenv.py -q ${CMAKE_CURRENT_BINARY_DIR}
)

add_executable(python IMPORTED GLOBAL)
set_target_properties(python PROPERTIES
  IMPORTED_LOCATION "${VIRTUALENV_BIN_DIR}/python"
)

add_executable(pip IMPORTED GLOBAL)
set_target_properties(pip PROPERTIES
  IMPORTED_LOCATION "${VIRTUALENV_BIN_DIR}/pip"
)

function(pip_install MODULE_NAME MODULE_BIN)
  set(MODULE_PATH "${VIRTUALENV_BIN_DIR}/${MODULE_BIN}")
  add_executable(${MODULE_BIN} IMPORTED GLOBAL)
  set_target_properties(${MODULE_BIN} PROPERTIES
    IMPORTED_LOCATION "${MODULE_PATH}"
  )
  add_custom_target(${MODULE_NAME}
    DEPENDS virtualenv
    COMMAND pip install -q ${MODULE_NAME}
  )
endfunction()



