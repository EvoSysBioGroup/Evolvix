#!/bin/bash

platform="unknown"
unamestr="$(uname)"
if [[ $unamestr == "Linux" ]]; then
	platform="linux"
elif [[ $unamestr == "Darwin" ]]; then
	plaftorm="mac"
else
	echo "ERROR: Unsupported platform: ${unamestr}. Platforms supported by Evolvix: Linux, Mac, and Windows" >&2
	exit 1
fi

mkdir -p ../Build
cd ../Build
rm -f ./CMakeCache.txt

#platform is guaranteed to be valid by this point
if [[ $platform == "linux" ]]; then
	cmake -G "CodeBlocks - Unix Makefiles" -D CMAKE_BUILD_TYPE=Debug ../CMake
elif [[ $plaftorm == "mac" ]]; then
	cmake -G "Xcode" ../Cmake
else
	echo "ERROR: Should not reach this line." >&2
fi


#cmake -G "Xcode" ../CMake/ --trace
#cmake -G "Xcode" -DDocsOnly=ON ../CMake/
