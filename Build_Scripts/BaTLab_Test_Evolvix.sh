#!/bin/bash

#Store the full path to the directory
#need to add code to make sure that the script is running from the right spot
EVOLVIX_ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/.."

# Store the often used paths in global variable so they are easy to change in a single location.
# Source Dirs
EVOLVIX_SOURCE_DIR="${EVOLVIX_ROOT_DIR}/Source"
EVOLVIX_SOURCE_LIB_DIR="${EVOLVIX_SOURCE_DIR}/Libraries"
EVOLVIX_SOURCE_DEPS_DIR="${EVOLVIX_SOURCE_DIR}/Dependencies"


# Build Dirs
EVOLVIX_BUILD_ROOT_DIR="${EVOLVIX_ROOT_DIR}/Build"
EVOLVIX_BUILD_DIR="${EVOLVIX_BUILD_ROOT_DIR}/Evolvix"
EVOLVIX_BUILD_LIB_DIR="${EVOLVIX_BUILD_DIR}/Libraries"
EVOLVIX_BUILD_DEPS_DIR="${EVOLVIX_BUILD_ROOT_DIR}/Dependencies"
EVOLVIX_BUILD_ERROR_LOG="${EVOLVIX_BUILD_ROOT_DIR}/Error_Log.txt"

EVOLVIX_DOCUMENTATION="${EVOLVIX_BUILD_ROOT_DIR}/Documentation"

EVOLVIX_BUILD_WORKERS_DIR="${EVOLVIX_BUILD_DIR}/Worker"
EVOLVIX_BUILD_COORDINATOR_DIR="${EVOLVIX_BUILD_DIR}/Coordinator"

#################################################################################

function Print_Section_Divider() {
# Takes 0 to 3 args.
#  if 0, use default vals
#  if 1, arg1 is the number of trailing newlines
#  if 2, arg1 is the number of leading newlines, arg2 is trailing newlines
#  if 3, arg1 is the number of leading newlines, arg2 is length of dashes, arg3 is trailing newlines
#  if >3 then just use defaults

    local leading_newline=1
    local num_dashes=80
    local trailing_newline=2

    if [ $# -eq 1 ]; then
        trailing_newline=$1

    elif [ $# -eq 2 ]; then
        leading_newline=$1
        trailing_newline=$2

    elif [ $# -eq 3 ]; then
        leading_newline=$1
        num_dashes=$2
        trailing_newline=$3
    fi

    for iterator in $(jot $leading_newline); do
        printf "%b" "\n"
    done

    for iterator in $(jot $num_dashes); do
        printf "%b" "-"
    done

    for iterator in $(jot $trailing_newline); do
        printf "%b" "\n"
    done

}



#################################################################################

function Display_Non_Fatal_Error_Message() {
	Print_Section_Divider
	printf "%b" "[NON_FATAL_ERROR] ${1}\nCheck the error and warning log for details, which is located at ${EVOLVIX_BUILD_ERROR_LOG}\n\n"
}



#################################################################################

function Display_Fatal_Error_Message() {
	Print_Section_Divider
	printf "%b" "[FATAL_ERROR] ${1}\nCheck the error log for details, which is located at ${EVOLVIX_BUILD_ERROR_LOG}\n\n"
}


#################################################################################

Make_Build_Folders() {
	mkdir -p "$EVOLVIX_BUILD_DIR" || { Display_Fatal_Error_Message "\n\nUnable to create the directory '${EVOLVIX_BUILD_DIR}'." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

	{
        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}"
        mkdir -p "${EVOLVIX_DOCUMENTATION}"

		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Internal_Rep
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Model_Analyzer/DAE_IDAS_Dense
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Model_Analyzer/SSA_SDM
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Parser
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Query/TimeSeries_Amounts_Manager
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Tool
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Transformer

	} 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the directory structure in the build folder located at ${EVOLVIX_BUILD_ROOT_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
}



#################################################################################

function Move_Coordinator_External_Files(){


    # Move over the files necessary to run tests

    mkdir -p "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator build directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Source/e.txt" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/Run_Multiple_Simulations.sh" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"

    mkdir "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator script directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/TS_RScript.R" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_and_Plot.sh"  "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
}



#################################################################################

function Clean_Build_Dirs() {

    rm -rf "${EVOLVIX_BUILD_ROOT_DIR}"
}


#################################################################################
#################################################################################
#################################################################################
#
#   Main code of the shell script starts here
#


# Make sure the root build dir is created so we have someplace to store the logs
mkdir -p "${EVOLVIX_BUILD_ROOT_DIR}" || { Display_Fatal_Error_Message "Could not create the Build folder.  This will prevent the script from working properly."; exit 1; }

# Clear out the error log
printf "%s" "" > "${EVOLVIX_BUILD_ERROR_LOG}"

Clean_Build_Dirs

Make_Build_Folders

cd "${EVOLVIX_ROOT_DIR}/Build"

cmake ../CMake/

make

ctest





