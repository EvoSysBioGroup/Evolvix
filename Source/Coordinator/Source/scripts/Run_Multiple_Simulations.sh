#!/bin/sh

#  Run_Multiple_Simulations.sh
#  Coordinator
#
#  Created by Seth Keel on 7/1/13.
#
#
# Input Parameters:
#
# ) Program name
# ) Number of repeats
# ) 
# )
# )
# )

ROOT_DIR="."

DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)

#make most recent folders
mkdir -p "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"
mkdir -p "${ROOT_DIR}/Results_Most_Recent/PDFs"

mkdir "temp"
cd    "temp"

for simulation in {$4..$(($4+$2-1))} do; mkdir $simulation; cd $simulation; ./$1 "$3"; pwd; cd ..; done

cd "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"


