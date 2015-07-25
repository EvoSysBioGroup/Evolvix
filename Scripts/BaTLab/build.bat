cd repo\Build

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
