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
import os, sys
import argparse
import subprocess
import shutil
import re
import hashlib

is_bare = False
top_dir = ""
git_dir = ""
script_dir = ""
test_root = ""
test_dir = ""
test_repo = ""
batlab_dir = ""
batlab_dest = ""

buildPlatforms = [
    'x86_64_Ubuntu14',
    'x86_64_RedHat7',
    'x86_64_Fedora20',
    'x86_64_Fedora21',
    'x86_64_MacOSX10',
    'x86_64_Windows7'
]
                      
###############################################################################

def main():
    
    # Initial the script environment and variables
    if (not initialize()):
        printNotificationMessage ("Fatal Error: Initialization of the script failed.\n\n" +
                                  "Skipping all subsequent steps.", "Error")
        return False
    
    # Process any of the command line arguments that should be handled prior
    # to getting down to business
    if (not processArguments()):
        printNotificationMessage ("Fatal Error: Processing of command line arguments failed.\n\n" +
                                  "Skipping all subsequent steps.", "Error")
        return False

    # Get down to business. Prep the commit for submission in the BaTLab
    if (not prepCommit()):
        printNotificationMessage ("Fatal Error: Prepping of the commit failed. \n\n" + 
                                  "Skipping all subsequent steps.", "Error")
        return False

    # Submit the BaT request
    if (not submitBaTRequest()):
        printNotificationMessage ("Fatal Error: Submitting the build and test request failed.\n\n" +
                                  "Skipping all subsequent steps.", "Error")
        return False


###############################################################################

def initialize():
    
    ret_val = True
    if not parseArgs(): return False

    return True


###############################################################################

def processArguments():
    
    return True


###############################################################################

def prepCommit():
    
    output = ""

    # Pull all the refs from remote (you did make a --mirror clone, right?)
    # TODO : Get this working with a regular repo.  I didn't have time to
    #        get all the logic working for dealing with branching and what
    #        have you. That would be good to have.
    if not gitRemoteUpdate():
        printNotificationMessage ("gitRemoteUpdate failed.", "Error")
        return False

    # Try to build the full repo path
    if not getTestRepoDir():
        printNotificationMessage ("getWorkingRepoDir failed.", "Error")
        return False

    # Now make a copy of the repo to work in
    if not cloneBareRepo():
        printNotificationMessage ("clone bare repo failed.", "Error")
        return False
    
    # TODO : Install hooks into test repo, if any
    
    if not configureTestRepo():
        printNotificationMessage ("configureTestRepo failed.", "Error")
        return False

    return True

###############################################################################

def configureTestRepo():
    global batlab_dest
    from Evolvix.util import pushd
    try:
        with pushd(test_repo):
            checkOutput(["git", "submodule", "update", "--init"])
            userEmail = checkOutput(["git", "show", "--no-patch", "--format=%ae"])
    except: return False

    # copy the source BaTLab dir
    try:
        getBaTLabScriptDir()
        batlab_dest = os.path.join(test_dir, "BaTLab")
        shutil.copytree(batlab_dir, batlab_dest)
    except:
        printNotificationMessage("Unable to copy the BaTLab input template folder.", "Error")
    
    # generate a copy_all.scp file
    if not writeCopyAllScript(os.path.abspath(os.path.join(batlab_dest, "copy_all.scp"))):
        printNotificationMessage("Failed to write copy_all.scp file.", "Error")
        return False
    
    # Replace contact email and populate platform info
    if not configureRunSpec(os.path.abspath(os.path.join(batlab_dir, "platform.run-spec")),
                          os.path.abspath(os.path.join(batlab_dest, "platform.run-spec")), userEmail):
        printNotificationMessage("Configuring run spec file failed.", "Error")
        return False

    return True

###############################################################################

def configureRunSpec(src, dst, email):

    if not os.path.exists(src):
        printNotificationMessage("platform.run-spec file not found at %s" % src, "Error")
        return False
    
    try:
        input = open(src, 'r')
        output = open(dst, 'w')
        output.truncate()
    
        for line in input:
            if bool(re.search(r'notify =', line)):
                output.write("notify = %s\n" % email)
            elif bool(re.search(r'platforms =', line)):
                if args.platform == "All":
                    output.write("platforms = %s\n" % ', '.join(buildPlatforms))
                else:
                    output.write("platforms = %s\n" % ', '.join(args.platform))
            else:
                output.write(line)
                
        input.close()
        output.close()
        
    except Exception as err:
        printNotificationMessage("IO Error with platform.run-spec. Error: %s" % err, "Error")
        return False
    
    return True


###############################################################################

def writeCopyAllScript(file_path):

    copyAll = open(file_path, 'w')
    copyAll.truncate()
    copyAll.write("method = scp\n")
    copyAll.write("scp_file = %s\n" % os.path.join(test_dir, "*"))
    copyAll.write("recursive = true\n")
    copyAll.close()

    return True

###############################################################################

def gitRemoteUpdate():
    try:
        checkOutput(["git", "remote", "update", "--prune"])
    except: return False

    return True

###############################################################################

def gitCfgTestDir():
    global test_root
    try: 
        test_root = checkOutput(["git", "config", "--get", "Evolvix.TestDir"])
    except: return False

    return True

###############################################################################

def cloneBareRepo():

    mkdir_p(test_dir)
    try: checkOutput(["git", "clone", "--quiet", "--single-branch",
                     "--branch", args.ref, git_dir, test_repo])
    except: return False
    
    return True

###############################################################################

def getTestRepoDir():

    global test_repo
    global test_dir
    
    # Get the commit hash
    try: commitSHA = checkOutput(["git", "show-ref", "--hash", args.ref])
    except:
        printNotificationMessage("Failed to get commit SHA for ref %s" % args.ref, "Error")
        return False
    
    if bool(args.commit):
        if args.commit != commitSHA:
            printNotificationMessage ("The commit passed to the script does not match the commit of the ref.", "Error")
    else:
        args.commit = commitSHA
    
    repo_base_dir = os.path.join(test_root, args.commit[:12])
    test_dir = repo_base_dir
    if os.path.exists(test_dir):
        if args.force:
            length = 6
            while (os.path.exists(test_dir) and length <= 40):
                test_dir = repo_base_dir + "_" + hashlib.sha1(args.ref.encode()).hexdigest()[:length]
                length += 1
            if length > 40:
                printNotificationMessage("Something is wrong with creating " +
                                         "the working test repository folder path.",
                                         "Error")
                return False
        else:
            print ("Commit %s on ref %s is already being processed.  Probably several " % (args.commit, args.ref) +
                   "refs were pushed on the same commit. This commit will not be tested " +
                   "in combination with this ref. Use --force to force testing.")
            return False

    # A little hack to make the path generic for all the platforms
    # When this gets copied over, the test will see ~/user_dir/repo
    test_dir = os.path.abspath(test_dir)
    test_repo = os.path.join(test_dir, "repo")

    return True

###############################################################################
def getBaTLabScriptDir():
    global batlab_dir
    batlab_dir = os.path.abspath(os.path.join(script_dir, "..", "BaTLab"))

###############################################################################
def submitBaTRequest():

    # Call the nmi_submit app to submit the job    
    try:
        with pushd(batlab_dest):
            nmi_output = checkOutput(["nmi_submit", "platform.run-spec"])
    except:
        return False

    print("%s" % nmi_output)

    return True
    
    
###############################################################################

def checkOutput(cmd):

    try:
        output = subprocess.check_output(cmd)
        return output.decode().rstrip()
    except Exception as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print ("Output: %s" % output)
        raise err

        
###############################################################################

def setGlobalPaths():
    
    global top_dir
    global git_dir
    global script_dir
    global is_bare

    # Use git to determine if this a bare repo or to get the top level dir
    try:
        git_dir = checkOutput(["git", "rev-parse", "--git-dir"])
        if not checkOutput(["git", "rev-parse", "--is-bare-repository"]) == "true":
            top_dir = checkOutput(["git", "rev-parse", "--show-toplevel"])
        else:
            is_bare = True
    except: return False
    
    # get the directory to use as the working dir
    if not gitCfgTestDir():
        printNotificationMessage("Evolvix.TestDir is likely not set.\nTry calling:\n\n" +
                                 "'git config Evolvix.TestDir <dir>'\n\nWhere <dir> is " +
                                 "where you want the temp test folders to go.", "Error")
        return False
        
    # Find the script dir that contains the supporting scripts
    if os.path.exists(os.path.join(os.getenv("EVOLVIX_SCRIPT_DIR"), "Python")):
        script_dir = os.path.abspath(os.path.join(os.getenv("EVOLVIX_SCRIPT_DIR"), "Python"))
    elif os.path.exists(os.path.join(git_dir, "Evolvix", "Python", "Evolvix")):
        script_dir = os.path.abspath(os.path.join(git_dir, "Evolvix", "Python"))
    elif os.path.exists(os.path.join(git_dir, "..", "Scripts", "Python", "Evolvix")):
        script_dir = os.path.abspath(os.path.join(git_dir, "..", "Scripts", "Python"))
    else:
        printNotificationMessage("Unable to locate supporting Evolvix scripts " +
                                 "in GitHookHub.py. Unable to continue.", "Error")
        return False

    return True

###############################################################################

def parseArgs():

    global args
    buildPlatformsAndAll = buildPlatforms
    buildPlatformsAndAll.append('All')
    
    parser = argparse.ArgumentParser(description='Sets up for building and testing in the BaTLab.')
    parser.add_argument('-v', '--verbose', help='Give extra information during the script execution.', action='store_true')
    parser.add_argument('-c', '--clean', help='Clean build directory prior to CMake meta-build.', action='store_true')
    parser.add_argument('-f', '--force', help='Force the testing of all ref/commit combinations', action='store_true')
    parser.add_argument('-p','--platform', type=str, choices=buildPlatformsAndAll, nargs='*', default='All', help='Specify which platform to BaT on.')
    parser.add_argument('build', type=str, choices=['Release', 'Debug'], nargs='?', default='Release', help='Specifies the build type for make-like generators.')
    parser.add_argument('--commit', type=str, help='Specifies the commit that the ref should be on.')
    parser.add_argument('ref', type=str, help='Specifies the ref to test.')

    args = parser.parse_args()
    
    args.ref = args.ref.replace("refs/heads/", "")
    
    if bool(args.commit):
        if len(args.commit) != 40:
            printNotificationMessage ("Fatal Error: Commit sha1 appears to be invalid. \n\nReason: Incorrect length.\nSHA1: %s\nLength: %i" % (args.commit, len(args.commit)), "Error")
            return False
        elif not bool(re.match(r'^[A-Fa-f0-9]+$', args.commit)):
            printNotificationMessage ("Fatal Error: Commit sha1 appears to be invalid. \n\nReason: Invalid characters detected.\nSHA1: %s" % args.commit, "Error")
            return False
        
    return True


###############################################################################

def printNotificationMessage(msg, level):

    if (not isinstance(msg, str)):  # This is a bit of a hack. Will fail if UNICODE is passed.  Should actually check for basestring to be 2.x compliant
        printNotificationMessage("Developer Error: The printNotificationMessage function was called with a type that is not a string.", "Warning")
        return False
    
    if (msg == ""):
        printNotificationMessage("Developer Error: The printNotificationMessage function was called with an empty message string.  Some message is required.", "Warning")
        return False
    
    print("\n\n\n")
    print("**********************************************************")
    print("**********                                      **********")
    print("********              %s Message               ********" % level)
    print("**********                                      **********")
    print("**********************************************************\n\n")
    print(msg)
    print("\n\n")
    print("**********************************************************")
    print("**********************************************************")


###############################################################################

# Remove directory forcefully.
def cleanDir(dirPath):
    if os.path.isdir(dirPath) : removeFSObject(dirPath)
    os.mkdir(dirPath)


###############################################################################
def removeFSObject(fsObjectPath):
    if os.path.isfile(fsObjectPath)  : os.remove(fsObjectPath)
    elif os.path.isdir(fsObjectPath) : shutil.rmtree(fsObjectPath)


###############################################################################

if __name__ == "__main__":

    if not setGlobalPaths():
        printNotificationMessage("Failed to initialize paths correctly.", "Error")
        sys.exit(1)
        
    sys.path.append(script_dir)
    from Evolvix.util import *

    if main():
        print("Job successfully submitted to the BaTLab.")
        sys.exit(0)
    else:
        sys.exit(1)
