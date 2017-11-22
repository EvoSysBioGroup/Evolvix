#
#  @file  Build_ANTLR.cmake.in
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 2/18/14  Authors and contributors as listed in the corresponding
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

if(NOT Grammar_File)
    message(FATAL_ERROR "Someone is attempting to use the grammar file processor template without passing a grammar file (Grammar_File) to the script.")
endif()

if(NOT Generated_Dest)
    message(FATAL_ERROR "Someone is attempting to use the grammar file processor template without passing a destination path (Generated_Dest) to the script.")
endif()

# Check if any of the generated files are out of date
get_filename_component(temp_base_name ${Grammar_File} NAME_WE)
file(GLOB existing_files "${Generated_Dest}/${temp_base_name}*.*")
list(LENGTH existing_files file_count)
set(grammar_is_current TRUE)
foreach(generated_file ${existing_files})
    if(NOT ("${generated_file}" IS_NEWER_THAN "${Grammar_File}"))
        set(grammar_is_current FALSE)
    endif()
endforeach()

if(grammar_is_current AND file_count EQUAL 5)
    return()
endif()

set(EVOLVIX_JAVA_FOUND TRUE)

if(NOT EVOLVIX_JAVA_FOUND)
    set(java_not_found_msg "Java failed to execute. Unable to process grammar file: ${Grammar_File}.")
    set(java_not_found_msg "${java_not_found_msg}\nThe time stamps on the grammar related files indicate the parser should be regenerated.")
    set(java_not_found_msg "${java_not_found_msg}\nThis can sometimes be caused by git cloning the files at different times, in which case you can ignore this.")
    set(java_not_found_msg "${java_not_found_msg}\nIf you changed the grammar intentionally, then you will need to install java runtime environment to use those changes.")
    set(java_not_found_msg "${java_not_found_msg}\nTry installing java from one of these sources. Either should work:")
    set(java_not_found_msg "${java_not_found_msg}\nhttp://www.oracle.com/technetwork/java/javase/downloads/index.html")
    set(java_not_found_msg "${java_not_found_msg}\nhttp://openjdk.java.net/")
    set(java_not_found_msg "${java_not_found_msg}\n******************************************************************")
    set(java_not_found_msg "${java_not_found_msg}\n* !! You will need to re-run cmake in order for the installation of java to be detected.")
    set(java_not_found_msg "${java_not_found_msg}\n******************************************************************")
    set(java_not_found_msg "${java_not_found_msg}\nUsing the unmodified parser sources from the repository to build the project in the meantime.")
    message(WARNING "${java_not_found_msg}")
    return()
endif()

set(ANTLR_OPTIONS -report -verbose)
set(ANTLR_COMMAND "/Library/Java/JavaVirtualMachines/jdk1.8.0_92.jdk/Contents/Home/bin/java" -jar "/Users/LL/LLRepositories/Evolvix_LL-Coding-General/Evolvix-working-2016-06-MAA-Fix-for-Brian---XcodeBuild/Packages/External/ANTLR/3.5.2/antlr-3.5.2-complete.jar" -o "${Generated_Dest}" ${ANTLR_OPTIONS})

if(NOT EXISTS "${Generated_Dest}")
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E make_directory "${Generated_Dest}"
    )
endif()

# Generate the files based on this grammar file
execute_process(
    COMMAND ${ANTLR_COMMAND} ${Grammar_File}
    RESULT_VARIABLE ANTLR_cmd_failed
    OUTPUT_VARIABLE ANTLR_cmd_out
    ERROR_VARIABLE  ANTLR_cmd_err
)

if(ANTLR_cmd_failed)
    set(antlr_failed_msg "ANTLR failed to execute correctly. Unable to process grammar file: ${Grammar_File}.\n")
    set(antlr_failed_msg "The standard output was: '${ANTLR_cmd_out}'\n")
    set(antlr_failed_msg "The error output was   : '${ANTLR_cmd_err}'\n")
    set(antlr_failed_msg "Using the unmodified parser sources from the repository to build the project in the meantime.")
    message(WARNING "${antlr_failed_msg}")
    return()
endif()

# C++11 doesn't like the case EOF statements that are generated by ANTLR, so replace them with an explicit cast
set(parser_cpp ${Generated_Dest}/${temp_base_name}Parser.cpp)
file(READ "${parser_cpp}" Parser_Cpp_File_Text)
string(REGEX REPLACE "case EOF" "case (ANTLR_UINT32)EOF" Updated_Parser_Cpp_Text "${Parser_Cpp_File_Text}")
file(WRITE "${parser_cpp}" "${Updated_Parser_Cpp_Text}")
