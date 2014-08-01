******************************************************************************************
Changes from Past Syntax 
******************************************************************************************

The following changes to the syntax from past versions were made.



TimeSeries 
------------------------------------------------------------------------------------------

Consolidation: Only use "Report" in TimeSeries

Before Release 0.1.6 of Evolvix, TimeSeries had a mix of "Report" and "Record" key-words
in the TimeSeries syntax. If you run old Evolvix code (before release 0.1.6) 
and you get syntax errors in TimeSeries make sure you change:
    
    "Record" ==> "Report"
    
The new syntax is easier to remember (more consistent). 


