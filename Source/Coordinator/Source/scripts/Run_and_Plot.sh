#!/bin/bash

# Exit if anything fails
set -e

#Store the full path to the Evolvix-working directory
#need to add code to make sure that the script is running from the right spot
APPLICATION_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/.."
DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)

# Start a log file
echo -e "Run_and_Plot.sh Log File. Timestamp: ${DATE_AND_TIME}\n\n" > Run_and_Plot.log

# To run in the project build directory
WORKER_PATH=${APPLICATION_DIR}/../../Workers/Debug

# To run in local dir
#WORKER_PATH=${APPLICATION_DIR}/../../Workers/Debug

echo -e "\n\n\n*****************\n"

rm -rf "Results/Most_Recent/"

#make most recent folders
mkdir -p "Results/Most_Recent/Raw_Time_Series"
mkdir -p "Results/Most_Recent/PDFs"
mkdir -p "Results/Most_Recent/Quest"

#Get command line parameters
[ $# -eq 0 ]    && echo -e "No command line parameters given.  Exiting." && exit -1
[[ ! (-a $1) ]] && echo -e "Text based Quest file parameter ${1} is not a valid file.  Exiting Run and Plot script." && exit -1
[[ ! (-a $2) ]] && echo -e "Processed Quest file parameter ${1} is not a valid file.  Exiting Run and Plot script." && exit -1
if [[ ! (($3 == "stochastic") || ($3 == "deterministic"))]]; then
echo -e "Simulation type: $3 is not valid.  Exiting Run and Plot script."
exit -1
fi

QUEST_TXT_FILE_NAME=$1
QUEST_EPB_FILE_NAME=$2
SIMULATION_TYPE=$3

echo -e "Using processed Quest file ${QUEST_EPB_FILE_NAME}.\n"
mv ${QUEST_EPB_FILE_NAME} Results/Most_Recent/Quest/
cp ${QUEST_TXT_FILE_NAME} Results/Most_Recent/Quest/


#change directory so the Evolvix time series data output goes into the right spot
pushd Results/Most_Recent/Raw_Time_Series


# Set the appropriate binary to use
if [ ${SIMULATION_TYPE} == "stochastic" ]; then
WORKER_BIN=${WORKER_PATH}/Worker_SSA_SDM
elif [ ${SIMULATION_TYPE} == "deterministic" ]; then
WORKER_BIN=${WORKER_PATH}/Worker_DAE_IDAS_Dense
fi


# Call the worker
echo -e "Running Evolvix Worker:\n${WORKER_BIN}"
${WORKER_BIN} ../Quest/${QUEST_EPB_FILE_NAME}

# Get back to the original directory
popd

#run the R script to generate the PDFs
echo -e "Plotting data produced by the worker\n"
Rscript "${APPLICATION_DIR}/scripts/Plot_Time_Series_Data.R" ./Results/Most_Recent/Raw_Time_Series ./Results/Most_Recent/PDFs

#make the archive folder
mkdir -p "Results/Temporary"


#create a copy the most recently generated data and place it in the Evolvix directory
cp -r "Results/Most_Recent" "Results/Temporary/"
mv "Results/Temporary/Most_Recent" "Results/Temporary/eData_${DATE_AND_TIME}"


echo -e "*****************\n\nA copy of the new PDFs and raw time series data is in Results/Most_Recent.\n\nThe new data is archived in Results/Temporary/eData_${DATE_AND_TIME}\n\n\n"

# Open the overview PDF
#
# Do not commit to a specific program, as the user may prefer another one. 
# 
# open -a "Preview" "Results/Most_Recent/PDFs/TS_Overview.pdf" Problem: too slow on some macs.
#
# open -a "Adobe Reader" "Results/Most_Recent/PDFs/TS_Overview.pdf" Problem: Reader V11 does not open pdf 2 if pdf 1 is still open...
# 
# On MacOSX it is not necessary to specify the program, just use "open ..."
# 
open  "Results/Temporary/eData_${DATE_AND_TIME}/PDFs/TS_Overview.pdf"


