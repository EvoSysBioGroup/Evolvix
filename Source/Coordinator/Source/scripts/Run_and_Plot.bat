
@ECHO OFF

REM Set the R application dir path here, *excluding* the .../Rscript.exe filename and without quotes.
REM For example: UDRP=C:\Program Files\R\R-3.0.1\bin\x64
SET USER_DEFINED_RSCRIPT_PATH=

REM Set the PDF viewer of your choice here.  Will work with most recent versions of Adobe Acrobat Reader or Pro
REM Anything else, and you are on your own with regard to command line settings and integration with this script.
SET USER_DEFINED_PDFVIEWER_PATH=

REM Check for an input text Quest filename
IF [%1%]==[] ECHO No parameters passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF NOT EXIST %1% (
    ECHO Quest filename %1% passed to the Run_and_Plot.bat script invalid. File does not exist. Exiting.
    EXIT /b
)

REM Check for an input Protobuf Quest filename
IF [%2]==[] ECHO Not enough parameters passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF NOT EXIST %2% (
    ECHO Processed Quest filename %2 passed to the Run_and_Plot.bat script invalid. File does not exist. Exiting.
    EXIT /b
)

REM Check for what type of worker to run
IF [%3]==[] ECHO Not enough parameters passed to the Run_and_Plot.bat script. Exiting. && EXIT /b
IF [%3]==[stochastic]    SET WORKER_EXECUTABLE=Worker_SSA_SDM.exe
IF [%3]==[deterministic] SET WORKER_EXECUTABLE=Worker_DAE_IDAS_Dense.exe
IF NOT DEFINED WORKER_EXECUTABLE ECHO Worker type not set correctly. "%3%" is not valid. Try "stochastic" or "deterministic". Exiting. && EXIT /b


REM Now we grab the date and time and format them for the file names
REM This is not portable, since date and time change based on location
REM As far as I can find, there is no portable date/time solution on Windows...
FOR /f %%a in ('wmic os get LocalDateTime ^| findstr ^[0-9]') do (set ts=%%a)
SET CURRENT_DATE_AND_TIME=%ts:~0,4%-%ts:~4,2%-%ts:~6,2%__%ts:~8,10%

ECHO Run_and_Plot.bat Log File. Timestamp: %ts%  > Run_and_Plot.log

REM Check for a user defined R path
IF DEFINED USER_DEFINED_RSCRIPT_PATH (
	IF EXIST %USER_DEFINED_RSCRIPT_PATH%\Rscript.exe (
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
IF NOT DEFINED RSCRIPT_PATH (
	ECHO. && ECHO. && ECHO.
	ECHO *** Unable to find the R directory. *** Exiting.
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

REM Get's the path of the batch file, not the current working directory
SET COORD_ROOT_PATH=%~dp0..

REM For using the worker in the standard development path
SET WORKER_PATH=%COORD_ROOT_PATH%\..\..\Workers\Debug

REM For using the workers in a local dir, like for a user install
REM SET WORKER_PATH=%COORD_ROOT_PATH%\Workers

SET MOST_RECENT_PATH=Results\Most_Recent
SET TEMP_RESULT_PATH=Results\Temporary
SET SAVE_RESULT_PATH=Results\Save

ECHO. && ECHO. && ECHO. && ECHO *****************

IF EXIST "%MOST_RECENT_PATH%" RD /S /Q "%MOST_RECENT_PATH%\"  >> Run_and_Plot.log

REM make most recent folders
MKDIR "%MOST_RECENT_PATH%\Raw_Time_Series"
MKDIR "%MOST_RECENT_PATH%\PDFs"
MKDIR "%MOST_RECENT_PATH%\Quest"

SET QUEST_TEXT_FILE_NAME=%1%
SET QUEST_EPB_FILE_NAME=%2%
ECHO. && ECHO Using epb file: %QUEST_EPB_FILE_NAME%.

MOVE %QUEST_EPB_FILE_NAME%  "%MOST_RECENT_PATH%\Quest\" >> Run_and_Plot.log
COPY %QUEST_TEXT_FILE_NAME% "%MOST_RECENT_PATH%\Quest\" >> Run_and_Plot.log

REM Change directory so the Evolvix time series data output goes into the right spot
PUSHD "%MOST_RECENT_PATH%\Raw_Time_Series"

REM Run Evolvix on the input file
ECHO. && ECHO Running Evolvix Worker...

REM Run the worker
ECHO Run Worker: "%WORKER_PATH%\%WORKER_EXECUTABLE%" ..\Quest\%QUEST_EPB_FILE_NAME:"=% >> Run_and_Plot.log
"%WORKER_PATH%\%WORKER_EXECUTABLE%" ..\Quest\%QUEST_EPB_FILE_NAME:"=%

ECHO. && ECHO Evolvix Worker completed running successfully.

REM Pop back to whatever dir we were in before changing for the worker
POPD

REM Run the R script to generate the PDFs
ECHO. && ECHO Running Rscript on data files.
ECHO Rscript Cmd: "%RSCRIPT_BIN%" "%COORD_ROOT_PATH%\Scripts\Plot_Time_Series_Data.R"  Results\Most_Recent\Raw_Time_Series Results\Most_Recent\PDFs >> Run_and_Plot.log
"%RSCRIPT_BIN%" "%COORD_ROOT_PATH%\Scripts\Plot_Time_Series_Data.R"  Results\Most_Recent\Raw_Time_Series Results\Most_Recent\PDFs  >> Run_and_Plot.log

ECHO. && ECHO R script has completed processing data successfully.

ECHO. && ECHO Performing cleanup on directories.
IF NOT EXIST "%TEMP_RESULT_PATH%" MKDIR "%TEMP_RESULT_PATH%" >> Run_and_Plot.log
IF NOT EXIST "%SAVE_RESULT_PATH%" MKDIR "%SAVE_RESULT_PATH%" >> Run_and_Plot.log

REM Now we grab the date and time and format them for the file names
REM This is not portable, since date and time change based on location
REM As far as I can find, there is no portable date/time solution on Windows...
FOR /f %%a in ('wmic os get LocalDateTime ^| findstr ^[0-9]') do (set ts=%%a)
SET CURRENT_DATE_AND_TIME=%ts:~0,4%-%ts:~4,2%-%ts:~6,2%__%ts:~8,10%

XCOPY "%MOST_RECENT_PATH%" "%TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%" /S /I /Q >> Run_and_Plot.log

IF DEFINED "%USER_DEFINED_PDFVIEWER_PATH%" (
	REM If you set USER_DEFINED_PDFVIEWER_PATH, then you are on your own with regard to setting flags or modifying this line as necessary
	IF EXIST "%USER_DEFINED_PDFVIEWER_PATH%"  "%USER_DEFINED_PDFVIEWER_PATH%" "%MOST_RECENT_PATH%\PDFs\TS_Overview.pdf"
	ELSE (
		ECHO. && ECHO. && ECHO.
		ECHO *** Unable to find user defined PDF viewer: "%USER_DEFINED_PDFVIEWER_PATH%". *** Exiting.
		ECHO. && ECHO. && ECHO.
		EXIT /b
	)
) ELSE (
	ECHO. && ECHO Looking for a PDF viewer.

	REM Look for the Acrobat.exe or AcroRD32.exe executables to open the summary pdf
	REM This could also be done via the registry
	REM HKLM\Software\Microsoft\Windows\CurrentVersion\App Paths\Acrobat.EXE\Path

	IF EXIST "C:\Program Files\Adobe\Acrobat*" FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files\Adobe\Acrobat*^"') DO SET ACROBAT_PATH="C:\Program Files\Adobe\%%d\Acrobat\Acrobat.exe"

	IF NOT DEFINED ACROBAT_PATH (
		IF EXIST "C:\Program Files (x86)\Adobe\Acrobat*" FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files ^(x86^)\Adobe\Acrobat*^"') DO SET ACROBAT_PATH="C:\Program Files (x86)\Adobe\%%d\Acrobat\Acrobat.exe"
	)

	IF NOT DEFINED ACROBAT_PATH (
		IF EXIST "C:\Program Files (x86)\Adobe\Reader*" FOR /F "delims=" %%d IN ('DIR /B ^"C:\Program Files ^(x86^)\Adobe\Reader*^"') DO SET ACROBAT_PATH="C:\Program Files (x86)\Adobe\%%d\Reader\AcroRD32.exe"
	)

	IF NOT DEFINED ACROBAT_PATH (
		ECHO. && ECHO. && ECHO.
		ECHO *** Unable to find the Adobe Acrobat or Reader directories ***.
		ECHO. && ECHO You can find the final PDFs here:
		ECHO "%MOST_RECENT_PATH%\PDFs\"
		ECHO. && ECHO. && ECHO.
	) ELSE (
		ECHO. && ECHO PDF viewer found.
		
		REM http://partners.adobe.com/public/developer/en/acrobat/PDFOpenParameters.pdf
		%ACROBAT_PATH% "%TEMP_RESULT_PATH%\eData_%CURRENT_DATE_AND_TIME%\PDFs\TS_Overview.pdf"
	)
)

ECHO. && ECHO Running and plotting of %QUEST_EPB_FILE_NAME% is complete. && ECHO. && ECHO.

EXIT /b








