

REM cd Evolvix-working/Build_Scripts/
REM python Evolvix.py -c -b -G "Visual Studio 11 Win64" Release
REM python Evolvix.py -b -G "Visual Studio 11 Win64" Release
REM if errorlevel 1 goto scriptfailed

cd Evolvix-working\Build

..\..\cmake\bin\cmake -G"Visual Studio 11 Win64" ..\CMake\

..\..\cmake\bin\cmake -P ..\CMake\Utilities\Update_Sundials_Runtime.cmake

..\..\cmake\bin\cmake --build . --config Release
..\..\cmake\bin\cmake --build . --config Release

if errorlevel 1 goto scriptfailed

exit /b 0

:gitfailed
exit /b 1

:scriptfailed
exit /b 1

