#!/bin/bash

mkdir -p ../Build
cd ../Build
rm -f ./CMakeCache.txt
cmake -G "Xcode" ../CMake/
#cmake -G "Xcode" ../CMake/ --trace
#cmake -G "Xcode" -DDocsOnly=ON ../CMake/
