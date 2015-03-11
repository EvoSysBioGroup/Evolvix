
@echo off

cd repo\Build\

if not "%_NMI_TASKNAME%" == "Evolvix_Tests" (
  echo Task: %_NMI_TASKNAME%
  ..\..\cmake\bin\ctest -VV -R %_NMI_TASKNAME%
)
exit %ERRORLEVEL%

