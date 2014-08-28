#!/usr/bin/env python

from __future__ import print_function
import argparse
import pprint
import os
import glob
import numpy as np

SRC_DIR = os.path.dirname(os.path.abspath(__file__))
MODEL_NAME = None

def main():
    args = parseArgs()
    global MODEL_NAME
    MODEL_NAME = args.model

    paramsArg = getParamsArg()
    os.system(SRC_DIR + '/Worker_SSA_SDM {0}Quest.epb {1} >> /dev/null'.format(MODEL_NAME, paramsArg))

    obsData = getData([MODEL_NAME + 'Data.txt'])
    simData = getData(glob.glob('TS*.txt'))
    dist = getDist(obsData, simData)
    with open('summary_stats_temp.txt', 'w') as f:
        print('myDist\n%.10f\n' % dist, file=f)

def parseArgs():
    parser = argparse.ArgumentParser(description='Run a simulation.')
    parser.add_argument('model', type=str, help='Name of the model.') 
    return parser.parse_args()

def getParamsArg():
    paramsFile = open(MODEL_NAME + '-temp.par', 'r')
    params = []
    for line in paramsFile:
        fields = [x.strip() for x in  line.split(':')]
        params.append('{0}Part={1}'.format(fields[0], fields[1]))
    return '--Change_Model ' + ' '.join(params) 

def getData(filePaths):
    files = map(lambda x: open(x, 'r'), filePaths)
    data = {}
    for f in files:
        fileData = {}
        headers = f.readline().split()
        for header in headers:
            fileData[header] = []
        for line in f:
            for i in range(0, len(headers)):
                fileData[headers[i]].append(float(line.split()[i]))
        mergeData(data, fileData)
    return data;

def mergeData(data, newData):
    if 'Time' in data:
        if(data['Time'] != newData['Time']):
            raise Exception('Times do not match while merging data.')   
    else:
        data['Time'] = newData['Time']

    for key in newData:
        if key == 'Time': continue
        if key in data:
            raise Exception('Cannot overwrite amounts while merging data.')
        data[key] = newData[key]

def getDist(a, b):
    distances = {}
    if(a.keys() != b.keys()):
        raise Exception('Keys must be equal when calculating the distance.')
    if(a['Time'] != b['Time']):
        raise Exception('Times must be equal when calculating the distance.')
    for key in a:
        if key == 'Time': continue
        distances[key] = np.linalg.norm(np.array(a[key]) - np.array(b[key]))
    dist = 0
    for key in distances:
        dist  += distances[key]
    return dist
    
main()
