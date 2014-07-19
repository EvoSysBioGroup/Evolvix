

Evolvix 0.2.0 Mini-Syntax-Manual  
================================================================================ 

by Laurence Loewe, Iratxo Flores-Lorca and Jacob Goldfinger
 | Laboratory of Genetics
 | Wisconsin Institute for Discovery
 | University of Wisconsin-Madison

This page briefly describes some of the key syntactic constructs of: 

 | Evolvix 0.2.0    
 | Release date 2014-07-18

Some of the constructs given below will only work with this version. 
Evolvix Backwards Compatibility will 
start only with Evolvix Version 1, as we use semantic versioning (http://semver.org).

To enable a simpler and more regular grammar some of the syntax documented here
will be replaced in future versions of Evolvix. For more details, please see 
http://evolvix.org/ and these `notes on changes to be expected in the next releases of Evolvix 
<release-notes/syntax-changes-future.html#future-changes-after-evolvix-0-2-0>`_.

The rest of this document will give in a brief overview of various syntax 
constructs that are used to tell Evolvix 0.2.0 what model to analyze and what 
data to record during simulations.




Evolvix Quest
-------------

The most basic Quest-Defining InfoBlock. Must be present in every Quest:

Evolvix Quest { INFOTYPE: "This is the one-line SummaryText" 

"""
This is the completely optional DetailsText. 
You can write whatever you want here, using any characters you want. *$*Q#$&*2434 () {}
Use triple quotes to encapsulate the DetailsText, including "Quotes".
"""

}

Valid choices for INFOTYPE are:
Question, Motivation, Hypothesis, Purpose

The SummaryText can be anything except quotes themselves ("). It must only be one line.

The DetailsText is optional. DetailsText is encapsulated by triple quotes (""") 
and can be as long as you want. It can contain any combination of characters except for 
triple quotes.



Initial Amount
---------------

Initial Amount of PART_NAME = VALUE

This "sentence" is case-senstive except for PART_NAME and VALUE

PART_NAME must be a valid C++ identifier, meaning:
-only letters, digits, and underscore
-can not begin with a digit or underscore
-can not be a keyword 

VALUE is any number greater than 0. No negative Part Amounts. 


Simulate
--------

Simulate SIMULATION_METHOD until TIME

SIMULATION can be:
	deterministically
	stochastically
	
TIME must be a positive number. 


Action
------

Action ACTION_NAME { SCALAR1 Part1 ---[ Rate = VALUE ]---> SCALAR2 Part2 }

SCALAR1 must be a value >= 1. It is optional, and if omitted 


Timeseries ---


This is quick guide of how TimeSeries should be used. 

Time Course of one or more amounts


Need to be in this order….



This is quick guide of how TimeSeries should be used. 

Time Course of one or more amounts


Need to be in this order….

UserIndex ===  ....


############# Tested Example Code with Fox + rabbit below #################

TimeSeries 1 MyTSM {
	Report Separately the Amount of Part Lynx, Hares
	From                   				5 
	Until                   			100	 
	Ignore values below					200	
	Ignore values above					10000 
    Report whenever values change by    100   [ Absolute ]  
	Report times when crossing values   200, 9000, 683
	Report values when crossing times 	5,22,25,27,30
}

 TimeSeries Prey {  
	Report Separately the Amount of Part Hares 
	From                    0    ["years"] 
	Until                   100  ["years"]    
	Report whenever values change by 20 [% Relative]   
}

 TimeSeries 3 {  
	Report Separately the Amount of Part Lynx  
	Report whenever times change by 2 [ "min" ] //this is by interval  
}

############# Tested Example Code with Fox + rabbit above #################





TimeSeries UserIndex Name {  Does {
Record Separately the Amount of Part         LISTOFCSP
From                   				STARTVAL	["TIMEUNIT"] 
Until                   				STOPVAL	[“TIMEUNIT”] 
Ignore values below				LOWLIM	[“PARTUNIT”]
Ignore values above				UPPERLIM 	[“PARTUNIT”]
Report changes over time of 		ACCVAL	[ACCMETHOD] 
Report times when crossing values		LISTOFCSV
Report values when crossing times 	LISTOFCSV

}}

TIMESERIESNAME can be a word or a number

LISTOFCSP is a list of one or more comma separated parts (i.e. Part_1, Part_2, Part_3 or Part_1) 

STARTVAL must be smaller than STOPVAL

LOWLIM must be smaller than UPPERLIM

ACCVAL must be greater or equal to zero

ACCMETHOD can be any of the known methods (Relative, Absolute, Magnitudinal RelAbsMix, Time)

LISTOFCSV is a list of one ore more comma separated values (i.e. 20,30.45,100).

The times for  “Report values when crossing times” must be after or when the simulation starts and before it stops. Note that these time values can be greater than STOPVAL

If the user specifies a query, then he must specify what Parts he wants to observe in LISTOFCSP. If the user does not specify one of the other inputs, Evolvix will use one of the default values in its place.

IGNORE VALUES DO NOT WORK WITH DAE_IDAS_DAE if the values are greater or equal to 1000.

If LOWLIM and UPPERLIM are provided, the ACCMETHOD must not be equal to 4 (“Time”).


Default Values
STARTVAL 	=	Simulation Start Time
STOPVAL	=	Simulation Stop Time
LOWLIM	=	- 1.0e100
UPPERLIM	=	1.0e100 
ACCVAL	=	0.05
ACCMETHOD	=	2 (“Magnitudinal”)
LISTOFCSV	=	none


Time Flux of one or more amounts using DAE_IDAS_DENSE

TimeSeries TIMESERIESNAME {  Does {
Record Separately the Flux of Part       	LISTOFCSV
From                   				STARTVAL	["TIMEUNIT"] 
Until                   				STOPVAL	[“TIMEUNIT”] 
Ignore values below				LOWLIM	[“PARTUNIT”]
Ignore values above				UPPERLIM 	[“PARTUNIT”]
Report changes over time of 		ACCVAL	[ACCMETHOD] 


}}

Default Values
STARTVAL 	=	Simulation Start Time
STOPVAL	=	Simulation Stop Time
LOWLIM	=	- 1.0e100
UPPERLIM	=	1.0e100
ACCVAL = STOPVAL/2000 (if STOPVAL is not specified then the default (Simulation Start Time) value will be used)
ACCMETHOD = 4 (“Time”)

Time Flux of one or more amounts using SSA_SDM

TimeSeries TIMESERIESNAME {  Does {
Record Separately the Flux of Part       	LISTOFCSV
From                   				STARTVAL	["TIMEUNIT"] 
Until                   				STOPVAL	[“TIMEUNIT”] 
Report changes over time of 		ACCVAL	[ACCMETHOD] 


}}

The ACCMETHOD in this case is fixed and cant be changed. If the user tries to do so, it will be ignored and the default value will be used instead. The user is free to change the ACCVAL

Default Values
ACCVAL = STOPVAL/2000 (if STOPVAL is not specified then the default (Simulation Start Time) value will be used)
ACCMETHOD = 4 (“Time”)

Phase Diagram of one pair or more amounts


TimeSeries TIMESERIESNAME {  Does {
Record Simultaneously the Amount of Part LISTOFCSV
From                   				STARTVAL	["TIMEUNIT"] 
Until                   				STOPVAL	[“TIMEUNIT”] 
Report changes over time of 		ACCVAL	[ACCMETHOD] 


}}
The ACCMETHOD in this case is fixed and can’t be changed. If the user tries to do so, it will be ignored and the default value will be used instead. The user is free to change the ACCVAL

Default Values
ACCVAL = STOPVAL/2000 (if STOPVAL is not specified then the default (Simulation Start Time) value will be used)
ACCMETHOD = 4 (“Time”)

