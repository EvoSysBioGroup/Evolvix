#!/bin/bash

set -e

if [[ $1 == "clean" ]]; then
	echo -n "Cleaning..."
	rm -rf build
	pushd ./src/evolvix_gui/ >> /dev/null
	npm run clean
	popd >> /dev/null
	echo "Done."
fi

[ -d ./build/bin ] || mkdir -p ./build/bin

#protobuf
if [[ $1 != "noproto" ]]; then
    pushd build/bin >> /dev/null
    [ -d protobuf ] || mkdir protobuf
    popd >> /dev/null
    export LD_LIBRARY_PATH=/usr/local/lib${LD_LIBRARY_PATH}
    protoc -I ./src/protobuf --cpp_out=./build/bin/protobuf ./src/protobuf/ProtoDict.proto
    cp ./src/protobuf/ProtoDict.proto ./build/bin/protobuf
fi

#build client js
if [[ $1 != "nobrowserify" ]]; then
	pushd ./src/evolvix_gui/ >> /dev/null
	npm run build
	popd >> /dev/null
fi

cd build
if [ $(uname) == "Darwin" ]; then
	cmake .. -G "Xcode" -Dgtest_disable_pthreads=ON
elif [ $(uname) == "Linux" ]; then
	#cmake .. -G "CodeBlocks - Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++
	cmake .. -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
fi
cd ..
