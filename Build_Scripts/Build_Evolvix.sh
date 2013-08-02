#!/bin/bash

mkdir -p ../Build
cd ../Build
rm -f ./CMakeCache.txt
cmake -G "Xcode" ../CMake/
#cmake -G "Xcode" -DOnlyDocs=ON ../CMake/






# Old code that still needs to be migrated to CMake



function Generate_Documentation() {
    printf "%b" "Generating documentation...\n\n"
#Generate Evolvix documentation
   cd "${EVOLVIX_ROOT_DIR}/Documentation/Developer/"
   doxygen 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "Could not generate doxygen protobuf documentation" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
   EVOLVIX_DEVELOPER=$(pwd)

#Generate Protobuf documentation
    cd "${EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Source/Protobuf/"
    doxygen 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "Could not generate doxygen protobuf documentation" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

   ln -s "Evolvix_Documentation/index.html" "${EVOLVIX_DEVELOPER}/Evolvix.html"
   ln -s "Protobuf_Documentation/index.html" "${EVOLVIX_DEVELOPER}/Protobuf.html"
    Print_Section_Divider
}


function Move_Coordinator_External_Files(){


    # Move over the files necessary to run tests

    mkdir -p "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator build directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Source/e.txt" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_Multiple_Simulations.sh" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"

    mkdir "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator script directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/TS_RScript.R" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_and_Plot.sh"  "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
}





