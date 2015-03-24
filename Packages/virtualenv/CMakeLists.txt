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

function(pip_install TARGET_NAME MODULE_NAME)
  foreach(BIN ${ARGN})
    if(TARGET ${BIN})
      return()
    endif()
    add_executable(${BIN} IMPORTED GLOBAL)
    set_target_properties(${BIN} PROPERTIES
      IMPORTED_LOCATION "${VIRTUALENV_BIN_DIR}/${BIN}"
    )
  endforeach()
  if(TARGET ${TARGET_NAME})
    return()
  endif()
  add_custom_target(${TARGET_NAME}
    DEPENDS virtualenv
    COMMAND pip install -q ${MODULE_NAME}
  )
endfunction()

