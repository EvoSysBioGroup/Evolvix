#!/usr/bin/env python
#  @file  InSync.py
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
import subprocess
import re

#################################################################################

def InSync():
    
    cmd_output = ""
    cmd = ["git", "submodule", "status"]
    try:
        cmd_output = subprocess.check_output(cmd)
    except subprocess.CalledProcessError as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print (cmd_output)
        return False
    
    inSync = True
    for eachSubmodule in cmd_output.splitlines():
        match = re.match(r'^\+([\d\w{a,f}]+) (\S+) \((.*?)\)', eachSubmodule, re.M)
        if (match):
            inSync = False
            print ("\n\n*********************************************************************\n")
            print ("WARNING: submodule %s is now out of sync. You probably want to:\n" % (match.group(2)) +
                   "1) Double check that you don't have uncommitted changes in that repo. The last step could permanently erase them.\n" +
                   "2) Double check that you don't have a detached head in the submodule. The next step could permanently erase it.\n" +
                   "3) Run 'git submodule update', then make sure to check out an appropriate branch in the submodule.\n\n" +
                   "** SourceTree can show the wrong current commit in a submodule. git says the submodule is currently on:\n\n" +
                   " commit %s\n" % (match.group(3)))

    if (not inSync):
        print ("\n\n*********************************************************************\n\n")
    
    return inSync


#################################################################################

def main(argv):
    
    return InSync()


#################################################################################

if __name__ == "__main__":
    main(sys.argv[1:])





