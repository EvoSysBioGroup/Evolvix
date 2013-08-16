#!/bin/bash

# Exit if anything fails
set -e

#Store the full path to the Evolvix-working directory
#need to add code to make sure that the script is running from the right spot
ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/.."
EXEC_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/../.."
DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)

WORKER_PATH=${ROOT_DIR}/../../Workers/Debug
echo -e "\n\n\n*****************\n"

rm -rf "${ROOT_DIR}/Results/Most_Recent/"

#make most recent folders
mkdir -p "${ROOT_DIR}/Results/Most_Recent/Raw_Time_Series"
mkdir -p "${ROOT_DIR}/Results/Most_Recent/PDFs"
mkdir -p "${ROOT_DIR}/Results/Most_Recent/Quest"

#tell the user which Evolvix model file will be used
FILE_NAME=$1
echo -e "Using ${FILE_NAME} as the Evolvix input file.\n"
mv ${FILE_NAME} "${ROOT_DIR}/Results/Most_Recent/Quest/"
cp "${ROOT_DIR}/e.txt" "${ROOT_DIR}/Results/Most_Recent/Quest/"


#change directory so the Evolvix time series data output goes into the right spot
cd "${ROOT_DIR}/Results/Most_Recent/Raw_Time_Series"

#run Evolvix on the input file
echo -e "Running Evolvix...\n"

# To run with the executable in the project structure
${WORKER_PATH}/Worker_SSA_SDM "../Quest/${FILE_NAME}"

# To run in local dir
#${ROOT_DIR}/Worker_SSA_SDM "../Quest/${FILE_NAME}"

cd $ROOT_DIR

#run the R script to generate the PDFs
echo -e "Running Rscript...\n"
Rscript "${ROOT_DIR}/scripts/TS_RScript.R" "$ROOT_DIR/Results"

#make the archive folder
mkdir -p "${ROOT_DIR}/Results/Archive"


#create a copy the most recently generated data and place it in the Evolvix directory
cp -r "${ROOT_DIR}/Results/Most_Recent" "${ROOT_DIR}/Results/Archive/"
mv "${ROOT_DIR}/Results/Archive/Most_Recent" "${ROOT_DIR}/Results/Archive/eData_${DATE_AND_TIME}"


echo -e "*****************\n\nA copy of the new PDFs and raw time series data is in ${ROOT_DIR}/Results/Most_Recent.\n\nThe new data is archived in ${ROOT_DIR}/Results/Archive/eData_${DATE_AND_TIME}\n\n\n"

open -a "Preview" "${ROOT_DIR}/Results/Most_Recent/PDFs/TSC_Overview.pdf"


