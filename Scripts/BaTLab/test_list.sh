#!/bin/bash

set -e

[ -e ~/userdir/tasklist.nmi ] && rm ~/userdir/tasklist.nmi
touch ~/userdir/tasklist.nmi

[ -d  "repo/Build" ] && cd repo/Build

ctest_bin=~/userdir/cmake/bin/ctest
$ctest_bin --version
$ctest_bin -N | \
  awk '/ Test / {print $3}' > ~/userdir/tasklist.nmi

cat ~/userdir/tasklist.nmi

exit 0
