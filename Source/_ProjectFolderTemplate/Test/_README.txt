
Decision: If the developer needs more structure in test (e.g. source folders, run directories etc, ) then do that. If not, then just have a few files without folder.


_Any code or datasets required to build and run the test environment go here or in sources

_Commit all input and output files along with test code for the final tests in the last commit before code review

___ The final test results file is named XXXXXXXXXX and always in the top level test folder.




 commit all input and output files + code of the final tests, at time of final pre-review commit

 test binaries will be built as part of the one big CMake script in folder above

Binaries will be stored in the test folder. !!!!!!!!!! 

Binaries should not be committed unless you have a good reason to do this. 


 TestSummary.txt = and other txt files will be committed to repository


 this is where the test binaries are built and run and the highest level test output file is produced = TestSummary

