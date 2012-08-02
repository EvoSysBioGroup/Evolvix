#Generates a library containing all of the SDM source code

cmake_minimum_required(VERSION 2.8)

set(RootDir "../../../../../..")

#file(MAKE_DIRECTORY "./test directory")

include_directories("${RootDir}/Source/Dependencies/Free/boost/boost_1_50_0/")
include_directories("${RootDir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include")

add_library(Sorting_Direct_Method STATIC Action.h Action.cpp Part.h Part.cpp Simulator.h Simulator.cpp Parsed_Model_Converter_SDM.h Parsed_Model_Converter_SDM.cpp)
