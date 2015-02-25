#!/bin/sh

set -e

[ -e ~/userdir/tasklist.nmi ] && rm ~/userdir/tasklist.nmi
touch ~/userdir/tasklist.nmi

[ -d  "repo/Build" ] && cd repo/Build

ctest -N | \
  awk '/ Test / {print $3}' > ~/userdir/tasklist.nmi

cat ~/userdir/tasklist.nmi

exit 0
