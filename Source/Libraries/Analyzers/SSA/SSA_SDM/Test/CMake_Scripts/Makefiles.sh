#! /bin/sh

DIR_WHERE_OPENED="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

echo ""
echo "######################"
echo ""
echo "Building the makefiles..."
echo ""
echo "######################"
echo ""

#navigates to the build directory
cd ${DIR_WHERE_OPENED}/../CMake_Output/Makefiles/
rm -rf *
cmake ../../CMake_Scripts -G "Unix Makefiles"

echo ""
echo "######################"
echo ""
echo "The makefiles are in .../Test/CMake_Output/Makefiles.  If they are not there, then check for errors in the CMake output located above."
echo ""
echo "######################"
echo ""

