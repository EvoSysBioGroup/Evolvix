#!/usr/bin/env python
#  @file  VerifySubmoduleCommit.py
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

#################################################################################

def VerifySubmoduleCommit():

# first, check that all submodule commits are available by a remote
# which has the same URL as the one they are listed in.
# if [ -n "$GIT_WORK_TREE" ]
# then
#  cd "$GIT_WORK_TREE"
# fi
#
# git ls-tree $(git write-tree) | grep commit |
# while read mode type sha1 submodule
# do
#  module=$(GIT_CONFIG=.gitmodules git config --list |
#  grep '\.path='"$submodule"\$ |
#  sed 's/submodule\.\([^\.]*\)\..*/\1/')
#  if [ -z "$module" ]
#  then
#  echo "path $submodule is a submodule, but is not" \
#  "listed in .gitmodules" >&2
#  exit 1
#  fi
#  submodule_url=$(GIT_CONFIG=.gitmodules git config \
#  submodule.$submodule.url)
#
#  remotes=$(GIT_DIR=$submodule/.git git config --list |
#  grep '^remote\..*\.url='"$submodule_url" |
#  sed 's/remote\.\([^\.]*\)\..*/\1/')
#
#  found=
#  for remote in $remotes
#  do
#  found=$(GIT_DIR=$submodule/.git git name-rev \
#  --refs=refs/remotes/$remote/* $sha1 2>/dev/null |
#  grep -vw undefined)
#  [ -n "$found" ] && break
#  done
#
#  if [ -z "$found" ]
#  then
#  echo "submodule commit does not appear under tracked remote refs" >&2
#  echo "  submodule = $submodule"
#  echo ".gitmodules = $module"
#  echo "        url = $submodule_url"
#  echo "     commit = $sha1"
#  echo "  tried remotes:" $remotes
#  exit 2
#  fi
# done
#
# this is the return code of the | while sub-shell above
# rc=$?
# if [ $rc -ne 0 ]
# then
#  exit $rc
# fi


#################################################################################

def main(argv):
    
    return VerifySubmoduleCommit()


#################################################################################

if __name__ == "__main__":
    main(sys.argv[1:])





