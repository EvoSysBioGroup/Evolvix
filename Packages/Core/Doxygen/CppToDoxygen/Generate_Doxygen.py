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

############################################*####################################
# Doxygen Generator Script
################################################################################
def main(argv):
    inputSourceFolder = '.'
    outputGenFolder = './DoxygenOutput/'
    print('')
    print ("--------------------------------EVOLVIX-----------------------------------------")
    print ("........................Executing Doxygen Generator.............................")
    print ("--------------------------------------------------------------------------------")
    try:
        opts, args = getopt.getopt(argv,"hi:",["ifile="])
    except getopt.GetoptError:
        print ("Generate_Doxygen.py -i <inputSourceFolder> ")
        sys.exit(2)
    for opt, arg in opts:
        if opt == '-h':
            print ("Usage   : python Generate_Doxygen.py -i <inputSourceFolder> -o <outputGenFolder>")
            print ("Example : python Generate_Doxygen.py -i '/home/ubuntu/boost/'  -o <outputGenFolder>")
            sys.exit()
        elif opt in ("-i", "--ifile"):
            inputSourceFolder = arg
        elif opt in ("-o", "--ofile"):
            outputGenFolder = arg
        else:
            sys.exit()
    
    scriptFolder = os.path.dirname(os.path.realpath(__file__))
    folderPath = os.path.join(scriptFolder, '')
    print ("Input Source code folder = ", inputSourceFolder)
    print ("Doxygen Gen. Output folder = ", outputGenFolder)
    print ("Current Script folder = ", scriptFolder)

    doxygenPath = "C:\\Program Files\\doxygen\\bin\\doxygen.exe"
    doxyFile = "DefaultDoxyFile.txt"
    
    # cmd = ["type", doxyFile, "|", doxygenPath, "-"]
    # cmd = ["type", doxyFile, "&", "echo", "'OUTPUT_DIRECTORY=C:/output/'", "&", "echo", "'INPUT=C:/Evolvix/docs/Boost/boost_1_59_0/boost_1_59_0/boost/math'", "|", doxygenPath, "-"]
    cmd = ["type", doxyFile, "|", doxygenPath, "-"]
    retCode = subprocess.check_call(cmd, stderr=subprocess.STDOUT, shell=True)


if __name__ == "__main__":
    main(sys.argv[1:])
