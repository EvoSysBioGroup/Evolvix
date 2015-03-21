#!/bin/bash

set -e

build_dir=~/userdir/repo/Build/
cd $build_dir

cmake_bin=~/userdir/cmake/bin/cmake
$cmake_bin --build . -- -j

exit $?

