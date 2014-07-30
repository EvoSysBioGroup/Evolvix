set -e
gmock_dir="./dependencies/gmock-1.7.0"
gmock_include=${gmock_dir}/include/gmock/gmock.h
gtest_include=${gmock_dir}/gtest/include/gtest/gtest.h 
proto_buf=./build/bin/protobuf/ProtoDict.pb.h
ctags -R --c++-kinds=+p --fields=+liaS --extra=+q ${protobuf} ${gmock_include} ${gtest_include} ./include/mlmc/*.hpp
