#!/bin/sh

set -e

[ -e ~/userdir/tasklist.nmi ] && rm ~/userdir/tasklist.nmi
touch ~/userdir/tasklist.nmi

[ -d  "repo/Build" ] && cd repo/Build

ctest -N | \
  tail -n +3 | \
  awk '{print $3}' > ../tasklist.nmi

cat ~/userdir/tasklist.nmi

exit 0
