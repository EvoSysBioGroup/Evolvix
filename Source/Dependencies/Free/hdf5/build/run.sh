

cmake -C ../hdf5-1.8.12/config/cmake/cacheinit.cmake -DCMAKE_INSTALL_PREFIX:PATH=/Volumes/MacData/ESBG/git/Evolvix/Source/Dependencies/Free/hdf5/install -DHDF5_INSTALL_LIB_DIR:PATH=lib/hdf5/Debug -DHDF5_INSTALL_INCLUDE_DIR:PATH=include/hdf5 ..

cmake --build . --config Debug
