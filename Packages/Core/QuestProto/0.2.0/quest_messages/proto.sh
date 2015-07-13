#!/bin/bash

src="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

mkdir -p build
build=$src/build
FILES=$src/*.proto

protoc -I=$src --cpp_out=$build $FILES




