#!/bin/bash

platform="unknown"
unamestr="$(uname)"
if [[ $unamestr == "Linux" ]]; then
	platform="linux"
elif [[ $unamestr == "Darwin" ]]; then
	plaftorm="mac"
else
	echo "ERROR: Unsupported platform. Supported platforms: Linux, Mac" >&2
	exit 1
fi

mkdir -p ../Build
cd ../Build
rm -f ./CMakeCache.txt

#platform is guaranteed to be valid by this point
if [[ $platform == "linux" ]]; then
	generator="Unix Makefiles"
elif [[ $plaftorm == "mac" ]]; then
	generator="Xcode" 
else
	echo "ERROR: Should not reach this line." >&2
fi

cmake -G "$generator" ../CMake/
#cmake -G "Xcode" ../CMake/ --trace
#cmake -G "Xcode" -DDocsOnly=ON ../CMake/
