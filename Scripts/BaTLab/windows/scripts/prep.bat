
git.exe config --global user.name "Evolvix"
git.exe config --global user.email loewe@wisc.edu
if errorlevel 1 goto gitfailed

7za.exe x cmake-3.1.0-rc3-win32-x86.zip
move cmake-3.1.0-rc3-win32-x86 cmake

mkdir Evolvix-working\Build

cd Evolvix-working\Source\Dependencies\Free\boost\boost_1_56_0\

bootstrap.bat

