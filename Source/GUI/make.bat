REM Lets make Node
PUSHD ..\..\Packages\node\0.10.32 > nul
ECHO "Building Node.js"
CALL vcbuild.bat nosign release
POPD

SET NODE_DIR=..\..\Packages\node\0.10.32

MD bin\win\node

MD build
XCOPY /s /e dist\win build

COPY %NODE_DIR%\Release\node.exe bin\win\node\node.exe

PUSHD build\data

MD quests
XCOPY /s /e ..\..\dist\quests quests

MD bin
XCOPY /s /e ..\..\bin bin

MD lib
XCOPY /s /e ..\..\lib lib

MD public
XCOPY /s /e ..\..\public public

MD routes
XCOPY /s /e ..\..\routes routes

MD views
XCOPY /s /e ..\..\views views

MD tmp

COPY ..\..\package.json package.json
COPY ..\..\app.js       app.js


bin\win\node\node.exe ..\..\%NODE_DIR%\deps\npm\cli.js install
bin\win\node\node.exe ..\..\%NODE_DIR%\deps\npm\cli.js install edge

POPD
