#!/bin/bash
WORKING="$(pwd)"

# lets build node
pushd ../../Packages/node/0.10.32/ >> /dev/null

mkdir -p "${WORKING}/bin/mac/node"
./configure --prefix="${WORKING}/bin/mac/node"
make && make install

popd >> /dev/null

# copy things to the build dir
mkdir -p build
cp -r dist/mac/Evolvix.app build

RESOURCE_DIR="${WORKING}/build/Evolvix.app/Contents/Resources"

cp -r dist/quests  build
cp -r lib          "${RESOURCE_DIR}"

mkdir -p           "${RESOURCE_DIR}/bin"
cp -r bin/mac      "${RESOURCE_DIR}/bin"
cp -r bin/scripts  "${RESOURCE_DIR}/bin"
cp -r public       "${RESOURCE_DIR}"
cp -r routes       "${RESOURCE_DIR}"
cp -r views        "${RESOURCE_DIR}"
cp    package.json "${RESOURCE_DIR}"

mkdir -p "${RESOURCE_DIR}/tmp"

pushd build/Evolvix.app/Contents/Resources >> /dev/null

ln -s ../../../quests/ quests

NPM="${RESOURCE_DIR}/bin/mac/node/lib/node_modules/npm/bin/npm-cli.js"
$NPM install
$NPM install NodObjC
