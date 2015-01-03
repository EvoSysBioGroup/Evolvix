#!/bin/sh
cd ~/userdir/Evolvix-working/Build/ 
ctest --version
ctest -R ${_NMI_TASKNAME}
