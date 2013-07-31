#!/bin/bash

rm -rf ../Build
mkdir -p ../Build
cd ../Build

ln -s "$(find ~/userdir/cmake* -type f -name cmake | grep bin)" ./cmake
ln -s "$(find ~/userdir/cmake* -type f -name ctest | grep bin)" ./ctest

export PATH="$(pwd):${PATH}"


./cmake --version
./cmake -D CMAKE_BUILD_TYPE="Debug" ../CMake/

make





