
@ECHO OFF

    ECHO "This script on the Mac was developed further by Lion and the Windows version needs to catch up to 2017."


REM *******************************************************************************************************
REM *******************************************************************************************************
REM ***                             User Defined Variables Area                                         ***
REM *******************************************************************************************************
REM *******************************************************************************************************

REM *******************************************************************************************************
REM *** This is where user defined variables go. They can override the defaults below.                  ***
REM *******************************************************************************************************


REM Set the R application dir path here, *excluding* the .../Rscript.exe filename and without quotes.
REM For example: USER_DEFINED_RSCRIPT_PATH=C:\Program Files\R\R-3.0.1\bin\x64
SET USER_DEFINED_RSCRIPT_PATH=







REM *******************************************************************************************************
REM *******************************************************************************************************
REM ***                             END User Defined Variables Area                                     ***
REM *******************************************************************************************************
REM *******************************************************************************************************


REM *******************************************************************************************************
REM ***                                                                                                 ***
REM ***  Don't change anything below here unless you know what you're doing.                            ***
REM ***                                                                                                 ***
REM *******************************************************************************************************


REM Check for an input text Quest filename
IF [%1%]==[] ECHO No parameters passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF NOT EXIST %1% (
    ECHO Quest filename %1% passed to the Run_and_Plot.bat script invalid. File does not exist. Exiting.
    EXIT /b
)

REM Check for an input Protobuf Quest filename
IF [%2]==[] ECHO Not enough parameters passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF NOT EXIST %2%.epb (
    ECHO Processed Quest filename %2%.epb passed to the Run_and_Plot.bat script invalid. File does not exist. Exiting.
    EXIT /b
)

REM Check for what type of worker to run
IF [%3]==[] ECHO Not enough parameters passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF [%3]==[stochastic]    SET WORKER_EXECUTABLE=Worker_SSA_SDM.exe
IF [%3]==[deterministic] SET WORKER_EXECUTABLE=Worker_DAE_IDAS_Dense.exe
IF NOT DEFINED WORKER_EXECUTABLE ECHO Worker type not set correctly. "%3%" is not valid. Try "stochastic" or "deterministic". Exiting. && EXIT /b

REM Get's the path of the batch file, not the current working directory
SET COORD_ROOT_PATH=%~dp0..

REM Set the log file path so it can be written regardless of CWD
SET FIXED_LOG_PATH=%COORD_ROOT_PATH%\Run_and_Plot.log

REM Now we grab the date and time and format them for the file names
REM This is not portable, since date and time change based on location
REM As far as I can find, there is no portable date/time solution on Windows...
FOR /f %%a in ('wmic os get LocalDateTime ^| findstr ^[0-9]') do (set ts=%%a)
SET CURRENT_DATE_AND_TIME=%ts:~0,4%-%ts:~4,2%-%ts:~6,2%__%ts:~8,10%

ECHO Run_and_Plot.bat Log File. Timestamp: %ts%  > "%FIXED_LOG_PATH%"

REM Check for a user defined R path
IF DEFINED USER_DEFINED_RSCRIPT_PATH (
	IF EXIST "%USER_DEFINED_RSCRIPT_PATH%\Rscript.exe" (
		SET RSCRIPT_PATH=%USER_DEFINED_RSCRIPT_PATH%
		SET RSCRIPT_BIN=%RSCRIPT_PATH%\Rscript.exe
	) ELSE ECHO Unable to find the Rscript.exe file in %RSCRIPT_PATH%. Exiting. && EXIT /b
)


REM Look for the R install directory since it could be in several places
REM This can be done via the registry as well, which is a more complicated, but more robust way to do it.
REM HKEY_LOCAL_MACHINE\SOFTWARE\R-core\R64\{version}\InstallPath
IF NOT DEFINED RSCRIPT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files\R\R*^"') DO SET RSCRIPT_PATH=C:\Program Files\R\%%d
IF NOT DEFINED RSCRIPT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files ^(x86^)\R\R*^"') DO SET RSCRIPT_PATH=C:\Program Files (x86)\R\%%d
IF NOT DEFINED RSCRIPT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"C:\R\R*^"') DO SET RSCRIPT_PATH=C:\R\%%d
IF NOT DEFINED RSCRIPT_PATH FOR /F "delims=" %%d IN ('DIR /B ^"%COORD_ROOT_PATH%\..\..\..\..\..\..\R\b*^"') DO SET RSCRIPT_PATH=%COORD_ROOT_PATH%\..\..\..\..\..\..\R
IF NOT DEFINED RSCRIPT_PATH (
	ECHO. && ECHO. && ECHO.
	ECHO *** Unable to find the R directory. *** Exiting.
    ECHO Current path -> %CD%
	ECHO. && ECHO. && ECHO.
	EXIT /b
)

REM Now look for the actual Rscript.exe binary file.  Could be 32 or 64 bit.  Prefer 64 bit.
IF EXIST "%RSCRIPT_PATH%\bin\x64\Rscript.exe" (
	SET RSCRIPT_PATH=%RSCRIPT_PATH%\bin\x64
	SET RSCRIPT_BIN=%RSCRIPT_PATH%\bin\x64\Rscript.exe
) ELSE (
	IF EXIST "%RSCRIPT_PATH%\bin\Rscript.exe" (
		SET RSCRIPT_PATH=%RSCRIPT_PATH%\bin
		SET RSCRIPT_BIN=%RSCRIPT_PATH%\bin\Rscript.exe
	) ELSE (
		ECHO Unable to find the Rscript.exe file in %RSCRIPT_PATH%. Exiting. && EXIT /b
	)
)


SET MOST_RECENT_PATH=Results\Most_Recent
SET TEMP_RESULT_PATH=Results\Temporary
SET SAVE_RESULT_PATH=Results\Save

ECHO. && ECHO. && ECHO. && ECHO *****************

IF EXIST "%MOST_RECENT_PATH%" RD /S /Q "%MOST_RECENT_PATH%\"  >> "%FIXED_LOG_PATH%"

REM make most recent folders
MKDIR "%MOST_RECENT_PATH%\Raw_Time_Series"
MKDIR "%MOST_RECENT_PATH%\PDFs"
MKDIR "%MOST_RECENT_PATH%\Quest"

SET QUEST_TEXT_FILE_NAME=%1%
SET QUEST_EPB_FILE_NAME=%2%.epb
SET QUEST_EPB_DEBUG_FILE_NAME=%2%.debug.txt
ECHO. && ECHO Using epb file: %QUEST_EPB_FILE_NAME%.

MOVE "%QUEST_EPB_FILE_NAME%"  "%MOST_RECENT_PATH%\Quest\" >> "%FIXED_LOG_PATH%"
MOVE "%QUEST_EPB_DEBUG_FILE_NAME%"  "%MOST_RECENT_PATH%\Quest\" >> "%FIXED_LOG_PATH%"
COPY "%QUEST_TEXT_FILE_NAME%" "%MOST_RECENT_PATH%\Quest\" >> "%FIXED_LOG_PATH%"
COPY "%COORD_ROOT_PATH%\Quest.Plot.Configuration.R" "%MOST_RECENT_PATH%\Quest\" >> "%FIXED_LOG_PATH%"

REM Change directory so the Evolvix time series data output goes into the right spot
PUSHD "%MOST_RECENT_PATH%\Raw_Time_Series"

REM Run Evolvix on the input file
ECHO. && ECHO Running Evolvix Worker...

REM For using the worker in the standard development path
SET WORKER_RELATIVE_DEBUG_BUILD_PATH=%COORD_ROOT_PATH%\..\..\Workers\Debug
SET WORKER_RELATIVE_RELEASE_BUILD_PATH=%COORD_ROOT_PATH%\..\..\Workers\Release

REM For using the workers during testing
SET WORKER_RELATIVE_DEBUG_TEST_PATH=%COORD_ROOT_PATH%\..\..\..\Workers\Debug
SET WORKER_RELATIVE_RELEASE_TEST_PATH=%COORD_ROOT_PATH%\..\..\..\Workers\Release

REM For using the workers in a local dir, like for a user install
SET WORKER_LOCAL_PATH=%COORD_ROOT_PATH%\Workers

REM Test for the binary file in the two usual locations.  Prefer the local directory.
IF EXIST "%WORKER_LOCAL_PATH%\%WORKER_EXECUTABLE%" (
	SET WORKER_FULL_PATH=%WORKER_LOCAL_PATH%\%WORKER_EXECUTABLE%
) ELSE (
	IF EXIST "%WORKER_RELATIVE_DEBUG_BUILD_PATH%\%WORKER_EXECUTABLE%" (
		SET WORKER_FULL_PATH=%WORKER_RELATIVE_DEBUG_BUILD_PATH%\%WORKER_EXECUTABLE%
	) ELSE (
		IF EXIST "%WORKER_RELATIVE_RELEASE_BUILD_PATH%\%WORKER_EXECUTABLE%" (
			SET WORKER_FULL_PATH=%WORKER_RELATIVE_RELEASE_BUILD_PATH%\%WORKER_EXECUTABLE%
		) ELSE (
            IF EXIST "%WORKER_RELATIVE_DEBUG_TEST_PATH%\%WORKER_EXECUTABLE%" (
                SET WORKER_FULL_PATH=%WORKER_RELATIVE_DEBUG_TEST_PATH%\%WORKER_EXECUTABLE%
            ) ELSE (
                IF EXIST "%WORKER_RELATIVE_RELEASE_TEST_PATH%\%WORKER_EXECUTABLE%" (
                    SET WORKER_FULL_PATH=%WORKER_RELATIVE_RELEASE_TEST_PATH%\%WORKER_EXECUTABLE%
                ) ELSE (
                    ECHO. && ECHO. && ECHO.
                    ECHO *******************************************************************
                    ECHO *******************************************************************
                    ECHO *** Unable to find the %WORKER_EXECUTABLE% worker executable. ***
                    ECHO *******************************************************************
                    ECHO *******************************************************************
                    ECHO. && ECHO. && ECHO. && ECHO Exiting.
                    ECHO. && ECHO. && ECHO.
                    EXIT /b
                )
            )
		)
	)
)

ECHO Run Worker: "%WORKER_FULL_PATH%" ..\Quest\%QUEST_EPB_FILE_NAME:"=% >> "%FIXED_LOG_PATH%"
"%WORKER_FULL_PATH%" ..\Quest\%QUEST_EPB_FILE_NAME:"=%

ECHO. && ECHO Evolvix Worker completed running successfully.

REM Pop back to whatever dir we were in before changing for the worker
POPD

REM Now we grab the date and time and format them for the file names
REM This is not portable, since date and time change based on location
REM As far as I can find, there is no portable date/time solution on Windows...
FOR /f %%a in ('wmic os get LocalDateTime ^| findstr ^[0-9]') do (set ts=%%a)
SET CURRENT_DATE_AND_TIME=%ts:~0,4%-%ts:~4,2%-%ts:~6,2%__%ts:~8,10%

REM Run the R script to generate the PDFs
ECHO. && ECHO Running Rscript on data files.
ECHO Rscript Cmd: "%RSCRIPT_BIN%" "%COORD_ROOT_PATH%\Scripts\Plot_Time_Series_Data.R"  Results\Most_Recent\Raw_Time_Series Results\Most_Recent\PDFs  DATE_AND_TIME  >> "%FIXED_LOG_PATH%"
"%RSCRIPT_BIN%" "%COORD_ROOT_PATH%\Scripts\Plot_Time_Series_Data.R" "%MOST_RECENT_PATH%\Raw_Time_Series" "%MOST_RECENT_PATH%\Quest\Quest.Plot.Configuration.R" "%MOST_RECENT_PATH%\PDFs" "%CURRENT_DATE_AND_TIME%"  >> "%FIXED_LOG_PATH%"

ECHO. && ECHO R script has completed processing data successfully.

ECHO. && ECHO Performing cleanup on directories.
IF NOT EXIST "%TEMP_RESULT_PATH%" MKDIR "%TEMP_RESULT_PATH%" >> "%FIXED_LOG_PATH%"
IF NOT EXIST "%SAVE_RESULT_PATH%" MKDIR "%SAVE_RESULT_PATH%" >> "%FIXED_LOG_PATH%"

XCOPY "%MOST_RECENT_PATH%" "%TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%" /S /I /Q >> "%FIXED_LOG_PATH%"

START "Opening PDF" "%TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%\PDFs\TS_Overview.pdf"

COPY  "%FIXED_LOG_PATH%" "%MOST_RECENT_PATH%\" >> "%FIXED_LOG_PATH%"
MOVE  "%FIXED_LOG_PATH%" "%TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%\" >> "%FIXED_LOG_PATH%"

ECHO. && ECHO Running and plotting of %QUEST_EPB_FILE_NAME% completed.  Exiting. && ECHO. && ECHO.

EXIT /b








