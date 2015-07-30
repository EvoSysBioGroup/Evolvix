
@echo off

cd repo\Build\

echo Task: %_NMI_TASKNAME%
..\..\cmake\bin\ctest -C Release -VV -R %_NMI_TASKNAME%

exit %ERRORLEVEL%

