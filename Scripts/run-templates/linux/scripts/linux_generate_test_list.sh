#!/bin/sh
[ -e ~/userdir/tasklist.nmi ] && rm ~/userdir/tasklist.nmi
touch ~/userdir/tasklist.nmi

cd ~/userdir/Evolvix-working/Build/ 
ctest -N | \
  tail -n +3 | \
  awk '{print $3}' > ../tasklist.nmi

cat ~/userdir/tasklist.nmi

exit $?
