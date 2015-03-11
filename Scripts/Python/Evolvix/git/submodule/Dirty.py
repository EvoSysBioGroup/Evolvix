#!/usr/bin/env python
#  @file  Dirty.py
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


# Useful code snippets
# - l3 = [x for x in l1 if x not in l2]
# - git submodule foreach --recursive git command

# - git status --ignore-submodules=dirty
# - git status --ignore-submodules
# - compare results

# - if git diff-index --quiet HEAD --; then
        # no changes

# From git sources:
# require_clean_work_tree () {
#     git rev-parse --verify HEAD >/dev/null || exit 1
#     git update-index -q --ignore-submodules --refresh
#     err=0
#
#     if ! git diff-files --quiet --ignore-submodules
#     then
#         echo >&2 "Cannot $1: You have unstaged changes."
#         err=1
#     fi
#
#     if ! git diff-index --cached --quiet --ignore-submodules HEAD --
#     then
#         if [ $err = 0 ]
#         then
#             echo >&2 "Cannot $1: Your index contains uncommitted changes."
#         else
#             echo >&2 "Additionally, your index contains uncommitted changes."
#         fi
#         err=1
#     fi
#
#     if [ $err = 1 ]
#     then
#         test -n "$2" && echo >&2 "$2"
#         exit 1
#     fi
# }

#################################################################################

def Dirty():

cmd_output = ""
    cmd = ["git", "diff-index", "--quiet", "HEAD", "--"]
    try:
        cmd_output = subprocess.check_output(cmd)
except subprocess.CalledProcessError as err:
    print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print (cmd_output)
        return False

#gitDiff = `git diff`
#gitDiffWithSubmodules = `git diff --ignore-submodules`
#if (gitDiff.length == gitDiffWithSubmodules.length)
#    puts "Submodules are clean, going right ahead!"
#else
#    puts "One or more submodules are dirty, can't commit.'"
#        exit 1


    cmd_output = ""
    cmd = ["git", "diff-index", "--quiet", "HEAD", "--"]
    try:
        cmd_output = subprocess.check_output(cmd)
    except subprocess.CalledProcessError as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print (cmd_output)
        return False
    
    if (cmd_output == ""):
        return True
    else:
        print ("\n\n*********************************************************************\n")
        print ("WARNING: submodule %s is now out of sync. You probably want to:\n" % (match.group(2)) +
               "1) Double check that you don't have uncommitted changes in that repo. The last step could permanently erase them.\n" +
               "2) Double check that you don't have a detached head in the submodule. The next step could permanently erase it.\n" +
               "3) Run 'git submodule update', then make sure to check out an appropriate branch in the submodule.\n\n" +
               "** SourceTree can show the wrong current commit in a submodule. git says the submodule is currently on:\n\n" +
               " commit %s\n" % (match.group(3)))

        return False


#################################################################################

def main(argv):
    
    return Dirty()


#################################################################################

if __name__ == "__main__":
    main(sys.argv[1:])





