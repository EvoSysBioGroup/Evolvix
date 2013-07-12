
    # Print some messages to get a feel for how these change between CMakeLists.txt include calls to this file
    MESSAGE("CMake project and path information:")
    
    MESSAGE("PROJECT_NAME=${PROJECT_NAME}")

    MESSAGE("PROJECT_SOURCE_DIR=${PROJECT_SOURCE_DIR}")
    MESSAGE("PROJECT_BINARY_DIR=${PROJECT_BINARY_DIR}")

    MESSAGE("CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
    MESSAGE("CMAKE_BINARY_DIR=${CMAKE_BINARY_DIR}")

    MESSAGE("CMAKE_CURRENT_LIST_FILE=${CMAKE_CURRENT_LIST_FILE}")
    MESSAGE("CMAKE_CURRENT_LIST_DIR=${CMAKE_CURRENT_LIST_DIR}")

    MESSAGE("CMAKE_CURRENT_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}")
    MESSAGE("CMAKE_CURRENT_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}")

    MESSAGE("######################################")

IF(NOT EVOLVIX_GLOBAL_CONFIG_INCLUDED)

    ######################################
    ##
    #  Set CMake behavior and policies
    ##

    # Set minimum required cmake version
    cmake_minimum_required(VERSION 2.8.0)

    # Suppress the no minimum version set error message
    CMAKE_POLICY(SET CMP0000 OLD)

    # See http://www.cmake.org/Wiki/CMake_Cross_Compiling for details
    SET(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
    SET(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY NEVER)
    SET(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE NEVER)

    SET(CMAKE_FIND_ROOT_PATH "${EVOLVIX_ROOT_DIR}/Source ${EVOLVIX_ROOT_DIR}/Build")
    
    ######################################
    ##
    #  Set Evolvix specific global variables
    ##

    SET(APPLICATION_VERSION_MAJOR   "0")     # Signifies incompatabilities between version
    SET(APPLICATION_VERSION_MINOR   "0")     # Signficant changes, enough for production release, but compatability is guaranteed
    SET(APPLICATION_VERSION_PATCH   "2")     # Bug fixes and minor modifications to existing features
    SET(APPLICATION_VERSION_RELEASE "ALPHA") # ALPHA, BETA, RC1, RC2, or "" for final production release

    # Build the base version string
    SET(APPLICATION_VERSION "${APPLICATION_VERSION_MAJOR}.${EVOLVIX_VERSION_MINOR}}.${APPLICATION_VERSION_MINOR}.${APPLICATION_VERSION_PATCH}")

    # Append the release type if it's not empty, i.e. anything other than a production release
    IF(NOT APPLICATION_VERSION_RELEASE EQUAL "")
       SET(APPLICATION_VERSION "${APPLICATION_VERSION}-${APPLICATION_VERSION_RELEASE}")
    ENDIF()

    # Set the root Evolvix project directory
    # It is the parent dir of the current file's parent dir.  I guess that means its the grandparent dir...
    SET(EVOLVIX_ROOT_DIR        "${CMAKE_CURRENT_LIST_DIR}/.." CACHE INTERNAL "")

    # Tell CMake where to find the CMake files like the find modules
    SET(CMAKE_MODULE_PATH "${EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

    # ToDo: Remove this line. Set an environment variable with the root project dir. This is for compatibility with previous versions of our cmake files and can be removed once those have been updated.
    SET(ENV{EVOLVIX_ROOT_DIR}   "${EVOLVIX_ROOT_DIR}")

    # Set project wide source Paths
    SET(EVOLVIX_SOURCE_DIR      "${EVOLVIX_ROOT_DIR}/Source" CACHE INTERNAL "")
    SET(EVOLVIX_SOURCE_LIB_DIR  "${EVOLVIX_SOURCE_DIR}/Libraries" CACHE INTERNAL "")
    SET(EVOLVIX_SOURCE_DEPS_DIR "${EVOLVIX_SOURCE_DIR}/Dependencies" CACHE INTERNAL "")

    # Set project wide build Paths
    SET(EVOLVIX_BUILD_ROOT_DIR  "${EVOLVIX_ROOT_DIR}/Build" CACHE INTERNAL "")
    SET(EVOLVIX_BUILD_LIB_DIR   "${EVOLVIX_BUILD_ROOT_DIR}/Libraries" CACHE INTERNAL "")
    SET(EVOLVIX_BUILD_DEPS_DIR  "${EVOLVIX_BUILD_ROOT_DIR}/Dependencies" CACHE INTERNAL "")

    # Documentation Path
    SET(EVOLVIX_DOCUMENTATION_DIR     "${EVOLVIX_BUILD_ROOT_DIR}/Documentation" CACHE INTERNAL "")
    
    #########
    #########
    #
    # Individual component paths
    #
    #########

    # Internal Representation
    SET(EVOLVIX_SOURCE_INTREP_DIR "${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep")
    SET(EVOLVIX_BUILD_INTREP_DIR  "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep")

    # Parser Library
    SET(EVOLVIX_SOURCE_PARSER_DIR "${EVOLVIX_SOURCE_LIB_DIR}/Parser")
    SET(EVOLVIX_BUILD_PARSER_DIR  "${EVOLVIX_BUILD_LIB_DIR}/Parser")
    
    
    # 
    SET(EVOLVIX_SOURCE_ "${EVOLVIX_SOURCE_}/")
    SET(EVOLVIX_BUILD_  "${EVOLVIX_BUILD_}/")
    
    
    # 
    SET(EVOLVIX_SOURCE_ "${EVOLVIX_SOURCE_}/")
    SET(EVOLVIX_BUILD_  "${EVOLVIX_BUILD_}/")
    
    
    # 
    SET(EVOLVIX_SOURCE_ "${EVOLVIX_SOURCE_}/")
    SET(EVOLVIX_BUILD_  "${EVOLVIX_BUILD_}/")
    
    

    # Now that all of this is loaded, set the flag so we know not to process this file again
    SET(EVOLVIX_GLOBAL_CONFIG_INCLUDED 1 CACHE INTERNAL "")

ENDIF(NOT EVOLVIX_GLOBAL_CONFIG_INCLUDED)