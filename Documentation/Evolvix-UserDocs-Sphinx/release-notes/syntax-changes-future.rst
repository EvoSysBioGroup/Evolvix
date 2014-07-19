********************************************************************************
Future Changes in Syntax
********************************************************************************

The following changes to the syntax will be made in future releases.
These are not backwards compatible and will therefore require changes to
any Evolvix code that uses these features. 

The Evolvix long-term stability and backwards compatibility guarantee will start
with Version 1.0 and before then any changes are possible, although we try to 
minimize any actual changes we require.

The list below is an advance notice for your information.



Future Changes After Evolvix 0.2.0 
********************************************************************************



Action Brackets
--------------------------------------------------------------------------------

Change from "{" and "}" to  "(" and ")" to prepare for consistency with a more
general upcoming syntax for Evolvix.

Example up to Evolvix 0.2.0:
    Action { a + b --->  c } 

Example upcoming Syntax:
    Action ( a + b --->  c )
    
    
    
Action Arrow Length
--------------------------------------------------------------------------------

Change from minimally  "->" or "-[]->" to requiring 3 dashes minimal to help
distinguish it from other future syntax constructs. 

     
Example up to Evolvix 0.2.0:
    Action { a + b -[Rate=1]->  c } 

Example upcoming Syntax:
    Action ( a + b ---[Rate=1]--->  c )
    

    
Comments
--------------------------------------------------------------------------------

Change 

*   OneLineComments from "//" to "!L" 
*   MultiLineComments from "/!!" and "!!/" to "!++" and "++!" 

to help make future syntax more consistent. 

    
Timeseries
--------------------------------------------------------------------------------

To simplify the syntax of the TimeSeries command and make it more powerful there
are some changes we will implement.

     