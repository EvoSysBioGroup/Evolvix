
cd repo\Build

REM The BaTLab does not have the MSVC environment set up, so we need to do this manually
REM It worked fine until using Hunter, which fails if this variable is not set
REM But it should be set regardless of Hunter or not.

set VS120COMNTOOLS=C:\Program Files (x86)\Microsoft Visual Studio 12.0\Common7\Tools\
call "%VS120COMNTOOLS%..\..\VC\vcvarsall.bat"

..\..\cmake\bin\cmake -G"Visual Studio 12 Win64" ..\CMake\

..\..\cmake\bin\cmake -P ..\CMake\Utilities\Update_Runtime.cmake

if exist msbuild.cmake (
    ..\..\cmake\bin\cmake -P "msbuild.cmake"
) else (
    ..\..\cmake\bin\cmake --build . --config Release
)

if errorlevel 1 goto scriptfailed

exit /b 0

:scriptfailed
exit /b 1
