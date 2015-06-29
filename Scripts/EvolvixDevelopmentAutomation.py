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
    parser.add_argument('-c', '--clean', help='Clean build directory prior to a full run of CMake (you can specify the Generator to be used).', action='store_true')
    parser.add_argument('-b', '--build', help='Build the project after CMake meta-build is complete.', action='store_true')
    parser.add_argument('-t', '--test',  help='Run ctest after the build is complete.', action='store_true')
    parser.add_argument('-G', '--Generator', type=str, help="""Manually select the generator for CMake to configure. 
          \nFor example: \n
          python ./EvolvixDevelopmentAutomation.py --clean -G Xcode  
          \n If nothing is specified, then "make" is called on UNIX platforms 
          \n On Windows only VisualStudio is supported out of the box. """)
    parser.add_argument('-d', '--doc', help='Generate the HTML and PDF documentation.', action='store_true')

    parser.add_argument('build_type', type=str, choices=['Release', 'Debug'], nargs='?', default='Debug', help='Specifies the build type for make-like generators.')

    args = parser.parse_args()
    return args


#################################################################################

def printConfigurationDetails():
    global prjRoot, buildRoot, cmakeDir
    print ("---------------------------------------------------")
    print ("prjRoot  : %s" %prjRoot)
    print ("buildRoot: %s" %buildRoot)
    print ("cmakeDir : %s" %cmakeDir)
    print ("---------------------------------------------------")



#################################################################################

def printErrorMessage(msg):

    if (not isinstance(msg, str)):  # This is a bit of a hack. Will fail if UNICODE is passed.  Should actually check for basestring to be 2.x compliant
        printErrorMessage("Developer Error: The printErrorMessage function was called with a type that is not a string.")
    
    if (msg == ""):
        printErrorMessage("Developer Error: The printErrorMessage function was called with an empty message string.  Some message is required.")
    
    print("\n\n\n")
    print("**********************************************************")
    print("**********                                      **********")
    print("********         Error Message                    ********")
    print("**********                                      **********")
    print("**********************************************************\n\n")
    print(msg)
    print("\n\n")
    print("**********************************************************")
    print("**********************************************************")


#################################################################################

# Find if MS Visual Studio compiler exists on windows setup.
def findWinCompiler():
    if (not isWindows):
        return

    global evolvixGenerator

    found = False

    winCompilers = None

    print ("Checking if MS Visual Studio compiler exists")
    try:
        winCompilers = {
            'Visual Studio 14 Win64'      :os.environ['ProgramFiles(x86)']+'\\Microsoft Visual Studio 14.0\\VC\\bin\\cl.exe',
            'Visual Studio 12 Win64'      :os.environ['ProgramFiles(x86)']+'\\Microsoft Visual Studio 12.0\\VC\\bin\\cl.exe'
        }
    except:
        pass

    if (winCompilers):
        # finding if MSVC compiler exists.
        for key,value in winCompilers.items():
            if (os.path.isfile(value)):
                print ("Found a matching compiler: '%s'" % (key))
                evolvixGenerator = key
                return True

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

# Update Sundials runtime when building on Windows.
def updateSundialsRuntime():
    
    # If this isn't Windows, we don't need to be doing this
    if (not isWindows):
        printErrorMessage("updateSundialsRuntime called on an operating system other than Windows.")
        return False
    
    global buildRoot, cmakeDir

    os.chdir(buildRoot)

    sundialCmake = os.path.join(cmakeDir, "Utilities\\Update_Sundials_Runtime.cmake")
    cmakeCmd = ["cmake", "-P", sundialCmake]

    print ("Updating Sundials runtime.")
    print ("Command: " + ' '.join(cmakeCmd))
    if (subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=True)):
        return False

    return True


#################################################################################

# Launch ctest to test the project build
def testProject():
    
    global buildRoot
    
    os.chdir(buildRoot)
    
    testCmd = "ctest"
    
    if (isWindows):
        shellParams=True
    else:
        shellParams=False
    
    print ("Calling ctest to test the project.\n")
    print ("Command: " + testCmd)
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
    
    buildCmd = ["cmake", "--build", "."]
    
    # Add any generator specific commands here
    if (evolvixGenerator == "Unix Makefiles"):
        # Tell make to build in parallel
        buildCmd[len(buildCmd):] = ["--", "-j"]
    elif (evolvixGenerator == "Xcode"):
        # Xcode builds faster without the -j flag
        buildCmd[len(buildCmd):] = ["--config", args.build_type]
    elif ((isLinux or isMac) and not evolvixGenerator):
        # Tell make to build in parallel
        buildCmd[len(buildCmd):] = ["--", "-j"]
    else:
        # Assume we're working with a multi-cfg generator if there isn't logic above to catch other generators
        # Tell the build system what build type to use
        buildCmd[len(buildCmd):] = ["--config", args.build_type]
    
    if (isWindows):
        shellParams=True
    else:
        shellParams=False

    print ("Calling CMake to build the project.")
    print ("Command: " + ' '.join(buildCmd) + "\n\n")
    # if cmake running fails then report error.
    if (0 != subprocess.check_call(buildCmd, stderr=subprocess.STDOUT, shell=shellParams)):
        return False
    
    return True


#################################################################################

# Launch CMake to generate cmake Evolvix project config files.
def launchCMake():

    global buildRoot, cmakeDir
    
    os.chdir(buildRoot)
    
    global evolvixGenerator
    
    # Put the build type for good measure. Multi-cfg generators will ignore it
    cmakeCmd = ["cmake", "-DCMAKE_BUILD_TYPE=" + args.build_type]
    
    # If a generator was specified, then use it. Otherwise, let CMake decide what to use
    if (evolvixGenerator):
        cmakeCmd.append("-G")
        cmakeCmd.append(evolvixGenerator)
    
    # Tell CMake where to find the CMakeLists.txt file
    cmakeCmd.append(cmakeDir)

    # Set shell params based on OS
    if (isWindows):
        shellParams=True
    else:
        shellParams=False

    print ("Calling CMake to meta-build the project.")
    print ("Command: " + ' '.join(cmakeCmd) + "\n\n")
    # if cmake running fails then report error.
    if (0 != subprocess.check_call(cmakeCmd, stderr=subprocess.STDOUT, shell=shellParams)):
        return False

    # update sundials runtime on windows
    if (isWindows):
        if (not updateSundialsRuntime()):
            return False
		
    return True

#################################################################################

# Configure the generator to use for the project
# If Windows, try finding if VS compiler exists on the system.
def selectGenerator():

    global args
    global evolvixGenerator
    
    # The command line take precedent over all other generator configurations
    if (args.Generator):
        evolvixGenerator = args.Generator
        print ("Using generator: " + evolvixGenerator)
        return True
    
    # See if the generator variable has something in it
    if (os.environ.get('EVOLVIX_GENERATOR_NAME')):
        evolvixGenerator = os.environ.get('EVOLVIX_GENERATOR_NAME')
        print ("Using generator: " + evolvixGenerator)
        return True

    if (isWindows):
        # Auto detect compiler on Windows only if user has not specified one.
        if (findWinCompiler()):
            print ("Using generator: " + evolvixGenerator)
            return True


    # If we've reached here, no generator has been specified, so we'll roll the dice and let CMake pick the default
    return True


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
        print ("\n" + osMsg + "\n")
    else:
        printErrorMessage ("Unsupported operating system detected: " + platform.system() + ". Please contact developers.")
        return False

    return True


#################################################################################

def setGlobalPaths():
    
    global prjRoot, buildRoot, cmakeDir

    prjRoot=os.path.abspath(os.path.join(os.getcwd(), os.path.pardir))
    buildRoot = os.path.join(prjRoot, "Build")
    cmakeDir=os.path.join(prjRoot, "CMake")


#################################################################################

def processArguments():
    
    if (args.verbose):
        printConfigurationDetails()
    
    # Create Build directory if it doesnt exist. Clean as necessary.
    if (not os.path.isdir(buildRoot)):
        os.makedirs(buildRoot)
    elif (args.clean):
        try:
            cleanDir(buildRoot)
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

    # Clear out the generator
    global evolvixGenerator
    evolvixGenerator = None

    return True


#################################################################################

def main(argv):
    
    global prjRoot, buildRoot, cmakeDir
    global isWindows, isLinux, isMac
    global evolvixGenerator
    global args
    
    # Initial the script environment and variables
    if (not initialize()):
        printErrorMessage ("Fatal Error: Initialization of the script failed. \n\nSkipping all subsequent steps.")
        sys.stdout.flush()
        return False
               
    # Launch build documentation
    if (args.doc):
        print('BUILDING DOCS')
        print(prjRoot)
        try:
            os.chdir(prjRoot + '/DesignDocs')
            if os.system('make html latexpdf'): return False
            os.chdir(prjRoot)
        except os.error:
            return False

    # Process any of the command line arguments that are handled before configuration or meta-build
    if (not processArguments()):
        printErrorMessage ("Fatal Error: Processing of command line arguments failed. \n\nSkipping all subsequent steps.")
        sys.stdout.flush()
        return False
    
    # Invoke cmake builds.
    if (not selectGenerator()):
        printErrorMessage ("Fatal Error: Generator detection failed. \n\nSkipping all subsequent steps.")
        sys.stdout.flush()
        return False

    # Launch CMake meta-build
    if (not launchCMake()):
        printErrorMessage ("Fatal Error: CMake meta-build step failed. \n\nSkipping all subsequent steps.")
        sys.stdout.flush()
        return False

    # Launch CMake generator build
    if (args.build or args.test):
        if (not buildProject()):
            printErrorMessage ("Fatal Error: Build step failed. \n\nSkipping all subsequent steps.")
            sys.stdout.flush()
            return False

    # Launch ctest
    if (args.test):
        if (not testProject()):
            printErrorMessage ("Fatal Error: Testing step failed. \n\nSkipping all subsequent steps.")
            sys.stdout.flush()
            return False


if __name__ == "__main__":
    main(sys.argv[1:])





