******************************************************************************************
Troubleshooting
******************************************************************************************



Plotting issues
------------------------------------------------------------------------------------------

1.  R 3.1.0 version does not produce plots. 
    The update R 3.1.1 does work.
    
    Observation: You run a quest, it completes fine and the data is there,
    but the plots do not show up automatically and the PDFs don't open. 
    Instead the command line produces an error message about plot limits
    after some time. 
    
    Solution: Get the latest version of R. If that does not work, email us.
    




Parser issues
------------------------------------------------------------------------------------------


1.  TimeSeries Syntax problems.

    The sequence of statements in the TimeSeries statement is fixed.
    You can omit statements, but not yet move them around. For now you will need to know
    the sequence for these conditional filters. 
    Like with other Evolvix code, the best way to write this at the moment is to 
    use some example code that you can copy, paste and modify.
    
    The parser does not allow comments *inside* of any of the lists that
    TimeSeries accept (Part Names, values, times).
    A Quest will currently not compute if adding such comments (or out-commenting).


Simulation issues
------------------------------------------------------------------------------------------

    
1.  Unintentional very large simulations are limited to Amounts of 1e20.

    If you specify a model that produces unbounded Amounts of some Part, then it is
    possible that the simulation will take a very long amount of time and 
    may produce a very large file. 
    This can happen, if you change a parameter in your model so that your model becomes
    a model with this behavior.
    A proper solution for this is being developed (allowing you to limit CPU-time etc).
    Our current short-term fix is in this release to limit the
    maximal amount of a Part to 1e+20 for all Amounts in the deterministic 
    Simulator (SunDials IDAS). 

2.  Actions with a very large stoichiometry and large Part amounts break the simulation.

    Reason: the equation used to compute the instantaneous rates / propensities for such functions
    produces numbers that are too big for the current double precision floating point numbers.
    This is a hard problem to fix and we are looking into solutions. 
    
    In the mean time, consider breaking down the processes that are modeled by such large
    stoichiometries into several processes with smaller stoichiometries. 
    
    Maybe you can package many of the small parts into a "chunk" that bundles many of them
    together and scales this throughout the simulation appropriately.
    Maybe you can (slowly!) build up these parts as more elementary parts appear and
    thus avoid the need to have any action with a huge stoichiometry at any point in time. 



Workflow issues
------------------------------------------------------------------------------------------
    
1.  Updating the "Most Recent Results" on Windows does work if Folder is open. 

    If you have the "Most Recent Results" folder open and then run a simulation
    then it will not be repopulated with the most recent results.
    The scripts that move/delete/replace the files are not given the permission to do so,
    as long as a high level Windows File Explorer view is open.
    
2.  When simulations occur <1 second apart, data is overwritten.

    Reason: the script that manages all files and moves them into the archive uses
    a timestamp with a 1 sec resolution. 
    A more systematic solution is in the works.




When reporting problems
------------------------------------------------------------------------------------------

Please state clearly the specific problem, include the Quest file and
quote the following info that specifies which version of Evolvix is installed in this folder:

     | Evolvix 0.3.0    
     | Release date 2014-09-30

You can report any bugs, issues, problems, questions, ideas, and feature-requests to:

    http://evolvix.org/contact/general-feedback
    
    http://evolvix.org/contact/bug-report
