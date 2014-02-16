
REM @ECHO OFF

set Deps_Dir=..\Build\Dependencies
set Build_Dir=..\Build\Build
set Save_Dir=..\save_from_deletion
set Cmake_Dir=%Deps_Dir%\cmake

IF EXIST ..\Build (
	mkdir %Save_Dir%

	IF EXIST %Deps_Dir% (
	    IF EXIST %Cmake_Dir% ( rmdir /S /Q %Cmake_Dir% )
        move %Deps_Dir% %Save_Dir%\
    )
	IF EXIST %Build_Dir%  (move %Build_Dir% %Save_Dir%\ )

	rmdir /S /Q ..\Build
    PING 127.0.0.1 -n 3 -w 5000 >NUL

    mkdir ..\Build
    PING 127.0.0.1 -n 3 -w 5000 >NUL

    move %Save_Dir%\Dependencies ..\Build\
    move %Save_Dir%\Build ..\Build\
    PING 127.0.0.1 -n 3 -w 5000 >NUL

	rmdir /S /Q %Save_Dir%
    PING 127.0.0.1 -n 3 -w 5000 >NUL

)


Configure_Evolvix_Project_VS.bat

