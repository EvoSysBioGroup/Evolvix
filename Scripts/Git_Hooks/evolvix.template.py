#!/usr/bin/env python
#  @file  evolvix.template
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 12/23/14  Authors and contributors as listed in the corresponding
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

from __future__ import print_function
import sys
import os
import subprocess
from subprocess import Popen, PIPE

if (os.path.isfile("../Evolvix/Python/Evolvix/__init__.py")):
    sys.path.append(os.path.abspath("../Evolvix/Python"))
elif (os.path.isfile("../Python/Evolvix/__init__.py")):
    sys.path.append(os.path.abspath("../Python/"))
else:
    print ("**Error: Evolvix python scripts folder not found by git hook template file. Unable to continue.")
    sys.exit(1)
    
    
#################################################################################

def callEvolvixHookHub():

    if os.path.exists("../Evolvix/Python/Evolvix/git/GitHookHub.py"):
        hookHubPath = os.path.abspath("../Evolvix/Python/Evolvix/git/GitHookHub.py")
    elif os.path.exists("../Python/Evolvix/git/GitHookHub.py"):
        hookHubPath = os.path.abspath("../Python/Evolvix/git/GitHookHub.py")
    else:
        print ("Unable to find the Evolvix git hook hub script. Expected it to be here: %s" % hookHubPath)
        return False
    
    # The script seems to exist, so assemble the command to call it
    # This is in the form of "git hook script name" "any command line args passed in here" "stdin without newlines"
    cmd = ["python", hookHubPath, "pre-receive"] # os.path.basename(sys.argv[0])]
    cmd.extend(sys.argv[1:])
    for line in sys.stdin:
        cmd.extend(line.split())

    # Call the hook hub script that takes care of actually running the hook features
    hookHubOutput = ""
    try:
        hookHubOutput = subprocess.check_output(cmd, universal_newlines=True)
    except subprocess.CalledProcessError as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Ret Code: %s" % (err.returncode))
        print ("Output: %s" % (err.output))
        print ("Error: %s" % (err))
        return False

    return True

#################################################################################

def callUserScript():

    # Determine user defined script path
    userScript =  os.path.abspath("user_defined/%s" % os.path.basename(sys.argv[0]))
    print ("userScript: %s" % userScript)
    
    stdOut = ""
    stdErr = ""
    
    if os.path.exists(userScript):
        # Build the command to the user script
        cmd = [userScript]
        cmd.extend(sys.argv[1:])
        try:
            # Execute the script and grab the output
            print ("cmd: ", cmd)
            subP = Popen(cmd, stdin=PIPE, stdout=PIPE, stderr=PIPE)
            stdOut, stdErr = subP.communicate(sys.stdin.read())
            subP.stdin.close()
        except Exception as err:
            print ("Failed to execute cmd: %s" % (cmd))
            print ("Error: %s" % (err))
            print ("Script output: %s" % stdOut)
            print ("Script std err: %s" % stdErr)
            return False
    else:
        print ("Couldn't find userScript: %s" % userScript)

    return True

#################################################################################

def main():
    
    errorReturned = False
    
    if not callEvolvixHookHub():
        print ("One of the Evolvix hook options returned a non-zero return code when calling %s. See previous messages for details." % os.path.basename(sys.argv[0]))
        errorReturned = True

    if not callUserScript():
        print ("The user defined hook script %s returned a non-zero return code. See previous messages for details." % os.path.basename(sys.argv[0]))
        errorReturned = True
        
    if errorReturned:
        sys.exit(1)
    else:
        sys.exit(0)
    
#################################################################################

if __name__ == "__main__":
    main()


