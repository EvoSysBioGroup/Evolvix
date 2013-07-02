#!/bin/bash

ROOT_DIR="."

DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)

#make most recent folders
mkdir -p "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"
mkdir -p "${ROOT_DIR}/Results_Most_Recent/PDFs"


#run the R script to generate the PDFs
echo -e "Running Rscript...\n"
Rscript "${ROOT_DIR}/scripts/TS_RScript.R" "${ROOT_DIR}/"

#make the archive folders
mkdir -p "${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}/Raw_Time_Series_${DATE_AND_TIME}"
mkdir -p "${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}/PDFs_${DATE_AND_TIME}"

#create a copy the most recently generated data and place it in the Evolvix directory
cp -r "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series/." "${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}/Raw_Time_Series_${DATE_AND_TIME}"
cp -r "${ROOT_DIR}/Results_Most_Recent/PDFs/." "${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}/PDFs_${DATE_AND_TIME}"

cd "${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}/Raw_Time_Series_${DATE_AND_TIME}"
for file in *txt
do
mv "$file" "${file/.txt/_${DATE_AND_TIME}.txt}"
done

cd "${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}/PDFs_${DATE_AND_TIME}"
for file in *.pdf
do
mv "$file" "${file/.pdf/_${DATE_AND_TIME}.pdf}"
done
echo -e "*****************\n\nA copy of the new PDFs and raw time series data is in ${ROOT_DIR}/Results_Most_Recent.\n\nThe new data is archived in ${ROOT_DIR}/Results_Archive/eData_Archive/eData_${DATE_AND_TIME}\n\n\n"