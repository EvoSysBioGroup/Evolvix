

Evolvix-0.3.0 Mini-Syntax-Manual  
================================================================================ 

by Laurence Loewe, Jacob Goldfinger and Iratxo Flores-Lorca 
 | Laboratory of Genetics
 | Wisconsin Institute for Discovery
 | University of Wisconsin-Madison

This page briefly describes some of the key syntactic constructs of: 

 | Evolvix 0.3.0 beta     
 | Release date 2014-09-30

Some of the syntax given below will only work with this version. 
Evolvix backwards compatibility will 
start only with Evolvix Version 1, as we use semantic versioning 
(http://semver.org).

To enable a simpler and more regular grammar some of the syntax documented here
will be replaced in future versions of Evolvix. For more details, please see 
http://evolvix.org/ and these `notes on changes to be expected in the next 
releases of Evolvix 
<release-notes/syntax-changes-future.html#future-changes-after-evolvix-0-3-0>`_.

The rest of this document will give in a brief overview of various syntax 
constructs that are used to specify which model Evolvix 0.3.0 
should simulate and what 
data should be recorded during simulations.




Comments all start with ExclamationMarks: !
--------------------------------------------------------------------------------

The following symbols can be used for commenting in Evolvix::

    !L A one line comment
    !l Also a one line comment
    
    !--  A  !--  nestable  --!    multi-line comment that works --!
    
    
..
    !Info (  "Put a OneLineSummary of your Details here at the beginning"
        """ Here is a long list of "Details" that we plan to share..."""
        !L This is a comment inside of an InfoBlock, 
        !L which is a bigger and better organized comment
    )

Do not put any of these inside of a TimeSeries statement (else the parser will
complain). 

These symbols will change in the next release of Evolvix to improve consistency.



Evolvix Quest Question
--------------------------------------------------------------------------------


**OneLineSummary of Purpose**
 
Help document why we do what we do.



**Description**

Model quality stands and falls to a very large degree with the 
question that is being asked.
Thus Evolvix provides a prominent place where to document the 

    Question or
    Purpose or
    Motivation or
    Hypothesis
    
that defines what a Quest is all about. 
This must be present in every Quest.



    **Usage**
    
    A fully specified default expression looks like this::
    
        Evolvix Quest ( 
            InfoType: "OneLineSummary" "Details" AuthorLines  (
                InfoBlockList
            ) 
        )
    
    
    **Arguments**
    
    *InfoType*
        One of four possible InfoType that describe why a Quest is developed::
        
            Question  
            Purpose  
            Motivation  
            Hypothesis
            
    *OneLineSummary*
        A brief (1 Line!) summary that allows quick overviews over many Quests.
    
    *Details*
        An arbitrarily long string that describes what the Quests is about
        and maybe even starts to list intermediate results. 
    
    *AuthorLines*
        Document the involvement of various people::
        
            Reviewed by AuthorZ   on 2014-07-17 version v0r2c1  
            Modified by AuthorY   on 2014-03-63 version 2.3.4.3.5.4  
            Created by  AuthorX   on 2014-01-23 version v0r1c0  
    
    *InfoBlockList*
        A list of InfoBlocks with Type, Summary, Details and AuthorLines,
        as defined above. Can also include an InfoBlockList for arbitrary nesting. 
        
        
    **Details**
    
    The quotes for *OneLineSummary* and *Details* can be "Single Double Quotes"
    or """ Triple "Double Quotes" to allow for normal quoting in a longer Details text """.
    
    The OneLineSummary, well, should only be one line.
    
    The DetailsText and all AuthorLines are optional. DetailsText is 
    encapsulated by triple quotes (""") 
    and can be as long as you want. It can contain any combination 
    of characters except for 
    triple quotes, which by definition ends this.
    
    
    *AuthorName* must be a valid Identifier, meaning:
    - only letters A...Z,a...z, digits 0...9, and underscores "_"
    - must begin with a letter
    - can not be a keyword
    
    Dates must be given in YYYY-MM-DD format, to avoid the confusion from the 
    various existing permutations that are internationally in use. 
    
    Version info can be specified in various ways, including as UserIndex 
    ("2.3.4.3.5.4", see below).
    If Semantic Versioning is used, then the following format is recommended::
    
        v1r2c3 which stands for
        
        v = Version 1 ; A change here breaks the backwards compatibility 
                        of the meaning of what was used before.
        r = Release 2 ; A change here adds significant new features, 
                        but does not change existing meaning 
                        (i.e. the old code still works as intended = 
                        backwards compatibility is maintained)
        c = Change  3 ; Any small change that does not add any 
                        substantial new feature; 
        
        Bugfixes to bring the actual code in accord with the official specification  
        affect either v or c, depending on gravity.
    

    
    **Example**
    
    Code::
    
        Evolvix Quest ( 
            Question: "What do foxes and rabbits to after some time?" 
            """
            This is the completely optional DetailsText. 
            You can write whatever you want here, using any 7bit ASCII 
            characters you want, eg. *$*Q#$&*2434 () {}
            Use triple quotes to encapsulate the DetailsText, in 
            order to allow for including "Quotes".
            """
            !L AuthorLines
            Reviewed by AuthorZ   on 2014-07-17 version 45.234.2.1  
            Modified by AuthorY   on 2014-03-63 version v0r2c0  
            Created by  AuthorX   on 2014-01-23 version v0r1c0 
            
            (
                Hypothesis: """Oscillations do not overlap"""  
                            "  Details: how different will they be? " 
                Created by Researcher_NoSpaces  on 2014-07-17 version v0r2c0 
                Evidence: "Hare + Lynx exist"  """ Detailed records """
                Created by Researcher_2  on 2014-07-17 version v0r2c0 
                Unknown: "Their Dynamics"  """ Detailed questions """
                Created by Someone  on 2014-07-17 version v0r2c0 
            )
        )
    

Rules for Names  
--------------------------------------------------------------------------------

While we work to expand the options for how to name Parts, Actions and 
everything else in Evolvix, the parser in Evolvix 0.3.0 supports the following:

- Names MUST start with a letter from the English alphabet 'a...z' or 'A...Z'
- Digits '0...9' and underscores '_' are only allowed after the initial letter.
- No leading or trailing '_'
- No leading digits
- For now the total length of a Name must be more than one character (in Evolvix 0.3.0)

- Part and Actions can have the identical Names; they are recognized as different
  because they have different Types.
  
- Different Names for Parts currently automatically create different Parts.
  While convenient, this creates the danger of creating different 
  Parts by accident. We are working to implement facilities to reduce this problem.
  
- See below for UserIndexes, which provide an additional way of identification
  in text and in documentation (but not for use in functional code).
  
   

Rules for Numbers  
--------------------------------------------------------------------------------

Numbers in Evolvix can of the following Types:

    Float 
        "Floating point Numbers" allow the use of fractions and of an exponent 
        to specify for example:  1.2435 or 43352.3243  or 34.2e-24
        Please note that the dot '.' is used as decimal point and that
        a comma in Evolvix ',' is used to separate elements in a list. 
        
        Floats *must* start with a digit '0...9' and cannot omit a leading 0,
        so ".2" would lead to an error, if used instead of "0.2".

    Integer 
        are simple sequences of digits "0...9".
        
    UserIndex
        To number Actions, Parts and other Constructs in Evolvix
        in addition to giving them Names, they can be given a "UserIndex",
        which is a manually assigned (for now) number, which can start out
        as a running number that looks like an Integer. However,
        as the model code is modified, actions are split, removed, 
        introduced, etc, the running numbers can look increasingly "disordered".
        They can be renamed by the user at any time and are meant to 
        make it easy to talk about "Action 7.2" if the other Names are
        rather unwieldy. Format:
        
        - Integer                   (shortest possible)
        - Integer.Integer           (if an index needs to be inserted)
        - Integer.Integer.Integer   (for the next level of insertion)
        - Integer.Integer.Integer...(keep going for additional levels of insertion)
         
        Example of legal UserIndexes:
        
        4  ,   2.3    ,    2.4.3.3   .     7.45.234.1.5.245245.5.2
         
We are working on a system that allows more expressivity for numbers.


Units
--------------------------------------------------------------------------------

    
For any Model the Units of the Numbers provided matter very much.

Units are essentially statement about the Type of a Number and since 
Types will be indicated by a leading ':' in future version of Evolvix, 
Units are indicated by a leading colon as well.

Other than that Units are given in square brackets (as often done in some contexts).

Future version of Evolvix will allow for automated checks of Units to ensure
that the model is consistent. To be compatible with such a future expansion, 
we use "double quotes" to indicate any Unit that should not be checked 
automatically by Evolvix (to raise an error if inconsistent). Example use:

    :["years"] 

Note: Units work in most places where you would expect them; but have not been
checked for completeness yet. Also, a previous versions of Evolvix 
omitted the leading ':', which will become important to 
maintain backwards compatibility.   

If you have difficulties with Units, please let us know. 




Initial Amount
--------------------------------------------------------------------------------

**OneLineSummary of Purpose**

Set the Initial Amount for some named Part at the beginning of a Simulation.


**Usage**


A fully specified default expression looks like this::

    Initial Amount of *PartName* = Value



**Arguments**

*PartName* must be a valid Identifier, meaning:
- only letters A...Z,a...z, digits 0...9, and underscores "_"
- must begin with a letter
- can not be a keyword

*Value* 
    Any number >0, negative Part Amounts make no sense. 
    The stochastic simulator will add and subtract full numbers
    even if the Amount is not an integer number. 
    May be used to represent a constant Action Rate Model Parameter, 
    if Actions are set up accordingly (i.e. never change the parameter).
     
    
**Details**

This "sentence" as most in Evolvix is case-sensitive.

What is the logic behind this? Simple:

    "Capitalized words are Essential For the Parser",
    but lower-case words are just for reading convenience.
    For example in the quoted text, "words", "are", and "the" could be dropped,
    without any complaints by the Parser, such that
    "Capitalized Essential For Parser"
    would have exactly the same effect (but is less readable).


**Example**

Code::

    Initial Amount of Rabbits = 500




Simulate
--------------------------------------------------------------------------------


**OneLineSummary of Purpose**

Specify the simulation task.


**Usage**

A fully specified default expression looks like this::

    Simulate   *ApproachUsed*  until *Time*  :["Units"]



**Arguments**

*ApproachUsed* must be one of these:
	Deterministically
	Stochastically


*Time* 
    Any number >0; negative Times are not allowed as they crash the
    deterministic ODE solver. 
    
*Units*
    Optional specification of Units for the Time. 
    For documentation purposes, currently not enforced.
    
    
    
**Details**

This "sentence" as most in Evolvix is case-sensitive.


**Example**

Code::
 
    Simulate Stochastically     until 100
    Simulate Deterministically  until 100  






Action
--------------------------------------------------------------------------------


**OneLineSummary of Purpose**

Specify an Action by listing all the Parts that interact in this Action.


**Usage**

A fully specified default expression with text to be replaced by numbers
looks like this::

    Action UserIndex Name  (
    
          Stoichiometry PartName 
        + Stoichiometry PartName  
        + Stoichiometry PartName  
            ...
        ---[ Rate = RateValue ]--->
          Stoichiometry PartName
        + Stoichiometry PartName 
        + Stoichiometry PartName 
            ...
    )

where "..." stands for "more of the same". 



**Arguments**

optional *UserIndex* 
    is a number with many levels. Example: 1.4.23.64.23.
    
optional *Name* 
    identifies the Action and denotes what it does without having to list all reactants.
    *Name* must be a valid Identifier, meaning:
    - only letters A...Z,a...z, digits 0...9, and underscores "_"
    - must begin with a letter
    - can not be a keyword
    
optional *Stoichiometry* 
    default = 1 if not specified, denotes how many parts are reacting and get consumed
    or how many are produced.

*PartName* 
    must be specified to denote the identity of the Part that is linked to this Action. 
    *PartName* must be a valid Identifier, meaning:
    - only letters A...Z,a...z, digits 0...9, and underscores "_"
    - must begin with a letter
    - can not be a keyword

    
*RateValue*
    Any number >0, negative rates make no sense. 
    
    It can currently only accept a floating point number and not a parameter name. 
    While we work to changes this, here is a trick to effectively have 
    parameters in Evolvix 0.2.0:
    
        1. Set   Rate = 1    to essentially avoid its use. 
        2. Define the Initial Amount of 
        
                ParameterX = 2.3
           
           This can be a floating point number
           but must be positive (is true for Rates and Amounts in MassActionModels.) 
        3. Add ParameterX to both sides of an Action, transforming::
            
                Action (   Ax + Bx              ---[ Rate = 1 ]--->              Cx )
           
           into::
           
                Action (   Ax + Bx + ParameterX ---[ Rate = 1 ]---> ParameterX + Cx )
          
           which does not change ParameterX (subtract + add cancels out when 
           the Action Occurs), but since it is now a reactant that does not
           change its Amount, it is multiplied along with all other terms to 
           get the propensity. 
           
           The stochastic simulator will add and subtract full numbers
           even if the Amount is not an integer number. 
          
          
*PartName* must be a valid Identifier, meaning:
- only letters A...Z,a...z, digits 0...9, and underscores "_"
- must begin with a letter
- can not be a keyword

 
    
**Details**

Careful with typos: If misspelled (eg, Rabbit vs Rabbits) a Part will create 
what amounts to a new Part that is linked to this action, but otherwise irrelevant
for this system. 

The length of Arrows shall be 3 dashes or more (any length >=3 is allowed), so
they can be used as line separators. 

In Evolvix 0.2.0 all Actions and all Simulators strictly follow mass action kinetics.
It is not possible to specify other kinetics in this version of Evolvix. Future
versions will relax this restriction.

Currently Actions are not reversible.



**Example**

Code::

    Action (   Ax + Bx    ---[ Rate = 1 ]--->  Cx  )
           
    Action 23.5 MyExampleAction 
    (   
        A_Very_Long_Chemical_Name_Following_Some_Standard_Or_Encoding_Space
    +   B_Shorter_PartName
    +   C_PartName_Makes_Sure_This_ActionCertainlyDoesNotFitInALine +   
    
    ParameterX 
    ---------------[ Rate = 1 ]------------------------------------------> 
    ParameterX 
        
    +   D_Product 
    )





TimeSeries Overview  
--------------------------------------------------------------------------------


**OneLineSummary of Purpose**

Report all the amounts in time requested at the precision requested to maintain key
features of the time series, but without storing too much information. 
In other words: remove whatever we don't need. However, in difference to 
"Separately", this option reports all values if any single value gets reported,
so no value is ever left without its simultaneous peers.

**Usage**

The shortest possible phrase for reporting TimeSeries for the Parts P1, P2 is::

    TimeSeries   (  
            Report Separately     the Amount of Part    P1, P2
    ) 

The shortest possible phrase for reporting the data for a PhaseDiagram for the Parts P1, P2 is::

    TimeSeries   (  
            Report Simultaneously the Amount of Part    P1, P2
    ) 


A fully specified TimeSeries phrase looks like this::

    TimeSeries UserIndex Name (  
            Report Separately     the Amount of Part    ListOf_CommaSeparated_PartNames
    !L or:  Report Simultaneously the Amount of Part    ListOf_CommaSeparated_PartNames   
            From                                        StartTime           :["TimeUnit"] 
            Until                                       StopTime            :["TimeUnit"]
            Ignore values below                         ValueMin            :[“ValueUnit”]
            Ignore values above                         ValueMax            :[“ValueUnit”]
            Report whenever values change by            DifferenceMeasure   :[  DifferenceType ]  
            Report times when crossing values		    ListOf_CommaSeparated_Times
            Report values when crossing times 	        ListOf_CommaSeparated_Values
    ) 


Warning: Due to some parser problem the sequence of most of these statements cannot be changed, 
as discussed more below. We are planning extensions to the TimeSeries syntax, 
which is likely to change in the near future.



**Arguments**



*ListOf_CommaSeparated_PartNames* 
    -Names must be separated by comma
    -No comments allowed here or in any such list.
    -Names must contain only valid Evolvix Identifiers meaning:
    -only letters, digits, and underscore
    -can not begin with a digit or underscore
    -can not be a keyword 
    -these will be reported simultaneously,
    -to "Report Simultaneously" in older versions of Evolvix, 
     a list of pairs has to be given, one for each 
     phase diagram requested.
    -to "Report Separately" and in newer versions of Evolvix, all Part Names
     are just listed once: Example: Part_1, Part_2, Part_3 , Foxes, Rabbits 

*Time*, StartTime, StopTime, *ListOf_CommaSeparated_Times*
    Any time allowed, but ODE solvers only work with positive times. 
    StopTime must be larger than StartTime. Both default to the simulation start and stop time.
    The TimeUnit will specify more details about the meaning of the times.                 
    The List must contain only numbers, each separated by a comma and nothing else
    else Evolvix 0.3.0 would crash.
    The default for ListOf_CommaSeparated_Values is an empty list. 

            

*Value*, *ValueMin*, *ValueMax*, *ListOf_CommaSeparated_Values*
    Any number allowed, negative Part Amounts make no sense, but negative fluxes do.
    The ValueUnit will specify more details about the meaning of the Values                
    The List must contain only numbers, each separated by a comma and nothing else
    else Evolvix 0.3.0 would crash.
    ValueMin must be smaller than ValueMax, both default to +-1e100
    The default for ListOf_CommaSeparated_Values is an empty list. 


*DifferenceMeasure*, *DifferenceType*
    The DifferenceMeasure(s) provide a quantitative cutoff for
    the difference between current value and last recorded value.
    DifferenceMeasure must be >= 0 and defaults to 0.05.
    DifferenceType can be any of the known methods: 
    
    *    % Relative Difference  = see relative error definition.
        
    *    Absolute Difference  = same units as observed values. 
        
    *    Magnitudinal Difference  = decadic logarithm of ratio of differences (see Error of Magnitude in Loewe 2007, SWP&E)

    *    RelAbsMix Difference  = mixes relative and absolute differences (Weighted Root Mean Square, see SunDials manual)
        
    and defaults to Magnitudinal.
    
    You can use one of the following lines to specify both:
      
    *    Report whenever values change by    5 [% Relative Difference ]   
    *    Report whenever values change by  100 [  Absolute Difference ]  
    *    Report whenever values change by  0.05 [  Magnitudinal Difference ]  
    *    Report whenever values change by  0.1, 0.2 [  RelAbsMix Difference ]  

    
    
    
    

**Details**

The TimeSeries phrase is case-sensitive,  as many in Evolvix 0.3.0. 
Due to parser restrictions
you cannot add comments or change the order of the statements (see below).

The times for  “Report values when crossing times” must refer to times after or when the 
simulation starts. Specifying times after the simulation is scheduled to end
will not make a simulation run longer; it will only cause TimeSeries to report 
nothing for these times, as neither values nor times could be observed.

If the user specifies a TimeSeries Query, then she must specify what 
Parts she wants to observe in 
ListOf_CommaSeparated_PartNames. 
If the user does not specify one of the other inputs, 
Evolvix will use one of the default values 
in its place.

"Ignore values" may not work for deterministic simulations if 
the values are greater or equal to 1000.

**Example**

Code::

    
    TimeSeries 1   (
        Report Simultaneously the Amount of Part    Lynx, Hares
        From                                        5 
        Until                                       100	 
        Ignore values below                         200	
        Ignore values above                         10000 
        Report whenever values change by            100   [ Absolute Difference ]  
        Report times when crossing values           200, 9000, 683
        Report values when crossing times           5,22,25,27,30
    )
    
    TimeSeries 2   (  
        Report Simultaneously the Amount of Part        Hares 
        From                    0    :["years"] 
        Until                   100  :["years"]    
        Report whenever values change by 20 [% Relative Difference]   
    )
    
    
It is possible to report Flux::

    TimeSeries  (  
            Report Separately the Flux of Part           Lynx, Hares 
    ) 


 




TimeSeries of Amounts Separately 
--------------------------------------------------------------------------------

This way of recording TimeSeries saves most time and space but is also less convenient
for some tasks, especially those that assume that all TimeSeries have the 
same length. Here is how to Report these:


Code::
    
    TimeSeries UserIndex Name (  
        Report Separately the Amount of Part        ListOf_CommaSeparated_PartNames
        From                                        StartTime           :["TimeUnit"] 
        Until                                       StopTime            :["TimeUnit"]
        Ignore values below                         ValueMin            :[“ValueUnit”]
        Ignore values above                         ValueMax            :[“ValueUnit”]
        Report whenever values change by            100                 [ Absolute Difference ]  
        Report times when crossing values		    ListOf_CommaSeparated_Times
        Report values when crossing times 	        ListOf_CommaSeparated_Values
    ) 
    
See above for Argument explanations. 

"Separately" as an option is switched on by default if no other time series query is specified.

It is possible to report Flux::

    TimeSeries  (  
            Report Separately the Flux of Part           Lynx, Hares 
    ) 

    
    


TimeSeries Regular  
--------------------------------------------------------------------------------

The time series observations above are clever in that they guarantee that no
big changes will be missed (within the specified accuracy) and that
only the data necessary is reported and not more.

However sometimes value readings are needed at regular time intervals. 

This can be obtained with the following query:

Code::

     Report whenever times change by 20 :[ "years" ] !L interval length
         
It is still possible to add requests for additional times or the crossing of
special values:

Code::

    Report values when crossing times           10,90


**Example**

This simple example combines it all. 

Code::

     TimeSeries 3 (  
        Report Separately the Amount of Part Lynx  
        Report whenever times change by 2       :[ "min" ] !L this is by interval  
        Report values when crossing times           10,90
     )

It is not possible to set Lower or Upper value limits for this way of observing Timeseries. 


In this case no other filters are available and trying to use them will not work. 


Default Values for regular time steps 1/2000th of the simulation end time.



TimeSeries Parser Problems  
--------------------------------------------------------------------------------

**Bad Code Examples to help you Debug Evolvix 0.3.0 code**

Due to some deficiencies in the parser  

    1. you cannot swap the order of statement in a TimeSeries query and
    2. you cannot add comments inside of any list of Times, Values or 
       PartsNames that are accepted by TimeSeries
    

The following code will lead to a parser error and will 
not report what it should, or even crash. 
We plan to fix this in the next release.
Here is what you should NOT do:

Code::

     TimeSeries BAD_CODE_EXAMPLE  (  
        Report Separately the Amount of Part Lynx  
        Report values when crossing times           10,90
        Report whenever times change by 2 :[ "min" ] !L the order is wrong    
    )


     TimeSeries REALLY_BAD_CODE_EXAMPLE_WILL_CRASH_THE_PARSER (  
        Report Separately the Amount of Part Lynx       !L this comment is fatal
        Report values when crossing times      10,90    !L this comment is fatal
        !L This comment is fatal too, the new line does not help.
        !L Essentially, whenever the TimeSeries expects a list of Times, Values or PartsNames,
        !L you cannot add a comment without crashing the parser. 
     )
    