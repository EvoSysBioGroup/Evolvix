#!/usr/bin/env python
#  @file  GitHookHub.py
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 12/20/14  Authors and contributors as listed in the corresponding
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

# Look for the Evolvix python script dir.

# Use the environment variable.  This is the most flexible option.
script_dir = os.path.abspath(os.path.join(os.getenv("EVOLVIX_SCRIPT_DIR",""), "Python"))
if os.path.exists(script_dir):
    pass

# The EVOLVIX_SCRIPT_DIR environment variable is not set. Start searching...

# The installed path. This is relative to .git/hooks and should be .git/Evolvix/...
elif os.path.exists("../Evolvix/Python/Evolvix/__init__.py"):
    script_dir = os.path.abspath("../Evolvix/Python/")

# Use the script inside the working dir of the repo if an installed script isn't found
elif os.path.exists("../../Scripts/Python/Evolvix/__init__.py"):
    script_dir = os.path.abspath("../../Scripts/Python/")

# For testing purposes and may be used during development.
elif os.path.exists("../../../Python/Evolvix/__init__.py"):
    script_dir = os.path.abspath("../../../Python/")

# Sorry, cant' find the script dir.
else:
    print ("Unable to locate supporting Evolvix scripts in GitHookHub.py. Unable to continue.")
    sys.exit(1)

# We didn't exit the script above, so the script_dir should be set. Append to path.
sys.path.append(script_dir)

from Evolvix.util import switch
from Evolvix.git import features

import argparse
import subprocess
import copy
import re
import imp

hook_list = ["applypatch-msg", "pre-applypatch", "post-applypatch", "pre-commit", "prepare-commit-msg",
             "commit-msg", "post-commit", "pre-rebase", "post-checkout", "post-merge", "pre-push",
             "pre-receive", "update", "post-receive", "post-update", "pre-auto-gc", "post-rewrite"]
             
top_level = ""
git_dir = ""
feature_dir = ""

###############################################################################

def main():

    # get enabled feature list
    # iterate through features
    # run if appropriate for this feature
    # throw !0 return code if any features do
    
    if not initialize(): sys.exit(1)

    args, remaining_args = parse_args()
    if not process_command_line(args): return False
    if not parse_hook_args(args, remaining_args): return False
    
    return call_features(args)


###############################################################################

def initialize():

    global top_level
    global git_dir
    global feature_dir

    # Use git to determine if this a bare repo or to get the top level dir
    try:
        git_dir = checkOutput(["git", "rev-parse", "--git-dir"])
        if not checkOutput(["git", "rev-parse", "--is-bare-repository"]) == "true":
            top_dir = checkOutput(["git", "rev-parse", "--show-toplevel"])
    except: return False

    # Get the directory of the features module
    try:
        f, feature_dir, d = imp.find_module("features")
    except ImportError as err:
        print ("Unable to find the features module. Unable to continue.")
        return False
        
    # Add the features dir directly to the path so we can access the modules dynamically
    sys.path.append(os.path.abspath(feature_dir))

    return True

###############################################################################

def parse_args():

    parser = argparse.ArgumentParser(description='The Evolvix git hook hub. Where all Evolvix hooks are processed.')
    parser.add_argument('hook_name', type=str, choices=hook_list,
                        help='Hook - This is the name of the git hook that generated this call.'+
                        'Possible values are:  '+', '.join(hook_list),  metavar='')
    parser.add_argument('--install', action='store_true', help='Install the hook scripts to use the Evolvix git hook feature manager. ' +
                        'The script will create the hook scripts if they do not already exist. ' +
                        'And it will make backups and attempt to add the appropriate code to existing files if they do exists.')
    parser.add_argument('--uninstall', action='store_true', help='Uninstall the hook scripts and supporting files. ' +
                        'And it will make backups of the current scripts, just in case.')
    remaining_args = sys.argv[1:]
    args_ns, remaining_args = parser.parse_known_args(args=remaining_args)

    return (args_ns, remaining_args)

###############################################################################

def parse_hook_args(args_ns, remaining_args):

    parser = addHookSpecificArgs(args_ns.hook_name)

    args_ns, remaining = parser.parse_known_args(args=remaining_args, namespace=args_ns)
    while remaining:
        args_ns, remaining = parser.parse_known_args(args=remaining, namespace=args_ns)

    return True

###############################################################################

def process_command_line(args):
    if args.install:
        installHookManager()
        sys.exit(0)
    if args.uninstall:
        uninstallHookManager()
        sys.exit(0)

    return True


###############################################################################

def call_features(args):

    gitcfg_features = ""
    try:
        gitcfg_features = checkOutput(["git", "config", "--get-all", "Evolvix.EnabledFeatures"]).split()
    except: return False

    # Get available features based on files in the features folder
    available_features = [ os.path.splitext(f)[0] for f in os.listdir(feature_dir)
                                     if (os.path.isfile(os.path.join(feature_dir,f)) and not re.search("__*", f)) ]
    
    enabled_features = [x for x in gitcfg_features if x in available_features]
    unknown_features = [x for x in gitcfg_features if x not in available_features]
    
    print("\n\n  Enabled git features: %s\n\n" % enabled_features)

    if unknown_features:
        print("  Unknown Evolvix git hooks detected: %s" % unknown_features)
        print("  The Evolvix git hook manager will not be able to run those. Ignoring these features.\n\n")

    # The business part of the function.  Call all of the enabled features
    all_features_passed = True
    for feature in enabled_features:
        dyn_mod = __import__ (feature)
        print("    Running feature: '%s'\n" % feature)
        if not getattr(dyn_mod, feature)(args):
            print ("    Feature %s failed\n" % feature)
            all_features_passed = False
        else:
            print ("    Feature %s ran without error\n" % feature)

    print ("  Done running all features\n\n")

    return all_features_passed

###############################################################################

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
        

###############################################################################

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
    argGroup.add_argument('updated_refs', type=str, nargs='+')

def addArgGroup_post_rewrite(parser):
    argGroup = parser.add_argument_group('post-rewrite', 'Hook specific arguments.')
    argGroup.add_argument('invoking_cmd', type=str, choices=["amend", "rebase"])
    argGroup.add_argument('old_sha1', type=str)
    argGroup.add_argument('new_sha1', type=str)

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

def installHookManager():

# This assumes a pretty simple existing hook presence, if any.
# If it's more complicated than a single hook (e.g. support scripts) this
# will fail to copy them correctly and will probably break stuff.
#
# If that's the case, the user probably knows what they're doing and will
# ready this (hopefully). In which case, you should just install this
# manually. I'll try to put together a short write up on how to do that in
# the top level scripts dir or in the user docs at some point.
#
# This could be made to work with other hook managers automatically, but
# would require some more effort to make sure everything plays nice together.

    # Set up the paths of the relevant dirs
    hooks_dir =  "%s/hooks" % git_dir
    backup_dir = "%s/backup" % hooks_dir
    user_hooks_dir = "%s/user_hooks" % hooks_dir

    # Loop through all the possible git hooks
    for script in hook_list:
        script_path = "%s/%s" % (hooks_dir, script)
        
        # If a script exists, then we need to back it up and move a copy into the user hooks dir
        if os.path.exists(script_path):
        
            script_file = open(script_path, "r")
            script_file.readline()
            name_line = script_file.readline()
            if not re.search("evolvix_hook.template", name_line):
                if not os.path.exists(backup_dir):
                    os.mkdir(backup_dir)
                if not os.path.exists(user_hooks_dir):
                    os.mkdir(user_hooks_dir)
                backup_path = "%s/%s" % (backup_dir, script)
                user_hook_path = "%s/%s" % (user_hooks_dir, script)
                count = 1
                while os.path.exists(backup_path):
                    count += 1
                    backup_path = "%s/%s_%s" % (backup_dir, script, count)
                    if (count > 1000):
                        print ("You should probably consider cleaning out the git hook backup folder.\n\n" +
                               "That folder can be found at: %s" % backup_dir)
                        break
                shutil.copy(script_path, backup_path)
                shutil.copy(script_path, user_hook_path)

        # Now that all the other details are taken care of, copy the template file to the hook dir
        template_path = os.path.abspath("%s/../Scripts/Python/Evolvix/git/evolvix_hook.template" % git_dir)
        shutil.copy(template_path, script_path)

    return True

###############################################################################

def uninstallHookManager():

    git_dir = ""
    cmd = ["git", "rev-parse", "--git-dir"]
    try:
        git_dir = subprocess.check_output(cmd)
    except subprocess.CalledProcessError as err:
        print ("Failed to execute cmd: %s" % (cmd))
        print ("Error: %s" % (err))
        print (cmd_output)
        return False

    # Set up the paths of the relevant dirs
    git_dir = git_dir.decode().rstrip()
    hooks_dir =  "%s/hooks" % git_dir
    backup_dir = "%s/backup" % hooks_dir
    user_hooks_dir = "%s/user_hooks" % hooks_dir

    # Loop through all the possible git hooks
    for script in hook_list:
        script_path = "%s/%s" % (hooks_dir, script)
        
        # Back up any existing script
        if os.path.exists(script_path):
            if not os.path.exists(backup_dir):
                os.mkdir(backup_dir)
            backup_path      = "%s/%s" % (backup_dir, script)
            count = 1
            while os.path.exists(backup_path):
                count += 1
                backup_path = "%s/%s_%s" % (backup_dir, script, count)
                if (count > 1000):
                    print ("\n\nYou should probably consider cleaning out the git hook backup folder.\n" +
                           "That folder can be found at: %s\n\n" % backup_dir)
                    break
            # Move the hook into the backup dir, which also removes it from the hook dir
            shutil.move(script_path, backup_path)

        # Move the user hook if one exists
        user_hook_path = "%s/%s" % (user_hooks_dir, script)
        if os.path.exists(user_hook_path):
            shutil.move(user_hook_path, script_path)

        # I'm disabling this for now, since we are doing a rather indelicate uninstall
        # and would rather not delete something by accident
        #
        # if os.path.exists(user_hooks_dir):
        #     shutil.rmtree(user_hooks_dir, ignore_errors=True)

    return True
    
###############################################################################

if __name__ == "__main__":
    if main():
        sys.exit(0)
    else:
        print ("A non-zero error was triggered in the git hook hub.")
        sys.exit(1)

