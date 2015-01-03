#!/bin/sh

git config --global user.name "Evolvix"
git config --global user.email loewe@wisc.edu

cd ~/userdir/Evolvix-working/Build_Scripts/
python Evolvix.py --build Release
exit $?

