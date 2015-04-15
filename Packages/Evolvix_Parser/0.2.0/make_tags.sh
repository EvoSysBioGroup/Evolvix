set -e
evolvix_root="../../.."
packages=${evolvix_root}/Packages
gmock=${evolvix_root}/Source/Dependencies/Free/google/gmock-1.7.0
gmock_header=${gmock}/include/gmock/gmock.h
gtest_header=${gmock}/gtest/include/gtest/gtest.h 
antlr_headers=${packages}/ANTLR/3.4/include/*.hpp
ctags -R --c++-kinds=+p --fields=+liaS --extra=+q ./include/*.hpp ./generated/*.hpp $antlr_headers $gmock_header $gtest_header
