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





EditIntegrity Implications for Semantic Versioning
================================================================================

Statements about EditIntegrity on the OKO Scale about a File affect the Semantics
of how the SemanticVersion of the file is interpreted:

*  **KO** EditIntegrity  =   SemanticVersion of committed file was probably not updated.
   While it can be updated in KO State, it does not have to be.
   
   Purpose:     Enable faster work on bigger changes with many small commits.
   There is no expectation that anybody looks at these changes that are not yet
   meant for outside consumption. (Note, however, that these changes are 
   not secret, so anybody **can** look at them!)

*  **OKO** EditIntegrity =   SemanticVersion of committed file should be updated.
   While editing is still in progress, an OKO Integrity invites interested
   third parties to have a preview of upcoming changes, without explicitly 
   requesting a Consultation or Review. Thus an effort shall be made to 
   update the SemanticVersions. However, there is no guarantee that the update
   happened, as the work is still in progress.
   
   Purpose: Make an effort to help distinguish versions between commits, but
   without the effort needed to provide or enforce the OK guarantees on 
   SemanticVersioning
   
*  **OK** EditIntegrity  =   Guarantee correctness of SemanticVersion 
   of a committed file. An OK on EditIntegrity merely refers to the state of
   the *editing* process for the planned updates, as assessed by the 
   Corresponding Author. It does not make any 
   statements about the conceptual, semantic, etc higher level Integrity 
   of the content of the File that might still be in conflict with many 
   other requirements. 
   
   Purpose:  Guarantee that SemanticVersions of Reviewed and Published Files
   actually indicate what SemanticVersions are supposed to indicate.
   
   Error correction: Whenever Errors are detected in the SemanticVersioning
   of a file with an OK EditIntegrity, then the following amendments shall
   be made:  
   
   1.   Immediately update the SemanticVersion of the new file to what it should 
   have been in the first place.
   
   2.   Start a list of "Known Versioning Conflicts" in the Style of the
   ChangeLog and place it above the ChangeLog at the beginning of the file
   (immediately after the block of meta-information for the file) to make
   it clearly visible. Take other measures to ensure that it is as easy as
   possible to clarify the confusion for users of the EDD system.
   
   This Log can be removed for higher Semantic Versions, that are not affected
   by these problems.
   
   3.   Describe at least one clearly distinguishing feature for each entry to  
   the Log of "Known Versioning Conflicts". This must be provided to enable 
   outside parties to determine which file belongs to which updated 
   semantic version.
   
   4.   If these errors are detected too late, then add a ".1" and ".2" 
   (or which ever appropriate numbers if there had been multiple previous conflicts)
   to **all** files affected by the versioning conflict. 
   The existence of such ".#" Versioning-BugFixes indicates that the
   straight Semantic version is no longer valid and has to be resolved 
   to either of the newly renamed files that were previously in conflict.
   
   Example for two files erroneously versioned as "Va0Ra4Cb17". 
   Their new versions will depend on what the changes were that should 
   have been versioned:
   
   * Forgot to increment Change:   Va0Ra4Cb17 --> Va0Ra4Cb17.1 , Va0Ra4Cb17.2  
     (where the convention shall be used to put the oldest file first).
   * Forgot to increment Release:  Va0Ra4Cb17 --> Va0Ra4.1Cb17 , Va0Ra4.2Cb17  
     (where the convention shall be used to put the oldest file first *and*
     the Change counter shall not be modified).
     
   * Repeatedly Forgot to increment Release (this should really not happen!):  
     Va0Ra4.2Cb17 --> Va0Ra4.3Cb17 , Va0Ra4.4Cb17  
     (amendments shall keep increasing the corresponding VersioningBugFix 
     counter and MUST not introduce new ".1" additions.
 
     


Types of Integrity that use the OKO Scale
================================================================================


EditIntegrity
    Is defined as the humanly assessed state of completion of the editing
    or changing of a file (can be source code or text).

SemanticIntegrity
    Is defined as the humanly assessed general preciseness of definitions 
    used in the semantic unit assessed. Measures if the concepts described are
    free from contradictions.
    
ProofIntegrity
    Is the result of a computerized proof (or attempt thereof).
    
MathIntegrity
    Is the result of human mathematical proofs (or attempt thereof)
    
RealismIntegrity
    Is the human assessment of how well a certain semantic unit 
    is mapping concepts from the RealWorld to a Simulation or MathModel.
    Includes Biological Integrity = how reasonable is that biology?
    
FunctionalIntegrity
    Is how reliable a certain function can be computed (which is
    much about formal correctness and less about 
    whether the calculation makes sense or not).
    
NumericIntegrity
    Are the discretizations chosen such that the numerical errors of results
    remain negligible with respect to the conclusions drawn from a result?

DataIntegrity
    Is the data we used in a calculation reliable? That is free from 
    Data transmission errors (not measurement errors!) 
    
MeasureIntegrity
    Are the errors associated with the Measurement Integrity really what
    they say they are? Neither exaggerated as too precise nor as too imprecise.
    

Other Types of Integrity can be defined as needed, which may not be necessary
in the context of simulation studies (e.g. InstitutionalProcessIntegrity, i.e.
where all the forms filled as needed; EthicalIntegrity, i.e. is this respecting the 
rights of individuals appropriately; etc).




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



