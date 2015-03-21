#!/bin/bash

set -e

git config --global user.name "Evolvix"
git config --global user.email loewe@wisc.edu

cd BaTLab

uname_result=$(uname)
if [[ "$uname_result" == "Linux" ]]; then
    tar -xzvf *Linux*.tar.gz
    mv cmake-*-x86_64 ../cmake
elif [[ "$uname_result" == "Darwin" ]]; then
    tar -xzvf *Darwin*.tar.gz
    mv cmake-*-x86_64/CMake.app/Contents ../cmake
fi

cd ..

build_dir=~/userdir/repo/Build/
mkdir $build_dir
cd $build_dir

cmake_bin=~/userdir/cmake/bin/cmake
$cmake_bin -DCMAKE_BUILD_TYPE=Release ../CMake

