
How to use CMake and CPack for the various use cases:

For main project end product:

1) Create Project files for IDEs
- required before each code review, better before each commit, 
- if not the CMake produced project files will be incomplete.
- Super quick turnaround is maybe not needed: Add temporary
  files in IDE project for convenience and then add to CMakeLists later.

2) Production of Installers with Release files. 
- No need to produce Debug files
- No need to produce IDE project files for installers.

For each independent test executable for the main project:

3) Create Project files for IDEs
- required before each code review, better before each commit, 
- if not the CMake produced project files will be incomplete.
- Super quick turnaround is maybe not needed: Add temporary
  files in IDE project for convenience and then add to CMakeLists later.

4) Produce all test binaries and run them …
 ??? Production of Installers with Release files. 
- No need to produce Debug files
- No need to produce IDE project files for installers.


