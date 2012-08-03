#Generates a library containing all of the SDM source code

cmake_minimum_required(VERSION 2.8)

set(RootDir "../../../../../..")

include_directories("${RootDir}/Source/Dependencies/Free/boost/boost_1_50_0/")

include_directories("${RootDir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include")

include_directories("${RootDir}/Source/Evolvix_Headers/SSA_SDM")

file(GLOB SDM_Headers "${RootDir}/Source/Evolvix_Headers/SSA_SDM/*.h")

message(" asdasdasdasdasda ${SDM_Headers}")

add_library(Sorting_Direct_Method STATIC ${SDM_Headers} Action.cpp Part.cpp Simulator.cpp Parsed_Model_Converter.cpp)