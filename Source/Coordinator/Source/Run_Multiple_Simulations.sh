#!/bin/sh

#  run_multiple_test.sh
#  Coordinator
#
#  Created by Seth Keel on 7/1/13.
#

ROOT_DIR="."

DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)

#make most recent folders
mkdir -p "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"
mkdir -p "${ROOT_DIR}/Results_Most_Recent/PDFs"

mkdir "temp"
cd    "temp"

cd "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"

for simulation in {$4..$2} do; mkdir $simulation; cd $simulation; ./$1 "$3"; ; done