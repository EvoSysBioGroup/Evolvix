#!/usr/bin/env python
#  @file  post-update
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

    
#################################################################################

def BaTLab(args):

    import sys
    import subprocess
    import re

    if not args.hook_name == "post-update":
        return True

    # loop through the passed in references
    for ref in args.updated_refs:
        # Check for a tested branch
        if (ref[:17] == "refs/heads/master" or
            ref[:16] == "refs/heads/Tests" or
            ref[:19] == "refs/heads/Features" or
            ref[:15] == "refs/heads/dev-" or
            ref[:20] == "refs/tags/Releases/v"):

            # If yes, ssh cmd to submit-1.batlab.org
            # TODO : Fix this hard coding crap.
            #ssh_remote_cmd = ["ssh", "batlab", "cd ~/repos/evolvix && python --version"]
            ssh_remote_cmd = ["ssh", "batlab", "cd ~/repos/evolvix && python Run_In_BaTLab.py -f %s" % ref]
            remote_output = ""
            try:
                ssh = subprocess.Popen(ssh_remote_cmd, shell=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                remote_output = ssh.stdout.readlines()
                if remote_output == []:
                    print ("Error: %s" % ssh.stderr.readlines())
                    return False
            except Exception as err:
                print ("Failed to execute remote ssh call: %s" % (ssh_remote_cmd))
                print ("Error: %s" % (err))
                print ("Error: %s" % ssh.stderr.readlines())
                return False

            output = ' '.join([x.decode() for x in remote_output])
            print ("    Automatic building and testing submitted for branch:\n      %s\n" % ref)
            print ("    Details can be found here:")
            for line in output.splitlines():
                if re.search('http:', line):
                    print("     %s\n" % line)

    print("")
    return True

#################################################################################

