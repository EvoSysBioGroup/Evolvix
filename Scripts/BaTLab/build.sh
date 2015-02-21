#!/bin/sh

set -e

git config --global user.name "Evolvix"
git config --global user.email loewe@wisc.edu

build_dir=~/userdir/repo/Build/

mkdir $build_dir
cd $build_dir

cmake -DCMAKE_BUILD_TYPE=Release ../CMake
cmake --build . -- -j

exit $?

