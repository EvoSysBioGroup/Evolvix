
@echo off

cmake\bin\ctest --version

if exist tasklist.nmi del tasklist.nmi

cd repo\Build

for /f "skip=1 tokens=2 delims=:" %%x in ('..\..\cmake\bin\ctest -N') do (
  for /f "tokens=* delims= " %%a in ("%%x") do (
    for /f "delims=0123456789 " %%i in ("%%a") do echo %%a >> ..\..\tasklist.nmi
  )
)
exit %ERRORLEVEL%

