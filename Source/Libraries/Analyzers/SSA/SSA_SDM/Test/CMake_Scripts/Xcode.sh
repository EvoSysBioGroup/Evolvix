#! /bin/sh

DIR_WHERE_OPENED="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

echo ""
echo "######################"
echo ""
echo "Building the Xcode project..."
echo ""
echo "######################"
echo ""

#navigates to the build directory
cd ${DIR_WHERE_OPENED}/../CMake_Output/Xcode/
rm -rf *
cmake ../../CMake_Scripts -G Xcode

echo ""
echo "######################"
echo ""
echo "The Xcode project is in .../Test/CMake_Output/Xcode.  If the project is not there, then check for errors in the CMake output located above."
echo ""
echo "######################"
echo ""

