#!/bin/bash

[ ! -d repo/Build/ ] && echo No build dir found. && exit 1

cd repo/Build

ctest_bin=~/userdir/cmake/bin/ctest

echo Task: ${_NMI_TASKNAME}
$ctest_bin -VV -R ${_NMI_TASKNAME}
