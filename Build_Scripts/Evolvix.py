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


from __future__ import print_function
import os
import sys
import argparse
import subprocess
import platform
import shutil
import distutils.dir_util


#################################################################################

def parseArgs():
    parser = argparse.ArgumentParser(description='Configure the Evolvix project. Also handles some build automation.')

    parser.add_argument('-v', '--verbose', help='Give extra information during the script execution.', action='store_true')
    parser.add_argument('-c', '--clean', help='Clean build directory prior to CMake meta-build.', action='store_true')
    parser.add_argument('-b', '--build', help='Build the project after CMake meta-build is complete.', action='store_true')
    parser.add_argument('-t', '--test',  help='Run ctest after the build is complete.', action='store_true')

    parser.add_argument('build_type', type=str, choices=['Release', 'Debug'], nargs='?', default='Debug', help='Specifies the build type for make-like generators.')

    args = parser.parse_args()
    return args


#################################################################################

def printConfigurationDetails():
    global prjRoot, buildRoot, depsDir, buildDir, saveDir, cmakeDir
    print ("---------------------------------------------------")
    print ("prjRoot  : %s" %prjRoot)
    print ("buildRoot: %s" %buildRoot)
    print ("depsDir  : %s" %depsDir)
    print ("buildDir : %s" %buildDir)
    print ("saveDir  : %s" %saveDir)
    print ("cmakeDir : %s" %cmakeDir)
    print ("---------------------------------------------------")



#################################################################################

def printErrorMessage(msg):

    if (not isinstance(msg, str)):  # This is a bit of a hack. Will fail if UNICODE is passed.  Should actually check for basestring to be 2.x compliant
        printErrorMessage("Developer Error: The printErrorMessage function was called with a type that is not a string.")
    
    if (msg == ""):
        printErrorMessage("Developer Error: The printErrorMessage function was called with an empty message string.  Some message is required.")
    
    print("\n\n\n\n")
    print("**********************************************************")
    print("**********                                      **********")
    print("********         Error Message                    ********")
    print("**********                                      **********")
    print("**********************************************************\n\n\n")
    print(msg)
    print("\n\n\n")
    print("**********************************************************")
    print("**********************************************************")


#################################################################################

# Find if MS Visual Studio compiler exists on windows setup.
def findWinCompiler():
    if (False == isWindows):
        return

    found = False

    print ("Checking if MS Visual Studio compiler exists")
    winCompilers = {
         'Visual Studio 12 Win64' :os.environ['ProgramFiles(x86)']+'\\Microsoft Visual Studio 12.0\\VC\\bin\\cl.exe',
         'Visual Studio 12'       :os.environ['ProgramW6432']+'\\Microsoft Visual Studio 12.0\\VC\\bin\\cl.exe',
         }

    # finding if MSVC compiler exists.
    for key,value in winCompilers.items():
        if (os.path.isfile(value)):
            print ("Found a matching compiler..%s=%s" % (key,value))
            os.environ['EVOLVIX_COMPILER_NAME'] = key
            os.environ['EVOLVIX_COMPILER_PATH'] = value
            found = True
            break

    return found


#################################################################################

# Move files from source directory to destination directory.
def moveDir(src, dest):
    try:
        shutil.move(src, dest)
        return True
    except getopt.GetoptError as e:
        printErrorMessage (str(e) + "\n\nError: move directory failed")
        return False


#################################################################################

# Remove directory forcefully.
def cleanDir(dirPath):
    if os.path.isdir(dirPath) : removeFSObject(dirPath)
    os.mkdir(dirPath)


#################################################################################
def removeFSObject(fsObjectPath):
    if os.path.isfile(fsObjectPath)  : os.remove(fsObjectPath)
    elif os.path.isdir(fsObjectPath) : shutil.rmtree(fsObjectPath)


#################################################################################

# Update Sundials runtime.
def updateSundialsRuntime():
    print ("Updating Sundials runtime.")
    os.chdir(buildRoot)
    sundialCmake = os.path.join(prjRoot, "CMake\\Utilities\\Update_Sundials_Runtime.cmake")
    cmakeCmd = ["cmake.exe", "-P", sundialCmake]
    retCode = subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=True)


#################################################################################

# Launch ctest to test the project build
def testProject():
    
    global isWindows, isLinux, isMac
    global buildRoot
    
    os.chdir(buildRoot)
    
    if (isWindows):
        shellParams=True
        testCmd = "ctest.exe"
    elif (isLinux or isMac):
        shellParams=False
        testCmd = "ctest"
    else:
        printErrorMessage ("Error: Unsupported OS. Please contact developers.")
        return False
    
    # if cmake running fails then report error.
    if (0 != subprocess.check_call(testCmd, stderr=subprocess.STDOUT, shell=shellParams)):
        return False
    
    return True


#################################################################################

# Launch CMake to build the Evolvix project based on the already completed meta-build
def buildProject():
    
    global isWindows, isLinux, isMac
    global buildRoot
    
    os.chdir(buildRoot)
    
    if (isWindows):
        shellParams=True
        buildCmd = ["cmake.exe", "--build", ".", "--config", args.build_type]
    elif (isLinux):
        shellParams=False
        buildCmd = ["cmake", "--build", ".", "--", "-j"]
    elif (isMac):
        shellParams=False
        buildCmd = ["cmake", "--build", ".", "--config", args.build_type]
    else:
        printErrorMessage ("Error: Unsupported OS. Please contact developers.")
        return False
    
    # if cmake running fails then report error.
    if (0 != subprocess.check_call(buildCmd, stderr=subprocess.STDOUT, shell=shellParams)):
        return False
    
    return True


#################################################################################

# Launch CMake to generate cmake Evolvix project config files.
def launchCMake():
    cmakePath = os.path.join(prjRoot, "CMake")
    os.chdir(buildRoot)
    
    if (isWindows):
        shellParams=True
        cmakeCmd = ["cmake.exe", "-G", os.environ.get('EVOLVIX_COMPILER_NAME'), cmakePath]
    elif (isLinux):
        print ("Configuring Evolvix for Linux")
        shellParams=False
        cmakeCmd = ["cmake", "-D", "CMAKE_BUILD_TYPE=" + args.build_type, cmakePath]
    elif (isMac):
        print ("Configuring Evolvix for Mac OS")
        shellParams=False
        cmakeCmd = ["cmake", "-GXcode", cmakePath]
    else:
        printErrorMessage ("Error: Unsupported OS. Please contact developers.")
        return False
    
    # if cmake running fails then report error.
    if (0 != subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=shellParams)):
        return False

    # update sundials runtime on windows
    if (isWindows):
        if (False == updateSundialsRuntime()):
            return False
		
    return True

#################################################################################

# Generate CMake config files on Windows.
def generateCmakeConfigOnWin():
    print ("Generating CMake files.")
    if ((os.environ.get('EVOLVIX_COMPILER_PATH') is None) or
       (os.environ.get('EVOLVIX_COMPILER_NAME') is None)):
       printErrorMessage ("Fatal Error: No compiler found. Please add environment variables: EVOLVIX_COMPILER_PATH & EVOLVIX_COMPILER_NAME")
       return False



#################################################################################

# Generate CMake config files for Linux / Mac.
def configCmakeOnLinMac():
    return True


#################################################################################

# Configure Evolvix for Windows.
# Also try finding if VS compiler exists on the system.
def configCmakeOnWin():

    # Auto detect compiler only if user has not overwritten any.
    if (os.environ.get('EVOLVIX_COMPILER_PATH') is None):
        if (False == findWinCompiler()):
            printErrorMessage ("Fatal Error: No matching compiler found. Kindly set environment variables [\"EVOLVIX_COMPILER_NAME\", \"EVOLVIX_COMPILER_PATH\"] to overwrite compiler path.")
            return False

    # generate cmake config files.
    if (False == generateCmakeConfigOnWin()):
        return False

    return True


#################################################################################

def configCmake():
    
    if (isWindows):
        return configCmakeOnWin()
    elif (isLinux or isMac):
        return configCmakeOnLinMac()
    else:
        printErrorMessage ("Fatal Error: configCmake was called on an unknown operating system.")

    return False


#################################################################################

def identifyOS():

    global isWindows, isLinux, isMac

    isWindows = (platform.system().lower().find("windows") > -1)
    if (isWindows): osMsg = "Found Windows OS."

    isLinux = (platform.system().lower().find("linux") > -1)
    if (isLinux): osMsg = "Found linux based OS."

    isMac = (platform.system().lower().find("darwin") > -1)
    if (isMac): osMsg = "Found OS X operating system."

    if (isWindows or isLinux or isMac):
        print ("\n\n" + osMsg + "\n\n")
    else:
        printErrorMessage ("Unsupported operating system detected: " + platform.system() + ". Please contact developers.")
        return False

    return True


#################################################################################

def setGlobalPaths():
    
    global prjRoot, buildRoot, depsDir, buildDir, saveDir, cmakeDir

    prjRoot=os.path.abspath(os.path.join(os.getcwd(), os.path.pardir))
    buildRoot = os.path.join(prjRoot, "Build")
    depsDir=os.path.join(buildRoot, "Dependencies")
    buildDir=os.path.join(buildRoot, "Build")
    saveDir=os.path.join(prjRoot, "save_from_deletion")
    cmakeDir=os.path.join(depsDir, "cmake")


#################################################################################

def processArguments():
    
    if (args.verbose):
        printConfigurationDetails()
    
    # Create Build directory if it doesnt exist. Clean as necessary.
    if (not os.path.isdir(buildRoot)):
        os.makedirs(buildRoot)
    elif (args.clean):
        try:
            removeFSObject(buildRoot)
        except:
            printErrorMessage("Fatal Error: An unhandled error was encountered while trying to clean the build directory. \n\nError: " + sys.exc_info()[0])
            return False

    return True


#################################################################################

def initialize():
    
    # Setup global paths
    setGlobalPaths()
    
    # Identify current OS.
    if (not identifyOS()):
        return False
    
    # Parse the input arguments
    global args
    args = parseArgs()

    return True


#################################################################################

def main(argv):
    
    global prjRoot, buildRoot, depsDir, buildDir, saveDir, cmakeDir
    global isWindows, isLinux, isMac
    global args
    returnCode = True
    
    # Initial the script environment and variables
    if (not initialize()):
        printErrorMessage ("Fatal Error: Initialization of the script failed. \n\nSkipping all subsequent steps.")
        return False
    
    # Process any of the command line arguments that are handled before configuration or meta-build
    if (not processArguments()):
        printErrorMessage ("Fatal Error: Processing of command line arguments failed. \n\nSkipping all subsequent steps.")
    
    # Invoke cmake builds.
    if (not configCmake()):
        printErrorMessage ("Fatal Error: Initial configuration of CMake failed. \n\nSkipping all subsequent steps.")
        return False

    # Launch CMake meta-build
    if (not launchCMake()):
        printErrorMessage ("Fatal Error: CMake meta-build step failed. \n\nSkipping all subsequent steps.")
        return False

    # Launch CMake generator build
    if (args.build or args.test):
        if (not buildProject()):
            printErrorMessage ("Fatal Error: Build step failed. \n\nSkipping all subsequent steps.")
            return False

    # Launch ctest
    if (args.test):
        if (not testProject()):
            printErrorMessage ("Fatal Error: Testing step failed. \n\nSkipping all subsequent steps.")
            return False

if __name__ == "__main__":
    main(sys.argv[1:])





