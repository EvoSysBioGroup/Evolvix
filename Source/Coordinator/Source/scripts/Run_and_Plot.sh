#!/bin/bash

# Exit if anything fails
set -e

#Store the full path to the Evolvix-working directory
#need to add code to make sure that the script is running from the right spot
ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/.."
EXEC_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/../.."
DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)

NEWNAME=Worker
mkdir -p ${ROOT_DIR}/bin
cp ${ROOT_DIR}/Worker_SSA_SDM ${ROOT_DIR}/bin/$NEWNAME
chmod +x "${ROOT_DIR}/bin/Worker"
echo -e "\n\n\n*****************\n"

#remove and make the temporary_data_folder
#the folder should not be there but it is removed just in case
if [ ! -d "${ROOT_DIR}/Results_Most_Recent" ]
then
mkdir "${ROOT_DIR}/Results_Most_Recent"
fi

rm -rf "${ROOT_DIR}/Results_Most_Recent/"

#make most recent folders
mkdir -p "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"
mkdir -p "${ROOT_DIR}/Results_Most_Recent/PDFs"

#tell the user which Evolvix model file will be used
FILE_NAME=$1
echo -e "Using ${FILE_NAME} as the Evolvix input file.\n"
cp ${FILE_NAME} "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"

#change directory so the Evolvix time series data output goes into the right spot
cd "${ROOT_DIR}/Results_Most_Recent/Raw_Time_Series"

#run Evolvix on the input file
echo -e "Running Evolvix...\n"
${ROOT_DIR}/bin/Worker "${FILE_NAME}"
cd $ROOT_DIR

#run the R script to generate the PDFs
echo -e "Running Rscript...\n"
Rscript "${ROOT_DIR}/scripts/TS_RScript.R" "$ROOT_DIR"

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

open -a "Adobe Acrobat Pro.app" "${ROOT_DIR}/Results_Most_Recent/PDFs/TSC_Overview.pdf"


