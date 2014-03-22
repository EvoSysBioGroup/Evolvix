
cmake_minimum_required(VERSION 2.8.12)

project(hdf5_test)

SET(HDF5_EXTERNALLY_CONFIGURED 1)

set(CMAKE_CXX_FLAGS -std=c++11\ -stdlib=libc++\ -g)

add_subdirectory("/Volumes/MacData/ESBG/git/Evolvix/Source/Dependencies/Free/hdf5/hdf5-1.8.12" "hdf5")
