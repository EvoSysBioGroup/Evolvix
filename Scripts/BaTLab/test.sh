#!/bin/bash

[ ! -d repo/Build/ ] && echo No build dir found. && exit 1

cd repo/Build

ctest_bin=~/userdir/cmake/bin/ctest

if [ "${_NMI_TASKNAME}" != "Evolvix_Tests" ]; then
  echo Task: ${_NMI_TASKNAME}
  $ctest_bin -VV -R ${_NMI_TASKNAME}
fi
