#!/bin/bash
WORKING="$(pwd)"

# lets build node
pushd ../../Packages/node/0.10.32/ >> /dev/null
mkdir -p "${WORKING}/bin/linux/node"
./configure --prefix="${WORKING}/bin/linux/node"
make && make install

popd >> /dev/null
