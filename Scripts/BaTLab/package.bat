
mkdir Packages
cd repo\Build

..\..\cmake\bin\cpack.exe -v

move Evolvix_*.zip ..\..\Packages\
cd ..\..
BaTLab\7za.exe a -ttar results.tar Packages
BaTLab\7za.exe a -tgzip results.tar.gz results.tar

