
@ECHO OFF

mkdir ..\Build
pushd ..\Build
cmake -G"Visual Studio 11 Win64" ../CMake
popd

