#!/bin/bash
#
#  @file  Run_and_Plot.sh
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding
#                code repository of this file and associated organizations if applicable.
#                All rights reserved.
#/////////////////////////////////////////////////////////////////////////////
#  Redistribution and use in source and binary forms, with or without modification,
#  are permitted provided that the following conditions are met:
#   - Redistributions of source code must retain the above copyright notice,
#     this list of conditions and the following disclaimer.
#   - Redistributions in binary form must reproduce the above copyright notice,
#     this list of conditions and the following disclaimer in the documentation
#     and/or other materials provided with the distribution.
#   - Neither the names of authors nor the names of their organizations nor
#     the names of other contributors to the project may be used to endorse or promote
#     products derived from this software without specific prior written permission.
#  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
#  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
#  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
#  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
#  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
#  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
#  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
#  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
#  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
#  OF THE POSSIBILITY OF SUCH DAMAGE.
#////////////////////////////////////////////////////////////////////////////////
#  @todo      none
#  @bug       none
#/////////////////////////////////////////////////////////////////////////////
#  @brief     none
#  @details   none
#////////////////////////////////////////////////////////////////////////////////

# Exit if anything fails
set -e

################################
# TODO: Changes were done in this MacScript by Lion 2017-07-28   that MUST be also propagated to the windows version....

#   Store the full path to the Evolvix-working directory
#   need to add code to make sure that the script is running from the right spot
#   AND that there are not spaces in the path.... and the nesting is not too deep on windows...
#
APPLICATION_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )/.." && pwd )"
DATE_AND_TIME=$(date +%Y-%m-%d__%Hh%Mm%Ss)


#       remove the results from last time: 
#       rm -rf "Results/Most_Recent/" | tee -a "${FIXED_LOG_PATH}"

#       #make most recent folders
#       mkdir -p "Results/Most_Recent/Raw_Time_Series" | tee -a "${FIXED_LOG_PATH}"
#       mkdir -p "Results/Most_Recent/PDFs" | tee -a "${FIXED_LOG_PATH}"
#       mkdir -p "Results/Most_Recent/Quest" | tee -a "${FIXED_LOG_PATH}"
#       mkdir -p "Results/Most_Recent/Log" | tee -a "${FIXED_LOG_PATH}"


pwd


#       remove the results from last time: 
rm -rf "Results/Most_Recent/"                       # | tee -a "${FIXED_LOG_PATH}"

            # This does seem to cause trouble ---- mv   "Results/Most_Recent/"     "Results/Most_Recent_Backup/"                   # | tee -a "${FIXED_LOG_PATH}"



mkdir -pv "Results/"                       # | tee -a "${FIXED_LOG_PATH}"
mkdir -pv "Results/Most_Recent/"                       # | tee -a "${FIXED_LOG_PATH}"
mkdir -pv "Results/Most_Recent/Log"                       # | tee -a "${FIXED_LOG_PATH}"
 
# Fix a position for the run and plot log.
LOG_NAME=Log_of_RunAndPlot_ShellScript.txt                    # Run_and_Plot.log
FIXED_LOG_PATH=${APPLICATION_DIR}/Results/Most_Recent/Log/${LOG_NAME}

echo    "FIXED_LOG_PATH will record all output from this script at: ${FIXED_LOG_PATH}"

 
#make most recent folders
mkdir -p "Results/Most_Recent/Raw_Time_Series"                       # | tee -a "${FIXED_LOG_PATH}"
mkdir -p "Results/Most_Recent/PDFs"                       # | tee -a "${FIXED_LOG_PATH}"
mkdir -p "Results/Most_Recent/Quest"                       # | tee -a "${FIXED_LOG_PATH}"


pwd

# Start a log file Log_of_RunAndPlot_ShellScript.txt  
echo -e "Log_of_RunAndPlot_ShellScript.txt os now at the right side.  (it was the former "Run_and_Plot.sh" Log-File). Timestamp: ${DATE_AND_TIME}\n\n" > "${FIXED_LOG_PATH}"


echo -e "\n\n\n*****************\n" | tee -a "${FIXED_LOG_PATH}"


#Get command line parameters
[ $# -eq 0 ]    && echo -e "No command line parameters given.  Exiting." | tee -a "${FIXED_LOG_PATH}" && exit -1
[[ ! (-a $1) ]] && echo -e "Text based Quest file parameter ${1} is not a valid file.  Exiting Run and Plot script." | tee -a "${FIXED_LOG_PATH}" && exit -1
[[ ! (-a ${2}.epb ) ]] && echo -e "Processed Quest file parameter ${2} is not a valid file.  Exiting Run and Plot script." | tee -a "${FIXED_LOG_PATH}" && exit -1
if [[ ! (($3 == "stochastic") || ($3 == "deterministic"))]]; then
echo -e "Simulation type: $3 is not valid.  Exiting Run and Plot script." | tee -a "${FIXED_LOG_PATH}"
exit -1
fi

QUEST_TXT_FILE_NAME=${1}
QUEST_EPB_FILE_NAME=${2}.epb
QUEST_EPB_DEBUG_FILE_NAME=${2}.debug.txt
SIMULATION_TYPE=${3}

echo -e "Using processed Quest file ${QUEST_EPB_FILE_NAME}.\n" | tee -a "${FIXED_LOG_PATH}"
mv "${QUEST_EPB_FILE_NAME}" Results/Most_Recent/Quest/ >> "${FIXED_LOG_PATH}"
if [ -f "${QUEST_EPB_DEBUG_FILE_NAME}" ]; then
    mv "${QUEST_EPB_DEBUG_FILE_NAME}" Results/Most_Recent/Quest/ >> "${FIXED_LOG_PATH}"
fi
cp "${QUEST_TXT_FILE_NAME}" Results/Most_Recent/Quest/ >> "${FIXED_LOG_PATH}"


#change directory so the Evolvix time series data output goes into the right spot
pushd Results/Most_Recent/Raw_Time_Series >> "${FIXED_LOG_PATH}"

# Set the appropriate worker binary to use
if [ ${SIMULATION_TYPE} == "stochastic" ]; then
  WORKER_BIN=Worker_SSA_SDM
elif [ ${SIMULATION_TYPE} == "deterministic" ]; then
  WORKER_BIN=Worker_DAE_IDAS_Dense
fi

Build_IntDir=""
if [[ "$( basename "${APPLICATION_DIR}")" == "Debug" ]] ; then
  Build_IntDir=Debug
elif [[ "$( basename "${APPLICATION_DIR}")" == "Release" ]] ; then
  Build_IntDir=Release
else
  Build_IntDir=.
fi

# Set the two different paths for where the worker might be, either in the build environment or as part of a distibution package
WORKER_BUILD_PATH_IDE=${APPLICATION_DIR}/../../Workers/${Build_IntDir}
WORKER_BUILD_PATH_TEST=${APPLICATION_DIR}/../../../Workers/${Build_IntDir}
WORKER_BUILD_PATH_MAKE=${APPLICATION_DIR}/../Workers/${Build_IntDir}
WORKER_PACKAGE_PATH=${APPLICATION_DIR}/Workers

# Now detect which location the binary is in.  If no binary is found, exit the script.
if [ -f "${WORKER_PACKAGE_PATH}/${WORKER_BIN}" ]; then
  WORKER_FULL_PATH=${WORKER_PACKAGE_PATH}/${WORKER_BIN}
elif [ -f "${WORKER_BUILD_PATH_IDE}/${WORKER_BIN}" ]; then
  WORKER_FULL_PATH=${WORKER_BUILD_PATH_IDE}/${WORKER_BIN}
elif [ -f "${WORKER_BUILD_PATH_MAKE}/${WORKER_BIN}" ]; then
  WORKER_FULL_PATH=${WORKER_BUILD_PATH_MAKE}/${WORKER_BIN}
elif [ -f "${WORKER_BUILD_PATH_TEST}/${WORKER_BIN}" ]; then
WORKER_FULL_PATH=${WORKER_BUILD_PATH_TEST}/${WORKER_BIN}
else
  echo -e "Worker binary file can not be found.  Exiting run and plot script." | tee -a "${FIXED_LOG_PATH}"
  exit 1
fi

# Call the worker
echo -e "\n\n\n Running Evolvix Worker:\n${WORKER_FULL_PATH}" >> "${FIXED_LOG_PATH}"
"${WORKER_FULL_PATH}" ../Quest/${QUEST_EPB_FILE_NAME} | tee -a "${FIXED_LOG_PATH}"

echo -e "\nprint current working directory before popd: "   | tee -a "${FIXED_LOG_PATH}"
pwd  | tee -a "${FIXED_LOG_PATH}"

# Get back to the original directory
popd >> "${FIXED_LOG_PATH}"

echo -e "\nprint current working directory AFTER popd: "   | tee -a "${FIXED_LOG_PATH}"
pwd  | tee -a "${FIXED_LOG_PATH}"



# copy the Quest.Plot.Configuration.R script
cp -r "${APPLICATION_DIR}/Quest.Plot.Configuration.R" "Results/Most_Recent/Quest/"  | tee -a "${FIXED_LOG_PATH}"
echo "\n\nCopied Quest.Plot.Configuration.R for documenting the latest Quest. "  >> "${FIXED_LOG_PATH}"

#run the R script to generate the PDFs
echo -e "\nPlotting data produced by the worker\n" | tee -a "${FIXED_LOG_PATH}"
Rscript "${APPLICATION_DIR}/Scripts/Plot_Time_Series_Data.R" ./Results/Most_Recent/Raw_Time_Series ./Results/Most_Recent/Quest/Quest.Plot.Configuration.R ./Results/Most_Recent/PDFs DATE_AND_TIME >> "${FIXED_LOG_PATH}"
echo -e "\nPlotting complete\n" | tee -a "${FIXED_LOG_PATH}"

#make the archive folder
# Test Lion 2017 ----   mkdir -p "Results/Temporary"  >> "${FIXED_LOG_PATH}"




###################################################################################
# Copy data to the right Evolvix directory
# 

echo -e "*****************\n\nCopy the just generated Results/Most_Recent data and place it in Results/Temporary/eData_... \n" | tee -a "${FIXED_LOG_PATH}"

echo -e "The Raw Time Series data and new PDFs were generated in Results/Most_Recent." | tee -a "${FIXED_LOG_PATH}"
echo -e "\nA copy of all files will soon be transferred to Results/Temporary/eData_${DATE_AND_TIME}\n\n\n" | tee -a "${FIXED_LOG_PATH}"
echo -e "\nAfter copying the Overview PDF will be opened from Results/Temporary/eData_${DATE_AND_TIME} " | tee -a "${FIXED_LOG_PATH}"
echo -e "\nThis Evolvix Prototype Run_and_Plot.sh script will exit after calling your PDF viewer. \n" | tee -a "${FIXED_LOG_PATH}"
echo -e "\n--==CompletionSign_of_EvolvixBatchRun==--\n\n" | tee -a "${FIXED_LOG_PATH}"


###  add a "v" to get "cp -rv"   to get a full log of all files copied:
cp -r "Results/Most_Recent" "Results/Temporary/" | tee -a "${FIXED_LOG_PATH}"
mv "Results/Temporary/Most_Recent" "Results/Temporary/eData_${DATE_AND_TIME}" | tee -a "${FIXED_LOG_PATH}"


###################################################################################
# Open the overview PDF
#
# Do not commit to a specific program, as the user may prefer another one. 
#       open -a "Preview" "Results/Most_Recent/PDFs/TS_Overview.pdf" Problem: too slow on some macs.
#       open -a "Adobe Reader" "Results/Most_Recent/PDFs/TS_Overview.pdf" Problem: Reader V11 does not open pdf 2 if pdf 1 is still open...
# On MacOSX it is not necessary to specify the program, just use "open ..."
#
if [[ $(uname) == "Linux" ]]; then
    open_pdf_cmd="xdg-open"
elif [[ $(uname) == "Darwin" ]]; then
    open_pdf_cmd="open"
else
    echo -e "Fatal error: Could not detect the OS.\n"
    exit 1
fi
$open_pdf_cmd "Results/Temporary/eData_${DATE_AND_TIME}/PDFs/TS_Overview.pdf"   #   | tee -a "${FIXED_LOG_PATH}"


# only at the very end and without leaving a trace in the files:
# create a copy the most recently generated log and place it in the Evolvix directory (archive and most recent)
###### maybe too much ???    --->    cp -r "${FIXED_LOG_PATH}" "Results/Temporary/eData_${DATE_AND_TIME}/"
# mv    "${FIXED_LOG_PATH}" "Results/Most_Recent/"      ### Lion 2017: dont do this, else log is moved out from its folder...
# echo "Run_and_Plot.sh script completed.  Exiting."


# FIXED_LOG_PATH
# cp -r "${FIXED_LOG_PATH}" "Results/Temporary/eData_${DATE_AND_TIME}/"
# mv "Results/Temporary/Most_Recent/Log/" "Results/Temporary/eData_${DATE_AND_TIME}" | tee -a "${FIXED_LOG_PATH}"


exit 0
