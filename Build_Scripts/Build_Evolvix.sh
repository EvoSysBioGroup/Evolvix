#!/bin/bash

mkdir -p ../Build
cd ../Build
rm -f ./CMakeCache.txt
cmake -G "Xcode" ../CMake/
#cmake -G "Xcode" -DDocsOnly=ON ../CMake/





function Move_Coordinator_External_Files(){


    # Move over the files necessary to run tests

    mkdir -p "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator build directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Source/e.txt" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_Multiple_Simulations.sh" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"

    mkdir "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator script directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/TS_RScript.R" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_and_Plot.sh"  "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
}





