================================================================================
Quantifying functional and semantic integrity on the OKO Scale
================================================================================

Laurence Loewe

DesignDoc Scope : 
    Explain why we need a DesignDocs Journal and how to run it.

Filename        : EDDDa4-Integrity-Scale-KO-OKO-OK.rst             
Version         : v0r1c0 (SemanticVersion)
Date            : 2014-07-26
Importance      : High              // = Longterm Important Feature    
Stability       : Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion



ChangeLog:

Created  by Laurence Loewe  on 2014-07-26 version v0r1c0 "Initial Draft from memory (idea from earlier this year, on some paper-note)."

TODO: 1. Spell out more details
TODO: 2. review by Seth and then Group



Why measure functional or semantic integrity on the OKO Scale?
================================================================================

Measurements of functional integrity and thus semantic integrity
are pervasive in diverse fields such as 

* Biology: functional integrity of an enzyme or of an organ or organism.
* Theoretical Proofs: semantic integrity of a proof is true (OK) or false (KO)
* Code to be compiled can: pass all tests (OK) or fail (KO) or have warnings (OKO)

In biology, statistics and any other field outside of an equivalent of 
binary predicate logic there are often many shades of grey between black and 
white. 

While these scales have many names in their corresponding fields, there is a 
substantially large underlying commonality that is conveniently 
expressed on the OKO scale and thus easily convertible from an intuitive visual
representation to a probability and back.

Using the OKO scale in Evolvix simplifies communication and computation in 
a broad area of different disciplines ranging from 

 - communicating the subjective quality of the draft of a 
   DecisionDoc in a commit message
 
 - communicating the quality of a package in general or with respect to
   a particular feature
   
 - providing rough estimates (often available in biology) without committing
   to any specific number (often impossible in biology)
   
 - quick overview of the compiler assessment of a bit of code
 
 - automatic tracking of either proofs or probabilities in Evolvix
 
 - measuring the functional integrity of a biological structure with 
   respect to a particular measurable purpose.





Units on the OKO Scale: from KO to OK in many steps
================================================================================

The most extreme points on the OKO scale are marked by:
(CAPS for statements of human origin, small caps for computed statements)

OK, ok = 
     true, perfect, 100% available, reliable, good, works, no problems,
     error free, alive, ready, white, ..., probability = 1.
     Has 0 Errors and 0 Warnings.
     Ready to go for outside readers to consume or review to start (i.e. Authors
     have done their part and are currently not planing to improve the doc,
     AND want feedback from others).
     
     
KO, ko = 
    false, not available, completely broken, full of problems, dead,
    not working, contradictory, not-fixable,  
    not ready, black,  ... probability = 0.
    Has >0 Errors and >=0 Warnings.
    no point for anybody to look at this know as this is in way too
    rough a shape. Authors suggest readers spare themselves the pain of 
    trying to decipher what the few scraps mean that are available now.
    
    
    
    
There are many shades of grey between back and white; likewise any
DesignDoc can be anywhere between OK and KO. Use OKO to indicate
any state of intermediate quality that recommends outside readers
to stay away, but invites co-authors to contribute.


OKO, oko =
    not-true AND not-false, grey, 0<P<1, maybe fixable, some errors,
    unreliable, partly broken, some problems, sick, half-ready, ...
    Has 0 terminal Errors and >=0 fixable Errors  and >=0 Warnings.
    by definition intermediate, but without specifying where or how likely.
    For code and Authors: don't look at this yet. It's coming along, 
    but not there yet; however, if you are super interested, you may find
    some interesting bits; however, don't complain about rough edges,
    because nobody ever said this was ready (= OK).
    
    

For quantifying intermediate values and determining how close to 0 or 1 
a reliability is:

* use "oooo" for indicating the order of magnitude of how many "zero"s away from  
  the corresponding border the first digit is.
  
  TODO: give examples and spell out...
  
* use "k" if a precise measurement is available as basis for this OKO statement.

* use "K" if this is a human guesstimate and no precise measurement is available.

* (maybe use kK or some mix if combining k and K OKO scales...)        


Simple examples on 
       
        - oKoooo is still very close to KO, as the K for knockout needs to move
          many orders of mangnitude to the right before becoming an OK.
        - oooooKoo is much closer to OK, but not fully there yet. How many "o"
          in total are being used and where the "K" is positioned is up to the
          discretion of the committer and not further formalized (in contrast to
          a similar syntax construct planned for Evolvix). 




Outside of the scope of the OKO Scale?
================================================================================

Any multi-dimensional values like colors etc are outside of what an OKO scale
can handle. 



