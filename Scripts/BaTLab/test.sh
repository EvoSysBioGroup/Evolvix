#!/bin/sh

echo WTF
echo `pwd` 1>&2
echo `pwd`
echo `ls`

[ -d ~/userdir/repo/Build/ ] && cd ~/userdir/repo/Build && wtf...
[ -d repo/Build/ ] && cd repo/Build && fu...

echo Task: ${_NMI_TASKNAME}

ctest --version
ctest -R ${_NMI_TASKNAME}
