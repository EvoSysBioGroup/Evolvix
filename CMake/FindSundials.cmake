
find_library(SUNDIALS_IDAS_LIB    NAMES sundials_idas        PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)
find_library(SUNDIALS_NVECSER_LIB NAMES sundials_nvec_serial PATHS "${EVOLVIX_BUILD_DEPS_DIR}/lib" NO_DEFAULT_PATH)

if(Sundials_FIND_REQUIRED)
    if (NOT IDAS_LIB)
        message(FATAL_ERROR "Could not find Sundial sundial_idas library in ${EVOLVIX_BUILD_DEPS_DIR}/lib")
    endif()
    
    if (NOT SUNDIALS_NVECSER_LIB)
        message(FATAL_ERROR "Could not find Sundial sundial_nvec_serial library in ${EVOLVIX_BUILD_DEPS_DIR}/lib")
    endif()
endif()
