@ECHO OFF
REM #  @file  Configure_Evolvix_Project_VS.bat
REM #
REM #  Licensing of this file is governed by the Evolvix Contributors License Agreement
REM #  as described at http://evolvix.org/intro/legal
REM #
REM #  The license chosen for this file is the BSD-3-Clause
REM #  ( http://opensource.org/licenses/BSD-3-Clause ):
REM #
REM #  Copyright (c) 2/18/14  Authors and contributors as listed in the corresponding
REM #                code repository of this file and associated organizations if applicable.
REM #                All rights reserved.
REM #/////////////////////////////////////////////////////////////////////////////
REM #  Redistribution and use in source and binary forms, with or without modification,
REM #  are permitted provided that the following conditions are met:
REM #   - Redistributions of source code must retain the above copyright notice,
REM #     this list of conditions and the following disclaimer.
REM #   - Redistributions in binary form must reproduce the above copyright notice,
REM #     this list of conditions and the following disclaimer in the documentation
REM #     and/or other materials provided with the distribution.
REM #   - Neither the names of authors nor the names of their organizations nor
REM #     the names of other contributors to the project may be used to endorse or promote
REM #     products derived from this software without specific prior written permission.
REM #  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
REM #  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
REM #  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
REM #  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
REM #  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
REM #  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
REM #  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
REM #  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
REM #  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
REM #  OF THE POSSIBILITY OF SUCH DAMAGE.
REM #/////////////////////////////////////////////////////////////////////////////

IF NOT EXIST ..\Build mkdir ..\Build

pushd ..\Build
IF EXIST "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\bin\cl.exe" (
    cmake -G"Visual Studio 12 Win64" ../CMake
) ELSE (
    IF EXIST "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\bin\cl.exe" (
        cmake -G"Visual Studio 11 Win64" ../CMake
    ) ELSE (
        IF EXIST "C:\Program Files\Microsoft Visual Studio 12.0\VC\bin\cl.exe" (
            cmake -G"Visual Studio 12" ../CMake
        ) ELSE (
            IF EXIST "C:\Program Files\Microsoft Visual Studio 11.0\VC\bin\cl.exe" (
                cmake -G"Visual Studio 11" ../CMake
            ) ELSE (
                @echo on
                echo No supported Visual Studio install found.
                EXIT /B
            )
        )
    )
)

cmake -P ../CMake/Utilities/Update_Sundials_Runtime.cmake

popd

