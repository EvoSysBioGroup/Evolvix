#!/bin/bash

[ ! -d repo/Build/ ] && echo No build dir found. && exit 1

cd repo/Build
cpack

mkdir ../../Packages
mv Evolvix_*.tar.gz ../../Packages/
cd ../../
tar -czvf results.tar.gz  Packages

exit

