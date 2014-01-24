
REM @ECHO OFF

set Deps_Dir=..\Build\Dependencies
set Save_Dir=%Deps_Dir%\save_from_deletion
set Cmake_Dir=%Deps_Dir%\cmake
set Boost_Dir=%Cmake_Dir%\boost

IF EXIST ..\Build (
	IF NOT EXIST %Save_Dir% (
		mkdir %Save_Dir%
		IF EXIST %Cmake_Dir% (
			IF EXIST %Boost_Dir% (
				set Moved_Boost=1
				move %Boost_Dir% %Save_Dir%\
			)

			rmdir /S /Q %Cmake_Dir%

			IF DEFINED Moved_Boost (
				IF NOT EXIST %Cmake_Dir% (mkdir %Cmake_Dir%)
				move %Save_Dir%\boost %Cmake_Dir%\
			)
		)
		rmdir %Save_Dir%
	)

	IF EXIST %Deps_Dir% (
		set Moved_Deps=1
		mkdir temp\Build
		move %Deps_Dir% temp\Build\
	)
	
	rmdir /S /Q ..\Build

	IF DEFINED Moved_Deps (
		move temp\Build ../
		rmdir temp
	)
)


Configure_Evolvix_Project.bat

