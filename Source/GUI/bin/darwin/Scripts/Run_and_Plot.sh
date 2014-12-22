#!/bin/bash

# Exit if anything fails
set -e


QUEST_EPB_FILE_NAME="${2}.epb"
SIMULATION_TYPE="${3}"

BIN_DIR="$(dirname "$0")/../.."
PLATFORM_DIR="${BIN_DIR}/darwin"
SCRIPT_DIR="${BIN_DIR}/scripts"

# Set the appropriate worker binary to use
if [ ${SIMULATION_TYPE} == "stochastic" ]; then
  WORKER_BIN=Worker_SSA_SDM
elif [ ${SIMULATION_TYPE} == "deterministic" ]; then
  WORKER_BIN=Worker_DAE_IDAS_Dense
fi

"${PLATFORM_DIR}/${WORKER_BIN}" "${QUEST_EPB_FILE_NAME}"

mkdir data
mkdir plots

mv TS* data/

# Set up R Environment

export R_HOME_DIR="${PLATFORM_DIR}/R"
export R_HOME="${R_HOME_DIR}"
export R_SHARE_DIR="${R_HOME}/share"
export R_INCLUDE_DIR="${R_HOME}/include"
export R_DOC_DIR="${R_HOME}/doc"
export SED=/usr/bin/sed

. "${R_HOME}/etc/ldpaths"
R_BIN="${R_HOME}/bin/exec/R"


exec "${R_BIN}" --file="${SCRIPT_DIR}/plot_ts_data.R" --args ./data "${SCRIPT_DIR}/plot_config.R" ./plots

echo "Plotting complete"
