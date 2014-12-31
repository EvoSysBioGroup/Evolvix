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
#

from __future__ import print_function
import os, sys, shutil, errno
import argparse
import subprocess
import copy

if os.path.exists("../Evolvix/Python/Evolvix/__init__.py"):
    sys.path.append(os.path.abspath("../Evolvix/Python/"))
elif os.path.exists("../../Python/Evolvix/__init__.py"):
    sys.path.append(os.path.abspath("../../Python/"))
elif os.path.exists("../Python/Evolvix/__init__.py"):
    sys.path.append(os.path.abspath("../Python/"))
elif os.path.exists("../../Scripts/Python/Evolvix/__init__.py"):
    sys.path.append(os.path.abspath("../../Scripts/Python/"))
else:
    print ("Unable to locate supporting Evolvix scripts in GitHookHub.py. Unable to continue.")
    sys.exit(1)
    
from Evolvix.util import switch

hook_list = ["applypatch-msg", "pre-applypatch", "post-applypatch", "pre-commit", "prepare-commit-msg",
             "commit-msg", "post-commit", "pre-rebase", "post-checkout", "post-merge", "pre-push",
             "pre-receive", "update", "post-receive", "post-update", "pre-auto-gc", "post-rewrite"]

# A hack to pass the remaining arguments around as we process the list across functions.
remaining_args = sys.argv[1:]

#################################################################################

def main():

    # get enabled feature list
    # iterate through features
    # run if appropriate for this feature
    # throw !0 return code if any features do

    args = parse_args()

    process_command_line(args)

    parse_hook_args(args)

    print (vars(args))

    return True
    

#################################################################################

def parse_args():

    global remaining_args
    
    parser = argparse.ArgumentParser(description='The Evolvix git hook hub. Where all Evolvix hooks are processed.')
    parser.add_argument('hook_name', type=str, choices=hook_list,
                        help='Hook - This is the name of the git hook that generated this call.'+
                        'Possible values are:  '+', '.join(hook_list),  metavar='')
    parser.add_argument('--install', action='store_true', help='Install the hook scripts to use the Evolvix git hook feature manager. ' +
                        'The script will create the hook scripts if they do not already exist. ' +
                        'And it will make backups and attempt to add the appropriate code to existing files if they do exists.')
    args_ns, remaining_args = parser.parse_known_args(args=remaining_args)
    
    return args_ns

#################################################################################

def parse_hook_args(args_ns):

    parser = addHookSpecificArgs(args_ns.hook_name)

    repeating_args, remaining = parser.parse_known_args(args=remaining_args, namespace=args_ns)
    while remaining:
        another_set, remaining = parser.parse_known_args(args=remaining, namespace=args_ns)

    return args_ns

#################################################################################

def process_command_line(args):
    if args.install:
        installHooks()
        sys.exit(0)
        

#################################################################################

def addHookSpecificArgs(hook):

    parser = argparse.ArgumentParser('Command line parser for ' + hook + ' git hook.')
    for case in switch(hook):

        if case("applypatch-msg"):
            addArgGroup_applypatch_msg(parser)
            
        elif case("prepare-commit-msg"):
            addArgGroup_prepare_commit_msg(parser)

        elif case("commit-msg"):
            addArgGroup_commit_msg(parser)

        elif case("pre-rebase"):
            addArgGroup_pre_rebase(parser)

        elif case("post-checkout"):
            addArgGroup_post_checkout(parser)

        elif case("post-merge"):
            addArgGroup_post_merge(parser)

        elif case("pre-push"):
            addArgGroup_pre_push(parser)

        elif case("pre-receive"):
            addArgGroup_pre_receive(parser)

        elif case("update"):
            addArgGroup_update(parser)

        elif case("post-receive"):
            addArgGroup_post_receive(parser)

        elif case("post-update"):
            addArgGroup_post_update(parser)

        elif case("post-rewrite"):
            addArgGroup_post_rewrite(parser)

        elif case("pre-applypatch"): pass
        elif case("post-applypatch"): pass
        elif case("pre-commit"): pass
        elif case("post-commit"): pass
        elif case("pre-auto-gc"): pass
        else:
            raise Exception("Unknown hook name found in addHookSpecificArgs GitHookHub.py")

        return parser
        

#################################################################################

def addArgGroup_applypatch_msg(parser):
    argGroup = parser.add_argument_group('applypatch-msg', 'Hook specific arguments.')
    argGroup.add_argument('commit_msg', type=str)

def addArgGroup_prepare_commit_msg(parser):
    argGroup = parser.add_argument_group('prepare-commit-msg', 'Hook specific arguments.')
    argGroup.add_argument('commit_file', type=str)
    argGroup.add_argument('commit_source', type=str, nargs='?', choices=['message','template','merge','squash','commit'])
    argGroup.add_argument('commit_SHA1', type=str, nargs='?')

def addArgGroup_commit_msg(parser):
    argGroup = parser.add_argument_group('commit-msg', 'Hook specific arguments.')
    argGroup.add_argument('commit_file', type=str)

def addArgGroup_pre_rebase(parser):
    argGroup = parser.add_argument_group('pre-rebase', 'Hook specific arguments.')
    parser = argparse.ArgumentParser(description='pre-rebase')
    argGroup.add_argument('upstream', type=str)
    argGroup.add_argument('rebased_branch', type=str, nargs='?')

def addArgGroup_post_checkout(parser):
    argGroup = parser.add_argument_group('post-checkout', 'Hook specific arguments.')
    argGroup.add_argument('prev_head', type=str)
    argGroup.add_argument('new_head', type=str)
    argGroup.add_argument('checkout_type', type=int, choices=[0,1])

def addArgGroup_post_merge(parser):
    argGroup = parser.add_argument_group('post-merge', 'Hook specific arguments.')
    argGroup.add_argument('squash', type=int, choices=[0,1])
    args = parser.parse_args()

def addArgGroup_pre_push(parser):
    argGroup = parser.add_argument_group('pre-push', 'Hook specific arguments.')
    argGroup.add_argument('remote_name', type=str)
    argGroup.add_argument('remote_location', type=str)
    argGroup.add_argument('local_ref', type=str)
    argGroup.add_argument('local_sha', type=str)
    argGroup.add_argument('remote_ref', type=str)
    argGroup.add_argument('remote_sha', type=str)
    
def addArgGroup_pre_receive(parser):
    argGroup = parser.add_argument_group('pre-receive', 'Hook specific arguments.')
    argGroup.add_argument('old', type=str, action='append')
    argGroup.add_argument('new', type=str, action='append')
    argGroup.add_argument('ref_name', type=str, action='append')

def addArgGroup_post_receive(parser):
    argGroup = parser.add_argument_group('pre-receive', 'Hook specific arguments.')
    argGroup.add_argument('old_value', type=str)
    argGroup.add_argument('new_value', type=str)
    argGroup.add_argument('ref_name', type=str)

def addArgGroup_update(parser):
    argGroup = parser.add_argument_group('update', 'Hook specific arguments.')
    argGroup.add_argument('updated_ref', type=str)
    argGroup.add_argument('old_name', type=str)
    argGroup.add_argument('new_name', type=str)

def addArgGroup_post_update(parser):
    argGroup = parser.add_argument_group('post-update', 'Hook specific arguments.')
    argGroup.add_argument('ref_name', type=str, nargs='+')

def addArgGroup_post_rewrite(parser):
    argGroup = parser.add_argument_group('post-rewrite', 'Hook specific arguments.')
    argGroup.add_argument('invoking_cmd', type=str, choices=["amend", "rebase"])
    argGroup.add_argument('old_sha1', type=str)
    argGroup.add_argument('new_sha1', type=str)

#################################################################################

def installHooks():

    git_dir = ""
    cmd = ["git", "rev-parse", "--git-dir"]
    try:
        git_dir = subprocess.check_output(cmd)
    except subprocess.CalledProcessError as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print (cmd_output)
        return False

    git_dir = git_dir.decode().rstrip()
    hooks_dir =  "%s/hooks" % git_dir
    backup_dir = "%s/backup" % hooks_dir
    
    for script in hook_list:
        script_path = "%s/%s" % (hooks_dir, script)
        if os.path.exists(script_path):
            if not os.path.exists(backup_dir):
                os.mkdir(backup_dir)
            backup_path = "%s/%s" % (backup_dir, script)
            count = 1
            while os.path.exists(backup_path):
                count += 1
                backup_path = "%s/%s_%s" % (backup_dir, script, count)
            shutil.copy(script_path, backup_path)
            # Add some code to insert the proper calling code into the existing file
        else:
            template_path = os.path.abspath("%s/../Scripts/Git_Hooks/evolvix.template" % git_dir)
            shutil.copy(template_path, script_path)

    return True

#################################################################################

if __name__ == "__main__":
    main() #sys.argv[1:])

