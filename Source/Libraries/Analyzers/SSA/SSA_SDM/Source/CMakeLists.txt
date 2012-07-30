#Generates a library containing all of the SDM source code

cmake_minimum_required(VERSION 2.8)

set(RootDir "../../../../../..")

#file(MAKE_DIRECTORY "./test directory")

include_directories("${RootDir}/Dependencies/boost/boost_1_50_0/")
include_directories("${RootDir}/Dependencies/muparser/muparser_v2_2_2/include")

add_library(Sorting_Direct_Method STATIC Action.cpp Action.h Part.cpp Part.h Simulator.cpp Simulator.h)
