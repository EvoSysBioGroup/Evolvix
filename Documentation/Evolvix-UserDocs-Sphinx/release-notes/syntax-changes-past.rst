******************************************************************************************
Changes from Past Syntax 
******************************************************************************************

The following changes to the syntax from past versions were made.
When we date a change as::

    (Evolvix <0.3.0)

we mean that all versions *before* Evolvix Release 0.3.0 have the old syntax
and all versions *including* Evolvix Release 0.3.0 and after have the new syntax.




Action Brackets    (Evolvix <0.3.0)
--------------------------------------------------------------------------------

Change from "{" and "}" to  "(" and ")" to prepare for consistency with a more
general upcoming syntax for Evolvix.

Example in Evolvix 0.3.0 and after:
    Action ( a + b --->  c )
    
Example in Evolvix 0.2.0 and before:
    Action { a + b --->  c } 



Brackets in General  (Evolvix <0.3.0)
--------------------------------------------------------------------------------

All other brackets were also changed from "{" and "}" to  "(" and ")" 
for the same reasons. While this was certainly good for some structures 
(eg. TimeSeries) it is unclear whether this change will remain for the 
Evolvix Quest Statement.

Watch this space to see. 
    
    
    
Action Arrow Length   (Evolvix <0.3.0)
--------------------------------------------------------------------------------

Change from minimally  "->" or "-[]->" to requiring 3 dashes minimal to help
distinguish it from other future syntax constructs. 

     
Example in Evolvix 0.3.0 and after:
    Action ( a + b ---[Rate=1]--->  c )
    
Example in Evolvix 0.2.0 and before:
    Action { a + b   -[Rate=1]->    c } 


    
Comments   (Evolvix <0.3.0)
--------------------------------------------------------------------------------


Change 

*   OneLineComments from "//" to "!L" 
*   MultiLineComments from "/!!" and "!!/" to "!--" and "--!" 
*   InfoBlocks are now also part of comments and introduced using !Info

to help make future syntax more consistent. 

Example in Evolvix 0.3.0 and after:

    !l One line out commented Action { a + b -[Rate=1]->  c } 
    !-- Multi line out comment --! 

    
Example in Evolvix 0.2.0 and before:

    // One line out commented Action { a + b -[Rate=1]->  c } 
    /!! Multi line out comment !!/







Units   (Evolvix <0.3.0)
--------------------------------------------------------------------------------

Denoting Units Changed from Example in Evolvix 0.3.0 and after.
Reason: Units are Type statements and Types will be consistently designated 
with ":" in future versions. 
    

Example in Evolvix 0.3.0 and after:

    :["YourUnit"]

    
Example in Evolvix 0.2.0 and before:

     ["YourUnit"]
    

    





TimeSeries (Evolvix <0.1.6)
------------------------------------------------------------------------------------------

Consolidation: Only use "Report" in TimeSeries

Before Release 0.1.6 of Evolvix, TimeSeries had a mix of "Report" and "Record" key-words
in the TimeSeries syntax. If you run old Evolvix code (before release 0.1.6) 
and you get syntax errors in TimeSeries make sure you change:
    
    "Record" ==> "Report"
    
The new syntax is easier to remember (more consistent). 


