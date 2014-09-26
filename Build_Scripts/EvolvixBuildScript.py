#  @file  Evolvix_BuildScript.py
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 2/18/14  Authors and contributors as listed in the corresponding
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

import os
import sys
import subprocess
import platform
import shutil
import distutils.dir_util

# Find if MS Visual Studio compiler exists on windows setup.
def findWinCompiler():
    if (False == isWindows):
        return

    print ("Finding if MS Visual Studio compiler exists")        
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
    
    if (False == found):
        print ("No matching compiler found. Kindly set environment variables [\"EVOLVIX_COMPILER_NAME\", \"EVOLVIX_COMPILER_PATH\"] to overwrite compiler path")


# Move files from source directory to destination directory.
def moveDir(src, dest, ignore=None):
    distutils.dir_util.copy_tree(src, dest)
    #copyDir(src, dest, ignore)
    #removedir(src)


# Copy directory recursively.
def copyDir(src, dest, ignore=None):
    if (os.path.isdir(src)):
        if (not os.path.isdir(dest)):
            os.makedirs(dest)
        files = os.listdir(src)
        if (ignore is not None):
            ignored = ignore(src, files)
        else:
            ignored = set()
        for f in files:
            if (f not in ignored):
                copyDir(os.path.join(src, f), 
                                    os.path.join(dest, f), 
                                    ignore)
    else:
        shutil.copyfile(src, dest)


# Remove directory forcefully.
def removedir(dest):
    shutil.rmtree(dest, ignore_errors=True)        

    
# Clean output folders for building successfully.
def cleanAndConfigureWin():
    print("Cleaning Build directory.")

    if (os.path.isdir(buildRoot)):
        if (os.path.isdir(saveDir) == False):
            os.makedirs(saveDir)

        if (os.path.isdir(depsDir)):
            if (os.path.isdir(cmakeDir)):
                removedir(cmakeDir)
            
            moveDir(depsDir, saveDir, None)

        if (os.path.isdir(buildDir)):
            moveDir(buildDir, saveDir, None)        
        
        removedir(buildRoot)
        os.makedirs(buildRoot)
        
        if (os.path.isdir(os.path.join(saveDir, "Dependencies"))):
            moveDir(os.path.join(saveDir, "Dependencies"), buildRoot, None)
        
        if (os.path.isdir(os.path.join(saveDir, "Build"))):
            moveDir(os.path.join(saveDir, "Build"), buildRoot, None)

        removedir(saveDir)


# Build Sundial.        
def buildSundial():
    print ("Building Sundials.")
    os.chdir(buildRoot)
    sundialCmake = os.path.join(prjRoot, "CMake/Update_Sundials_Runtime.cmake")
    cmakeCmd = ["cmake.exe", "-P", sundialCmake]
    retCode = subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=True)

# Launch Evolvix CMake build.
def launchCMake():
    cmakePath = os.path.join(prjRoot, "CMake")
    os.chdir(buildRoot)

    if (isWindows):
        shellParams=True
        cmakeCmd = ["cmake.exe", "-G", os.environ.get('EVOLVIX_COMPILER_NAME'), cmakePath]
    elif (isLinux):
        print ("Building Evolvix for Linux")    
        shellParams=False
        cmakeCmd = ["cmake", "-D", "CMAKE_BUILD_TYPE=Debug", cmakePath]
    elif (isMac):
        print ("Building Evolvix for Mac OS")
        shellParams=False
        cmakeCmd = ["cmake", "-GXcode", cmakePath]
    else:
        print("Unsupported OS. Please contact developers.")
        return

    retCode = subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=shellParams)

# Build Evolvix for Windows.        
def buildOnWin():
    print ("Building Evolvix for Windows")
    if ((os.environ.get('EVOLVIX_COMPILER_PATH') is None) or
       (os.environ.get('EVOLVIX_COMPILER_NAME') is None)):
       print ("No compiler found. Please add environment variables: EVOLVIX_COMPILER_PATH & EVOLVIX_COMPILER_NAME")
       return

    launchCMake()



# Build Evolvix for Linux / Mac.       
def buildOnLinuxMac():
    cmakeCache = os.path.join(buildRoot, "CMakeCache.txt")
    if (os.path.exists(cmakeCache)):
        os.remove(cmakeCache)

    launchCMake()


# Clean & Configure Evolvix for Windows.
# Also try finding if VS compiler exists on the system.       
def setupOnWin():
    print("Found Windows OS.")
    cleanAndConfigureWin()

    # Auto detect compiler only if user has not overwritten any.
    if (os.environ.get('EVOLVIX_COMPILER_PATH') is None):
        findWinCompiler()

# Identify current OS.
isWindows=(platform.system().lower().find("windows") > -1)
isLinux=(platform.system().lower().find("linux") > -1)
isMac=(platform.system().lower().find("darwin") > -1)

# Setup global paths
prjRoot=os.path.abspath(os.path.join(os.getcwd(), os.path.pardir))
buildRoot = os.path.join(prjRoot, "Build")
depsDir=os.path.join(buildRoot, "Dependencies")
buildDir=os.path.join(buildRoot, "Build")
saveDir=os.path.join(prjRoot, "save_from_deletion")
cmakeDir=os.path.join(depsDir, "cmake")

print ("prjRoot  :%s" %prjRoot)
print ("buildRoot:%s" %buildRoot)
print ("depsDir  :%s" %depsDir)
print ("buildDir :%s" %buildDir)
print ("saveDir  :%s" %saveDir)
print ("cmakeDir :%s" %cmakeDir)

if (isWindows):
    setupOnWin()
    buildOnWin()
    buildSundial()
elif (isLinux or isMac):
    buildOnLinuxMac()
else:
    print("Unsupported OS. Please contact developers.")
