#Generates a library containing all of the SDM source code

cmake_minimum_required(VERSION 2.8)

set(RootDir "../../../../../..")

#include all the necessary headers
include_directories("${RootDir}/Source/Dependencies/Free/boost/boost_1_50_0/")
include_directories("${RootDir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include")
include_directories("${RootDir}/Source/Evolvix_Headers/SSA_SDM")
include_directories("${RootDir}/Source/Evolvix_Headers/Results_Generator_Base_Class")

#Glob the headers so we can add them to the SDM library and consequently the SDM IDE #project
file(GLOB SDM_Headers "${RootDir}/Source/Evolvix_Headers/SSA_SDM/*.h")
file(GLOB Results_Generator_Base_Class_Headers "${RootDir}/Source/Evolvix_Headers/Results_Generator_Base_Class/*.h")

#gathers all of SDM's .cpp files
file(GLOB SDM_CPP_FILES "./*.cpp")

#Generates the SDM library
add_library(Sorting_Direct_Method STATIC ${SDM_Headers} 
${Results_Generator_Base_Class_Headers} ${SDM_CPP_FILES})