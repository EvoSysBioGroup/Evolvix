#!/bin/bash

rm -rf ../Build
mkdir -p ../Build
cd ../Build

./cmake --version
./cmake -D CMAKE_BUILD_TYPE="Debug" ../CMake/



