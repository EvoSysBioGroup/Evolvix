#!/usr/bin/env python
#  @file  EvolvixBuildScript.py
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 10/30/14  Authors and contributors as listed in the corresponding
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
#///////////////////////////////////////////////////////////////////////////////
#
# Usage: EvolvixBuildScript.py [-c | --clean]
#       where: -c | --clean : can be used to clean generated files for cmake config.

import os
import sys
import getopt
import subprocess
import platform
import shutil
import distutils.dir_util

# Find if MS Visual Studio compiler exists on windows setup.
def findWinCompiler():
    if (False == isWindows):
        return

    found = False

    print ("Checking if MS Visual Studio compiler exists")
    winCompilers = {
         'Visual Studio 12 Win64' :os.environ['ProgramFiles(x86)']+'\\Microsoft Visual Studio 12.0\\VC\\bin\\cl.exe',
         'Visual Studio 11 Win64' :os.environ['ProgramFiles(x86)']+'\\Microsoft Visual Studio 11.0\\VC\\bin\\cl.exe',
         'Visual Studio 12'       :os.environ['ProgramW6432']+'\\Microsoft Visual Studio 12.0\\VC\\bin\\cl.exe',
         'Visual Studio 11'       :os.environ['ProgramW6432']+'\\Microsoft Visual Studio 11.0\\VC\\bin\\cl.exe'
         }

    # finding if MSVC compiler exists.
    for key,value in winCompilers.items():
        if (os.path.isfile(value)):
            print ("Found a matching compiler..%s=%s" % (key,value))
            os.environ['EVOLVIX_COMPILER_NAME'] = key
            os.environ['EVOLVIX_COMPILER_PATH'] = value
            found = True
            break

    if (False == found):
        print ("Error: No matching compiler found. Kindly set environment variables [\"EVOLVIX_COMPILER_NAME\", \"EVOLVIX_COMPILER_PATH\"] to overwrite compiler path.")

    return found


# Move files from source directory to destination directory.
def moveDir(src, dest):
    try:
        shutil.move(src, dest)
        return True
    except getopt.GetoptError as e:
        print ("Error: move directory failed")
        print (str(e))
        return False


# Remove directory forcefully.
def removeDir(dest):
    try:
        shutil.rmtree(dest, ignore_errors=True)
        return True
    except getopt.GetoptError as e:
        print ("Error: remove directory failed")
        print (str(e))
        return False


# Clean CMake output folders for building successfully on Windows.
def cleanCmakeOutOnWin():
    print ("Cleaning Build directory.")

    if (os.path.isdir(buildRoot)):
        if (os.path.isdir(saveDir) == False):
            os.makedirs(saveDir)

        if (os.path.isdir(depsDir)):
            if (os.path.isdir(cmakeDir)):
                if (False == removeDir(cmakeDir)):
                    print ("Removing directory %s failed." %cmakeDir)
                    return False


            if (False == moveDir(depsDir, saveDir)):
                print ("Moving directory from %s to %s failed." %depsDir %saveDir)
                return False

        if (os.path.isdir(buildDir)):
            if (False == moveDir(buildDir, saveDir)):
                print ("Moving directory from %s to %s failed." %buildDir %saveDir)
                return False

        if (False == removeDir(buildRoot)):
            print ("Removing directory %s failed." %buildRoot)
            return False

        os.makedirs(buildRoot)

        if (os.path.isdir(os.path.join(saveDir, "Dependencies"))):
            if (False == moveDir(os.path.join(saveDir, "Dependencies"), buildRoot)):
                print ("Moving directory from %s to %s failed." %os.path.join(saveDir, "Dependencies") %buildRoot)
                return False

        if (os.path.isdir(os.path.join(saveDir, "Build"))):
            if (False == moveDir(os.path.join(saveDir, "Build"), buildRoot)):
                print ("Moving directory from %s to %s failed." %os.path.join(saveDir, "Build") %buildRoot)
                return False

        if (False == removeDir(saveDir)):
            print ("Removing directory %s failed." %saveDir)
            return False

    return True


# Update Sundials runtime.
def updateSundialsRuntime():
    print ("Updating Sundials runtime.")
    os.chdir(buildRoot)
    sundialCmake = os.path.join(prjRoot, "CMake/Update_Sundials_Runtime.cmake")
    cmakeCmd = ["cmake.exe", "-P", sundialCmake]
    retCode = subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=True)

# Launch Evolvix CMake to generate cmake config files.
def launchCMake():
    cmakePath = os.path.join(prjRoot, "CMake")
    os.chdir(buildRoot)

    if (isWindows):
        shellParams=True
        cmakeCmd = ["cmake.exe", "-G", os.environ.get('EVOLVIX_COMPILER_NAME'), cmakePath]
    elif (isLinux):
        print ("Configuring Evolvix for Linux")
        shellParams=False
        cmakeCmd = ["cmake", "-D", "CMAKE_BUILD_TYPE=Debug", cmakePath]
    elif (isMac):
        print ("Configuring Evolvix for Mac OS")
        shellParams=False
        cmakeCmd = ["cmake", "-GXcode", cmakePath]
    else:
        print("Error: Unsupported OS. Please contact developers.")
        return False

    # if cmake running fails then report error.
    if (0 != subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=shellParams)):
        return False

    return True

# Generate CMake config files on Windows.
def generateCmakeConfigOnWin():
    print ("Generating CMake files.")
    if ((os.environ.get('EVOLVIX_COMPILER_PATH') is None) or
       (os.environ.get('EVOLVIX_COMPILER_NAME') is None)):
       print ("Error: No compiler found. Please add environment variables: EVOLVIX_COMPILER_PATH & EVOLVIX_COMPILER_NAME")
       return False

    return launchCMake()


# Generate CMake config files for Linux / Mac.
def configCmakeOnLinMac():
    cmakeCache = os.path.join(buildRoot, "CMakeCache.txt")
    if (os.path.exists(cmakeCache)):
        os.remove(cmakeCache)

    return launchCMake()


# Clean & Configure Evolvix for Windows.
# Also try finding if VS compiler exists on the system.
def configCmakeOnWin(cleanCmake):
    print("Found Windows OS.")

    # clean cmake, if clean argument was passed.
    if (True == cleanCmake):
        if (False == cleanCmakeOutOnWin()):
            print("Error: Cleaning cmake failed.")
            return False

    # Auto detect compiler only if user has not overwritten any.
    if (os.environ.get('EVOLVIX_COMPILER_PATH') is None):
        if (False == findWinCompiler()):
            return False

    # generate cmake config files.
    if (False == generateCmakeConfigOnWin()):
        return False

    # update sundials runtime.
    if (False == updateSundialsRuntime()):
        return False

    return True

def main(argv):
    global prjRoot, buildRoot, depsDir, buildDir, saveDir, cmakeDir
    global isWindows, isLinux, isMac
    cleanCmake = False
    returnCode = True

    # Identify current OS.
    isWindows = (platform.system().lower().find("windows") > -1)
    isLinux = (platform.system().lower().find("linux") > -1)
    isMac = (platform.system().lower().find("darwin") > -1)

    # Setup global paths
    prjRoot=os.path.abspath(os.path.join(os.getcwd(), os.path.pardir))
    buildRoot = os.path.join(prjRoot, "Build")
    depsDir=os.path.join(buildRoot, "Dependencies")
    buildDir=os.path.join(buildRoot, "Build")
    saveDir=os.path.join(prjRoot, "save_from_deletion")
    cmakeDir=os.path.join(depsDir, "cmake")

    print ("---------------------------------------------------")
    print ("prjRoot  :%s" %prjRoot)
    print ("buildRoot:%s" %buildRoot)
    print ("depsDir  :%s" %depsDir)
    print ("buildDir :%s" %buildDir)
    print ("saveDir  :%s" %saveDir)
    print ("cmakeDir :%s" %cmakeDir)
    print ("---------------------------------------------------")

    # parsing cmdline argument to see if clean exists.
    try:
        opts, restArgs = getopt.getopt(argv, 'c', ['clean'])
    except getopt.GetoptError as e:
        print (str(e))
        print ("Error: Usage: %s [-c | --clean]" % sys.argv[0])
        sys.exit(2)

    for currOpt, args in opts:
        if (currOpt in ('-c', '--clean')):
            cleanCmake = True

    # create Build directory, if it doesnt exist.
    if (os.path.isdir(buildRoot)  == False):
        os.makedirs(buildRoot)

    # invoke cmake builds.
    if (isWindows):
        if (False == configCmakeOnWin(cleanCmake)):
            print ("Error: CMake config failed.")
            returnCode = False
    elif (isLinux or isMac):
        if (False == configCmakeOnLinMac()):
            print ("Error: CMake config failed.")
            returnCode = False
    else:
        print("Unsupported OS. Please contact developers.")
        returnCode = False

    return returnCode

if __name__ == "__main__":
    main(sys.argv[1:])

