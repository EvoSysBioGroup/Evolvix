import os
import sys
import subprocess
import platform
import shutil
import distutils.dir_util
import getopt
import re
import time
import math

# Move files from source directory to destination directory. 
def moveDir(src, dest, ignore=None):
    distutils.dir_util.copy_tree(src, dest)
    #copyDir(src, dest, ignore)
    #removedir(src)


# Copy directory recursively.
def copyDir(src, dest, ignore=None):
    if (os.path.isdir(src)):
        if (not os.path.isdir(dest)):
            os.makedirs(dest)
        files = os.listdir(src)
        if (ignore is not None):
            ignored = ignore(src, files)
        else:
            ignored = set()
        for f in files:
            if (f not in ignored):
                copyDir(os.path.join(src, f), 
                                    os.path.join(dest, f), 
                                    ignore)
    else:
        shutil.copyfile(src, dest)


# make directory forcefully.
def makeDirs(destDir):
    if not os.path.exists(directory):
        os.makedirs(directory)

# Remove directory forcefully.
def removedir(dest):
    shutil.rmtree(dest, ignore_errors=True)

def changeDir(destDir):
    print ("Changing to Dir => " + destDir)
    os.chdir(os.path.join(destDir, ''))    

################################################################################
def removeFSObject(fsObjectPath):
    if os.path.isfile(fsObjectPath)  : os.remove(fsObjectPath)
    elif os.path.isdir(fsObjectPath) : shutil.rmtree(fsObjectPath)

def execCmd(cmd):
    retCode = subprocess.check_call(cmd, stderr=subprocess.STDOUT, shell=False)   # Must be True for windows only and Linux and Mac should be FALSE
    return retCode
    
############################################*####################################
# Doxygen Generator Script
################################################################################
def main(argv):
    # Identify current OS.
    isWindows=(platform.system().lower().find("windows") > -1)
    isLinux=(platform.system().lower().find("linux") > -1)
    isMac=(platform.system().lower().find("darwin") > -1)

    inputSourceFolder = '.'
    outputGenFolder = '.'
    print('')
    print ("--------------------------------EVOLVIX-----------------------------------------")
    print ("........................Executing Doxygen Generator.............................")
    print ("--------------------------------------------------------------------------------")
    try:
        opts, args = getopt.getopt(sys.argv[1:],"hio:v",["help", "ifile=", "ofile="])
    except getopt.GetoptError:
        print ("Generate_Doxygen.py --ifile <inputSourceFolder> --ofile <outputGenFolder>")
        sys.exit(2)
    for o, a in opts:
        if o == "-v":
            verbose = True
        elif o in ("-h", "--help"):
            print ("Usage   : python Generate_Doxygen.py --ifile <inputSourceFolder> --ofile <outputGenFolder>")
            print ("Example : python Generate_Doxygen.py --ifile '/home/ubuntu/boost/'  --ofile <outputGenFolder>")
            sys.exit()
        elif o in ("-i", "--ifile"):
            inputSourceFolder = a
        elif o in ("-o", "--ofile"):
            outputGenFolder = a
        else:
            sys.exit()
    
    
    scriptFolder = os.path.dirname(os.path.realpath(__file__))
    folderPath = os.path.join(scriptFolder, '')
    print ("Input Source code folder = ", inputSourceFolder)
    print ("Doxygen Gen. Output folder = ", outputGenFolder)
    print ("Current Script folder = ", scriptFolder)

    doxyFile = "DefaultDoxyFile.txt"
    tmpConfigFile = "tmpConfigFile.txt"

    inDirPath = "INPUT = " + inputSourceFolder
    outDirPath = "OUTPUT_DIRECTORY = " + outputGenFolder
    
    # TODO: Update this to platform independent executable name.
    #  doxygenPath   ==  path to executable (todo put in EHome)
    if (isWindows):
        doxygenPath = "doxygen.exe"
        cmdForFileContentCat = "type"
        cmdForFileCopy = "copy"
    else:
        doxygenPath = "/Users/LL/LLRepositories/Evolvix-Team-Member-Latest-Code/Evolvix-working---2015-Latest-Vaibhav-LibImport/Packages/External/doxygen/Doxygen.app/Contents/Resources/doxygen"      #  TODO fine a relative path with installer.... LL
        cmdForFileContentCat = "cat"
        cmdForFileCopy = "cp"
    
    # Lets create a temporary config file.
    cmd = ["cp", "DefaultDoxyFile.txt", tmpConfigFile]
    
    print( cmd )
    
    retCode = execCmd(cmd)
    
    with open(tmpConfigFile, "a") as doxygenTmpConfigFile:
        doxygenTmpConfigFile.write(inDirPath + "\n")
        doxygenTmpConfigFile.write(outDirPath + "\n")

    # cmd = [cmdForFileContentCat, tmpConfigFile, "|", doxygenPath, "-"]
    cmd = [doxygenPath, tmpConfigFile ]
    print( cmd )
    retCode = execCmd(cmd)          #  TODO get this to run to run doxzgen on the .... mac on the sourcode folder ifile to ofile


if __name__ == "__main__":
    main(sys.argv[1:])
