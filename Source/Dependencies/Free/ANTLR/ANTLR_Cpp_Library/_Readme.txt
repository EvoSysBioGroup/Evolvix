

How to organize library versions:
- for each lib release one folder as downloaded with lib version number
- sources link to specific library versions until they are transitioned manually
- if you keep the original download for convenience then store it outside of this repository.


Seth Keel email 23 Aug 2012 - After a long debugging session:

OK, so I finally had an epiphany.  
./configure needs to be run in the ANTLR directory on each machine.  
This is generally why external dependencies are not included in source repos.  
They have their own installation procedure to follow.  
We will need to run ./configure from CMake every time we build the project.  
This is not a big deal, but will add seconds to the build time.

Seth




Laurence: 
What worked on my mac today (27 Sept 2012):

	sudo /bin/bash ./configure
	
(else it complains about permissions or not being able to find configure...)







Lion: 2017-10-16   What worked on Evolvix-working_Release2015-OldParser_2017_06_29-MAA-Fix-ELANG-65 :

 -  The active parser library (ANTLR_Cpp_Library) directory is:
        Evolvix-working_Release2015-OldParser_2017_06_29-MAA-Fix-ELANG-65/
        Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include
 
 -  The old error messages ("Oops!" ... ) were in the files: 
 
        antlr3lexer.inl
        antlr3parser.inl
        
    and looked about like this:
    
        --------------------------------

        *** Oops! The Evolvix Parser had problems understanding your code near the following position: 
            Filename    :   Test-Evx-NewAntlrGrammer-Quest.Evolvix-2.txt
            Linenumber  :   8            Position in line :   34   
            Error reason is probably    : syntax error...
                For Experts : 
                Error Type:   0   Meaning:   Unexpected token
                Problem may be near:
                [Index: 101 (Start: -1017113883-Stop: -1017113883) ='_', type<337> Line: 8 LinePos:33] 

        *** Oops! The Evolvix Parser had problems understanding your code near the following position: 
            Filename    :   Test-Evx-NewAntlrGrammer-Quest.Evolvix-2.txt
            Linenumber  :   9            Position in line :   17   
            Error reason is probably    : syntax error...
                For Experts : 
                Error Type:   0   Meaning:   Unexpected token
                Problem may be near:
                [Index: 128 (Start: -1017113856-Stop: -1017113856) ='a', type<272> Line: 9 LinePos:16]

        --------------------------------

 -  These will now be replaced for a test (2017-10-16) with new ones from ANTLR Cpp 3.5.2 
    to see what original Err messages looked like. Here they are:

        --------------------------------

            Test-Evx-NewAntlrGrammer-Quest.Evolvix-2.txt(8)  : error 0 : Unexpected token, at offset , 33
                near [Index: 101 (Start: 2052068069-Stop: 2052068069) ='_', type<337> Line: 8 LinePos:33]
             : syntax error...

 
            Test-Evx-NewAntlrGrammer-Quest.Evolvix-2.txt(9)  : error 0 : Unexpected token, at offset , 16
                near [Index: 128 (Start: 2052068096-Stop: 2052068096) ='a', type<272> Line: 9 LinePos:16]
             : syntax error...
    
        --------------------------------

    ==>  OK. That was not a big improvement... but let's ask Jocy...









How can I report the actual lines etc from the Parser?
#######################################################

2017-11-08  

Worked as follows:
    
        1. Get start-token from this rule:
                $ws_SingleSpaceOrHorizontalTab.start
                
        2.  Then get the line from the token that stored this lexer type info:
                $ws_SingleSpaceOrHorizontalTab.start->get_line() 

This code:
        // to help tell user where spaces are missing:
        x   =  ( 0 + $ws_SingleSpaceOrHorizontalTab.start->get_line()   ) ;                 
                // ->get_line()ANTLR line 1 = 1st line in TextWrangler too ; 
                // not specified if it worked or not; 0 = invalid; 1 = 1st line;
        
        y   =  ( 1 + $ws_SingleSpaceOrHorizontalTab.stop->get_line()     ) ;  
                // ->get_charPositionInLine() ANTLR pos0 = 1st char in line ; 
                // not specified if it worked or not; 0 = invalid; 1 = 1st char;

Produced the numbers in output like this (text edited):

        WhiteSpace Missing at start line 7 end line 8  


The Evolvix source code file parsed contained:

        Evolvix Quest  (  
            Question 
              DoubleOscillationDynamics 
        )

No serious provocation of errors yet; the following trivialities:


        Evolvix Quest  (  
            Question 
              DoubleOsci,llationDynamics 
        )

    
        h

produced the following long list of complaints:



        Test-Evx-NewAntlrGrammer-Quest.Evolvix-2.txt(7)  : error 0 : Unexpected token, at offset , 16
            near [Index: 53 (Start: -1069489419-Stop: -1069489419) =',', type<320> Line: 7 LinePos:16]
         : syntax error...
         WarnMid | WhiteSpace Missing at line 7, pos 8 ! ADDING a whitespace is RECOMMENDED to 
                   work better with formalisms Evolvix is likely to use in the future (Violation 1 of a WhitespaceRecommendation).
        MilesKey | Log Parser worked through another space or tab... 
        MilesKey | Log Parser worked through another line... 
        Test-Evx-NewAntlrGrammer-Quest.Evolvix-2.txt(8)  : error 0 : Unexpected token, at offset , 0
            near [Index: 71 (Start: -1069489401-Stop: -1069489401) =')', type<314> Line: 8 LinePos:0]
         : syntax error...
        MilesAll | Log Evolvix::Parser::Parse_Quest_File: ========== Parsing Finished ==========
        ErrorJammedJob | Log Evolvix::Parser::Parse_Quest_File: The parser threw 2 errors while parsing.

        ErrorJammedJob | Log Evolvix::Parser::Parse_Quest_File: There were 2 errors thrown while processing the Quest file.



