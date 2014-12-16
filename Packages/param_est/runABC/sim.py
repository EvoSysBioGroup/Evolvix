#!/usr/bin/env python

from __future__ import print_function
import pprint
import math
import os
import glob
import argparse

BIN_DIR = os.path.dirname(os.path.abspath(__file__))
QST_DIR = None

QUEST_NAME = None

def main():
    args = parseArgs()
    global QUEST_NAME
    QUEST_NAME = args.quest
    QST_DIR = '{0}/Quests/{1}'.format(os.path.abspath(BIN_DIR + '/..'), QUEST_NAME)

    paramsArg = getParamsArg()
    if os.path.isfile('Worker_SSA_SDM'):
        workerPath = './Worker_SSA_SDM'
    else:
        workerPath = BIN_DIR + '/Worker_SSA_SDM'
 
    os.system('{0} {1}Quest.epb {2} >> /dev/null'.format(workerPath, QUEST_NAME, paramsArg))

    obsData = getData([QUEST_NAME + 'Data.txt'])
    simData = getData(glob.glob('TS*.txt'))
    dist = getDist(obsData, simData)
    with open('summary_stats_temp.txt', 'w') as f:
        print('myDist\n%.10f\n' % dist, file=f)

def parseArgs():
    parser = argparse.ArgumentParser(description='Run a simulation.')
    parser.add_argument('quest', type=str, help='Name of the Quest.')
    return parser.parse_args()

def getParamsArg():
    paramsFile = open(QUEST_NAME + '-temp.par', 'r')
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
        if data['Time'] != newData['Time']:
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
    if a.keys() != b.keys():
        raise Exception('Keys must be equal when calculating the distance.')
    if a['Time'] != b['Time']:
        raise Exception('Times must be equal when calculating the distance.')
    for key in a:
        if key == 'Time': continue
        distances[key] = calculateL2Dist(a[key], b[key])
    dist = 0
    for key in distances:
        dist  += distances[key]
    return dist

def calculateL2Dist(x, y):
    if len(x) != len(y):
        raise Exception("L2 norm requires vectors of the same length")
    dist = 0
    for i in range(0, len(x)):
        dist += math.pow(x[i] - y[i], 2)
    return math.sqrt(dist)
    
main()
