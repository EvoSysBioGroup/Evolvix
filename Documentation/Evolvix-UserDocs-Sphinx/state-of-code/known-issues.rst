******************************************************************************************
Known issues and bugs
******************************************************************************************



Known issues
------------------------------------------------------------------------------------------

1.  The sequence of statements in the TimeSeries statement is fixed.
    You can omit statements, but not yet move them around. For now you will need to know
    the sequence for these conditional filters. 
    Like with all other evolvix code, the best way to write this at the moment is to 
    use some example code that you can copy, paste and modify.
    
2.  On Windows: If you have the "Most Recent Results" folder open and then run a simulation
    then it will not be repopulated with the most recent results.
    
3.  If you specify a model that produces unbounded amounts of some Part, then it is
    possible that the simulation will take a very long amount of time and produces a very
    large file. While a proper solution for this is in the works, we have integrated here
    a maximal amount limit of 1e+20 for all Amounts in the deterministic Simulator (IDAS). 
    
    