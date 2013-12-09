******************************************************************************************
Known issues and bugs
******************************************************************************************



Known issues
------------------------------------------------------------------------------------------

1.  The sequence of statements in the TimeSeries statement is fixed.
    You can omit statements, but not yet move them around. For now you will need to know
    the sequence for these conditional filters. 
    Like with all other Evolvix code, the best way to write this at the moment is to 
    use some example code that you can copy, paste and modify.
    
2.  Updating the "Most Recent Results" on Windows does work if Folder is open. 
    If you have the "Most Recent Results" folder open and then run a simulation
    then it will not be repopulated with the most recent results.
    The scripts that move/delete/replace the files are not given the permission to do so,
    as long as a high level Windows File Explorer view is open.
    
3.  Unintentional very large simulations.
    If you specify a model that produces unbounded amounts of some Part, then it is
    possible that the simulation will take a very long amount of time and produces a very
    large file. 
    This can happen, if you change a parameter in your model so that your model becomes
    a model with this behavior.
    While a proper solution for this is in the works (allow you to limit CPU-time etc), 
    we have integrated in this release 
    a maximal amount limit of 1e+20 for all Amounts in the deterministic Simulator (IDAS). 
    
4.  When simulations occur <1 second apart, data is overwritten
    Reason: the script that manages all files and moves them into the archive uses
    a timestamp with a 1 sec resolution. 
    A more systematic solution is in the works.

5.  Actions with a very large stoichiometry and large Part amounts break the simulation.
    Reason: the equation used to compute the instantaneous rates / propensities for such functions
    produces numbers that are too big for the current double precision floating point numbers.
    This is a hard problem to fix and we are looking into solutions. 
    In the mean time, consider breaking down the processes that are modeled by such large
    stoichiometries into several processes with smaller stoichiometries. 
    Maybe you can package many of the small parts into a "chunk" that bundles many of them
    together and scales this throughout the simulation appropriately.
    Maybe you can (slowly!) build up these parts as more elementary parts appear and
    thus avoid the need to have any action with a huge stoichiometry at any point in time. 

