#!/usr/bin/env python

from __future__ import print_function
import sys
import argparse
import math
import os
import shutil
import fileinput
import platform
from glob import glob
from multiprocessing import Process

BIN_DIR = None
SRC_DIR = os.path.dirname(os.path.abspath(__file__))
RES_DIR = None

def main():
    args = parseArgs();

    global RES_DIR
    RES_DIR = os.path.abspath('{0}/../{1}'.format(SRC_DIR, args.model))
    if(not os.path.isdir(RES_DIR)):
        raise Exception('Could not find the folder for the model.')
    os.chdir(RES_DIR)

    cleanDir(args.model, args.c)
    runSampler(args.model, args.n, args.c)
    runEstimator(args.model)
    cleanDir(args.model, args.c)

def parseArgs():
    parser = argparse.ArgumentParser(description='Run ABC.')
    parser.add_argument('model', type=str, help='Name of the model.')
    parser.add_argument('-n', type=int, help='Number of simulations.', required=True)
    parser.add_argument('-c', type=int, help='Number of cores.', required=True)
    args = parser.parse_args()
    if args.n <= 0: raise Exception('Number of simulations must be greater than zero.')
    if args.c <= 0: raise Exception('Number of cores must be greater than zero.')
    return args

def runSampler(modelName, nSims, nCores):
    writeParFile(modelName)
    simsPerCore = getSimsPerCore(nSims, nCores)
    samplerFileName = writeSamplerFile(modelName, simsPerCore)
    procs = []
    
    files = os.listdir(RES_DIR)
    for i in range(0, nCores):
        os.mkdir(str(i))
        map(lambda f: shutil.copyfile(f, '{0}/{1}'.format(str(i), f)), files)
        p = Process(target = execSampler, args=(i, samplerFileName))
        procs.append(p)
        p.start()
    for p in procs:
        p.join()
        procs.remove(p)
        if p.exitcode:
            cleanupChildren(procs)
            raise Exception('Failed to run ABCsampler.')
    combineData(nCores)

def writeParFile(modelName):
    priorsFile = open('{0}/{1}Priors.est'.format(RES_DIR, modelName), 'r')
    priorsFile.readline()
    priorsFile.readline()

    parFile = open('{0}/{1}.par'.format(RES_DIR, modelName), 'w')
    for line in priorsFile:
        paramName = line.split('\t')[1]
        parFile.write('{0}: {0}\n'.format(paramName))

def getSimsPerCore(nSims, nCores):
    quo,rem = divmod(nSims, nCores)
    simsPerCore = int(math.ceil(float(nSims) / nCores))
    assert simsPerCore > 0
    print('Running {0} simulations on {1} cores.'.format(nSims, nCores))
    print('Simulations per core: {0}'.format(simsPerCore))
    return simsPerCore

def writeSamplerFile(modelName, simsPerCore):
    replacements = {}
    replacements['PRIORS_FILE'] = modelName + 'Priors.est'
    replacements['N_SIMS'] = str(simsPerCore)
    replacements['PARS_FILE'] = modelName + '.par'
    replacements['MODEL_NAME'] = modelName
    replacements['SRC_DIR'] = SRC_DIR 

    inputFilePath = '{0}/{1}Sampler.input'.format(RES_DIR, modelName)
    writeInputFile(SRC_DIR + '/samplerTemplate.input', inputFilePath, replacements)
    return os.path.basename(inputFilePath) 

def execSampler(taskID, samplerFileName):
    os.chdir(str(taskID))
    err = os.system('{0}/ABCsampler {1}'.format(SRC_DIR, samplerFileName))
    if err: sys.exit(1)
    sys.exit(0)

def cleanupChildren(procs):
    for p in procs:
        p.terminate()
        assert not p.is_alive()

def combineData(nCores):
    os.rename('./0/out.txt_sampling1.txt', './out.txt_sampling1.txt')
    f = open('./out.txt_sampling1.txt', 'a')
    for i in range(1, nCores):
        nextFile = open(str(i) + '/out.txt_sampling1.txt')
        nextFile.readline()
        print(''.join(nextFile.readlines()), file=f)

def runEstimator(modelName):
    estimatorFileName = writeEstimatorFile(modelName)

    err = os.system('{0}/ABCestimator {1}'.format(SRC_DIR, estimatorFileName))
    if err: raise Exception('Failed to run ABCestimator.')

    err = os.system('Rscript {0}/plotPosteriorsGLM.r {1}'.format(SRC_DIR, estimatorFileName))
    if err: raise Exception('Failed to plot the posteriors.')

def writeEstimatorFile(modelName):
    replacements = {'N_PARAMS' : ','.join(map(str, range(2, getNumParams(modelName)+2)))}
    inputFilePath = '{0}/{1}Estimator.input'.format(RES_DIR, modelName)
    writeInputFile(SRC_DIR + '/estimatorTemplate.input', inputFilePath, replacements)
    return os.path.basename(inputFilePath)

def getNumParams(modelName):
    f = open('{0}/{1}.par'.format(RES_DIR, modelName), 'r')
    numParams = 0
    while(f.readline()): numParams += 1
    return numParams

def writeInputFile(templateFilePath, inputFilePath, replacements):
    templateFile = open(templateFilePath, 'r')
    inputFile = open(inputFilePath, 'w')
    for line in templateFile:
        for text,replacement in replacements.items():
            line = line.replace(text, replacement)
        inputFile.write(line)

def cleanDir(modelName, nCores):
    map(shutil.rmtree, glob('[0-9]'))

main()
