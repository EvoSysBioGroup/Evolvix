#
#  @file CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 4/3/15  Authors and contributors as listed in the corresponding
#                code repository of this file and associated organizations if applicable.
#                All rights reserved.
#/////////////////////////////////////////////////////////////////////////////
#  Redistribution and use in source and binary forms, with or without modification,
#  are permitted provided that the following conditions are met:
#   - Redistributions of source code must retain the above copyright notice,
#     this list of conditions and the following disclaimer.
#   - Redistributions in binary form must reproduce the above copyright notice,
#     this list of conditions and the following disclaimer in the documentation
#     and/or other materials provided with the distribution.
#   - Neither the names of authors nor the names of their organizations nor
#     the names of other contributors to the project may be used to endorse or promote
#     products derived from this software without specific prior written permission.
#  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
#  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
#  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
#  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
#  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
#  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
#  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
#  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
#  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
#  OF THE POSSIBILITY OF SUCH DAMAGE.
#/////////////////////////////////////////////////////////////////////////////

find_package(PythonInterp REQUIRED)

set(VIRTUALENV_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/virtualenv-12.0.7)
if(WIN32)
  set(VIRTUALENV_BIN_DIR "${CMAKE_CURRENT_BINARY_DIR}/Scripts" CACHE INTERNAL "")
else()
  set(VIRTUALENV_BIN_DIR "${CMAKE_CURRENT_BINARY_DIR}/bin" CACHE INTERNAL "")
endif()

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

