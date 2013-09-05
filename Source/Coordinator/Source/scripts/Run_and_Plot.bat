
@ECHO OFF

REM Check for an input filename
IF [%1]==[] ECHO No filename passed to the Run_and_Plot.bat script. Exiting. && EXIT /b

REM Check for what type of worker to run
IF [%2]==[] ECHO No worker type passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF [%2]==[stochastic]    SET WORKER_EXECUTABLE=Worker_SSA_SDM.exe
IF [%2]==[deterministic] SET WORKER_EXECUTABLE=Worker_DAE_IDAS_Dense.exe
IF NOT DEFINED WORKER_EXECUTABLE ECHO Worker type not set correctly. "%2%" is not valid. Try "stochastic" or "deterministic". Exiting. && EXIT /b

REM Look for the Rscript.exe executable since it could be in several places
REM This can be done via the registry as well, which is a more complicated, but more robust way to do it.
REM HKEY_LOCAL_MACHINE\SOFTWARE\R-core\R64\{version}\InstallPath
FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files\R\R*^"') DO SET RSCRIPT_PATH="C:\Program Files\R\%%d\bin\Rscript.exe"
IF NOT DEFINED RSCRIPT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files ^(x86^)\R\R*^"') DO SET RSCRIPT_PATH="C:\Program Files (x86)\R\%%d\bin\Rscript.exe"
IF NOT DEFINED RSCRIPT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"C:\R\R*^"') DO SET RSCRIPT_PATH="C:\R\%%d\bin\Rscript.exe"
IF NOT DEFINED RSCRIPT_PATH ECHO Unable to find the R directory. Exiting. && EXIT /b


REM Get's the path of the batch file, not the current working directory
SET COORD_ROOT_PATH=%~dp0..

REM For using the worker in the standard development path
REM SET WORKER_PATH=%COORD_ROOT_PATH%\..\..\Workers\Debug

REM For using the workers in a local dir, like for a user install
SET WORKER_PATH=%COORD_ROOT_PATH%\Workers

SET MOST_RECENT_PATH=%COORD_ROOT_PATH%\Results\Most_Recent
SET TEMP_RESULT_PATH=%COORD_ROOT_PATH%\Results\Temporary
SET SAVE_RESULT_PATH=%COORD_ROOT_PATH%\Results\Save

ECHO. && ECHO. && ECHO. && ECHO *****************

RD /S /Q "%COORD_ROOT_PATH%/Results/Most_Recent/"

ECHO %MOST_RECENT_PATH%\Raw_Time_Series
REM make most recent folders
MKDIR "%MOST_RECENT_PATH%\Raw_Time_Series"
MKDIR "%MOST_RECENT_PATH%\PDFs"
MKDIR "%MOST_RECENT_PATH%\Quest"

SET QUEST_FILE_NAME=%1%
ECHO "Using %QUEST_FILE_NAME% as the root input filename."

FOR %%f IN (%QUEST_FILE_NAME%*.epb) DO SET QUEST_PROTO_FILE=%%f
MOVE "%QUEST_PROTO_FILE%" "%MOST_RECENT_PATH%\Quest\"
COPY %QUEST_FILE_NAME%.txt "%MOST_RECENT_PATH%\Quest\"

REM Change directory so the Evolvix time series data output goes into the right spot
PUSHD "%MOST_RECENT_PATH%\Raw_Time_Series"

REM Run Evolvix on the input file
ECHO "Running Evolvix..."

REM Run the worker
"%WORKER_PATH%\%WORKER_EXECUTABLE%" ..\Quest\%QUEST_PROTO_FILE%

REM Pop back to whatever dir we were in before changing for the worker
POPD

REM Run the R script to generate the PDFs
ECHO. && ECHO "Running Rscript..."
%RSCRIPT_PATH% "%COORD_ROOT_PATH%/Scripts/TS_RScript.R" "%COORD_ROOT_PATH%/Results"

MKDIR "%TEMP_RESULT_PATH%"
MKDIR %SAVE_RESULT_PATH%

REM Now we grab the date and time and format them for the file names
REM This is not portable, since date and time change based on location
REM As far as I can find, there is no portable date/time solution on Windows...
FOR /f %%a in ('wmic os get LocalDateTime ^| findstr ^[0-9]') do (set ts=%%a)
SET CURRENT_DATE_AND_TIME=%ts:~0,4%-%ts:~4,2%-%ts:~6,2%__%ts:~8,10%

ECHO COPY %MOST_RECENT_PATH% %TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%
XCOPY "%MOST_RECENT_PATH%" "%TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%" /S /I /Q

REM Look for the Acrobat.exe executable to open the summary pdf
REM This could also be done via the registry
REM HKLM\Software\Microsoft\Windows\CurrentVersion\App Paths\Acrobat.EXE\Path
FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files\Adobe\Acrobat*^"') DO SET ACROBAT_PATH="C:\Program Files\Adobe\%%d\Acrobat\Acrobat.exe"
IF NOT DEFINED ACROBAT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files ^(x86^)\Adobe\Acrobat*^"') DO SET ACROBAT_PATH="C:\Program Files (x86)\Adobe\%%d\Acrobat\Acrobat.exe"
IF NOT DEFINED ACROBAT_PATH ECHO Unable to find the R directory. Exiting. && EXIT /b

REM http://partners.adobe.com/public/developer/en/acrobat/PDFOpenParameters.pdf
%ACROBAT_PATH% "%COORD_ROOT_PATH%\Results\Most_Recent\PDFs\TSC_Overview.pdf"

EXIT /b








