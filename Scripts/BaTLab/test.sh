#!/bin/sh

[ ! -d repo/Build/ ] && echo No build dir found. && exit 1

cd repo/Build

if [ "${_NMI_TASKNAME}" != "Evolvix_Tests" ]; then
  echo Task: ${_NMI_TASKNAME}
  ctest -VV -R ${_NMI_TASKNAME}
fi
