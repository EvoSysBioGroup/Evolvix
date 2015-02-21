
"C:\Program Files (x86)\Git\bin\git.exe" config --global user.name "Evolvix"
"C:\Program Files (x86)\Git\bin\git.exe" config --global user.email loewe@wisc.edu
if errorlevel 1 goto gitfailed

pushd BaTLab
7za.exe x cmake-3.1.3-win32-x86.zip
move cmake-3.1.3-win32-x86 ..\cmake

popd

mkdir repo\Build

cd repo\Source\Dependencies\Free\boost\boost_1_56_0\

bootstrap.bat

