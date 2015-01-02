#!/usr/bin/env python
#
#  @file  Run_In_BaTLab.py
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
    parser = argparse.ArgumentParser(description='Sets up for building and testing in the BaTLab.')

    parser.add_argument('-v', '--verbose', help='Give extra information during the script execution.', action='store_true')
    parser.add_argument('-c', '--clean', help='Clean build directory prior to CMake meta-build.', action='store_true')
    parser.add_argument('-p','--platform', type=str, choices=buildPlatforms.append('All'), nargs='*', default='All', help='Specify which platform to BaT on.')

    parser.add_argument('build', type=str, choices=['Release', 'Debug'], nargs='?', default='Release', help='Specifies the build type for make-like generators.')

    parser.add_argument('commit', type=str, nargs=1, help='Specifies the build type for make-like generators.')

    args = parser.parse_args()
    return args


#################################################################################

def printConfigurationDetails():
    print ("---------------------------------------------------")
    print ("prjRoot  : %s" %prjRoot)
    print ("---------------------------------------------------\n\n")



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

# Get nuclear on the rep
def cleanRepo():
    
    for fsObject in os.listdir(prjRoot):
        if (not fsObjects == '.git'):
            removeFSObject(os.path.join(prjRoot, fsObject))
                           
    return True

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
    
    global prjRoot

    # Use git, since its probably the most accurate way to get the top level dir
    prjRoot = ""
    cmd = ["git", "rev-parse", "--show-toplevel"]
    try:
        prjRoot = subprocess.check_output(cmd)
    except subprocess.CalledProcessError as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print (prjRoot)
        return False
    
    prjRoot = prjRoot.decode().rstrip()


#################################################################################

def processArguments():
    
    if (args.verbose):
        printConfigurationDetails()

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
    
    global prjRoot
    global isWindows, isLinux, isMac
    global args
    global buildPlatforms
    
    buildPlatforms = [
                      'x86_64_Windows8',
                      'x86_64_Ubuntu14',
                      'x86_64_RedHat7',
                      'x86_64_Fedora20'
                      ]
    
    # Initial the script environment and variables
    if (not initialize()):
        printErrorMessage ("Fatal Error: Initialization of the script failed. \n\nSkipping all subsequent steps.")
        sys.stdout.flush()
        return False
    
    # Process any of the command line arguments that are handled before configuration or meta-build
    if (not processArguments()):
        printErrorMessage ("Fatal Error: Processing of command line arguments failed. \n\nSkipping all subsequent steps.")
        sys.stdout.flush()
        return False


# Name:  git show --format="%aN" COMMIT_ID
# Email: git show --format="%aE" COMMIT_ID


if __name__ == "__main__":
    main(sys.argv[1:])





