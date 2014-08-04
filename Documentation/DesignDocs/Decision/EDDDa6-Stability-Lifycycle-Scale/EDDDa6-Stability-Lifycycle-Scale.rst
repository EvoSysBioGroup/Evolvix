================================================================================
Evolvix Stability Lifecycle Scale for Code and Decisions
================================================================================

Laurence Loewe
Seth Keel

Filename        : EDDDa6-Stability-Lifycycle-Scale.rst             
Version         : v0r1c1 (SemanticVersion) 
Date            : 2014-07-25
Stability       : KO Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion

ChangeLog:

Created  by Laurence Loewe  on 2014-07-25 version v0r1c0 "First draft after discussions with Seth"


ba9-EID-Purpose-Lifecycle copy





How to indicate Maturity for fractions of a File
================================================================================

Not all Files have a homogeneous quality, especially not when
development is rapid.

Thus it is desirable to indicate for different portions of a file,
which level of Maturity has been reached.


1. Find the natural fractions of a File where that works:

    - SubSections in EDDs
    - Function, Variable or Type definitions in Source code
    
2.  Add some or all or none of the following Tags as needed:

    The product could be something like this:
    
| EditIntegrity  : KO                                            (see EDDDa4_  )
| StatusTags     : Experimental                                  (see EDDDa6_  )
| StabilityTags  : Testing - Recommended                         (see EDDDa6_  )
| ImportanceTags : High                                          (see EDDDa6_  )

    But it was chosen from this matrix that outlines the options:

| Maturity          
|                       Delete the following lines to adapt to your use case
| IntegrityTotal      : KO                                       (see EDDDa4_  )
|   ..Edit            : KO                                       (see EDDDa4_  )
|   ..Semantic        : KO                                       (see EDDDa4_  )
|   ..Proof           : KO                                       (see EDDDa4_  )
|   ..Math            : KO                                       (see EDDDa4_  )
|   ..Realism         : KO                                       (see EDDDa4_  )
|   ..Functional      : KO                                       (see EDDDa4_  )
|   ..Numeric         : KO                                       (see EDDDa4_  )
|   ..Data            : KO                                       (see EDDDa4_  )
|   ..Measure         : KO                                       (see EDDDa4_  )
| Status Idea         : Incoming                                 (see EDDDa6_  )
| Status Decision     : Incoming                  (all Tags apply see EDDDa6_  )
|   Incoming HasPotential IsDeveloping PrototypeWorks Prototyping Testing
|   InProduction RealSuccess Decided Closed Reopened Undecided Unusable 
|   PrototypeFailed IsLimited IsComplicated Abandoned NotNeeded IsTricky    
|   IsDangerous IsUnreliable IsDeceptive IsWrong IsTrivial IsTooCostly Failed
| Stability Code      : Undefined                                (see EDDDa6_  )
| Stability Concept   : Undefined                                (see EDDDa6_  )
| Stability Interface : Undefined                      (all apply see EDDDa6_  )
| Stability Tags      : Undefined Local Experimental Testing Recommended Stable  
|                       HasErrors UnderReview Frozen Archive Deprecated
| Importance Code     : Undefined                                (see EDDDa6_  )
| Importance Concept  : Undefined                                (see EDDDa6_  )
| Importance Interface: Undefined                      (all apply see EDDDa6_  )
| Importance Tags     : Undefined Exists   Instant ShortTerm MediumTerm LongTerm  
|           Essential VeryHigh 30bit..9bit IncomingNew SeaOfIdeas DecidedAgainst
| 
| Workflow            : Undefined                                (see EDDDa6_  )

// MaybeHigh is not a true Importance; it is a dummy value to indicate that
// this still needs to be set, but that is it probably somewhat important...



    All these options are defined below (or at least should be...: keep in sync)
    
    
    
________________________________________________________________________________



3.  If a more compact representation is desired, you can use:


How to document the Maturity of a Section in an EDD  
================================================================================

If a more compact representation is desired, you can use 1-few lines like:

| Maturity: Edit KO | Status HasPotential | Stability Local Experimental | Importance MaybeHigh  

or (other similar lines; feel free to add yours here and commit them as long as you don't take other's peoples lines away)

| Maturity: Edit OKO | Status Testing | Stability Interface Recommended | Importance LongTerm VeryHigh  
| YourLine  could be here....

________________________________________________________________________________

All MaturityLines above select from the COMPLETE list of options given below 
(same as in header of File, only layout is different; keep complete in Syc with EDDDa6_ and __EDD_Empty and longer list above!):


| Maturity: Integrity  : Total KO | Edit KO | Semantic KO | Proof KO | Math KO 
|           Realism KO | Functional KO | Numeric KO | Data KO | Measure KO
| Status Idea Decision : Incoming                  
|   Incoming HasPotential IsDeveloping PrototypeWorks Prototyping Testing
|   InProduction RealSuccess Decided Closed Reopened Undecided Unusable 
|   PrototypeFailed IsLimited IsComplicated Abandoned NotNeeded IsTricky    
|   IsDangerous IsUnreliable IsDeceptive IsWrong IsTrivial IsTooCostly Failed
| Stability  Code Concept Interface : Undefined Local Experimental Testing 
|   Recommended Stable    HasErrors UnderReview Frozen Archive Deprecated
| Importance Code Concept Interface : Undefined Exists Null Instant ShortTerm 
|   MediumTerm LongTerm Essential VeryHigh 30bit..9bit IncomingNew SeaOfIdeas 
| Workflow            : Undefined (all Tags apply, see EDDDa6_ EDDDa4_ for OKO )


// MaybeHigh is not a true Importance; it is a dummy value to indicate that
// this still needs to be set, but that is it probably important...






4. In C++ etc code, replace the leading | with line comments:

// Maturity KO | Status Experimental | Stability Recommended | Importance High  

    Chosen from this matrix that outlines the options (same as above, only 
    comment sign was added)

Format Compact for individual sections or smaller units
--------------------------------------------------------------------------------
// Maturity: Integrity  : Total KO | Edit KO | Semantic KO | Proof KO | Math KO 
//           Realism KO | Functional KO | Numeric KO | Data KO | Measure KO
// Status Idea Decision : Incoming                  
//   Incoming HasPotential IsDeveloping PrototypeWorks Prototyping Testing
//   InProduction RealSuccess Decided Closed Reopened Undecided Unusable 
//  PrototypeFailed IsLimited IsComplicated Abandoned NotNeeded IsTricky    
//   IsDangerous IsUnreliable IsDeceptive IsWrong IsTrivial IsTooCostly Failed
// Stability  Code Concept Interface : Undefined Local Experimental Testing 
//   Recommended Stable    HasErrors UnderReview Frozen Archive Deprecated
// Importance Code Concept Interface : Undefined Exists Null Instant ShortTerm 
//   MediumTerm LongTerm Essential VeryHigh 30bit..9bit IncomingNew SeaOfIdeas 
// Workflow            : Undefined (all Tags apply, see EDDDa6_ EDDDa4_ for OKO )




5. If several paragraphs that do not naturally have a section need to be
   marked with a certain Lifecycle information, then use Transitions and 
   add your info right at the top after the transition line:
   
________________________________________________________________________________


Example line: ( preselect from above... )

| Maturity KO | Status Experimental | Stability Recommended | Importance High  





Defining Maturity 
================================================================================


KO section


see appendix for a better overview.... this needs to be cleaned up and 
integrated... but is already on a good path...


Maturity of Element
    Defined as the Set of all Tags of the MaturityTypes
    
        - Integrity                         (see EDDDa4_  )
        - Status                            (see EDDDa6_  )
        - Stability                         (see EDDDa6_  )
        - Importance                        (see EDDDa6_  )
    
    associated with a particular semantic version of a particular
    Semantic Unit Element (e.g. Function, Variable, Type, File ...)
    
Maturity of Set of Elements
    If individual Elements have independent measures of Maturity,
    then any Set of them will have a Maturity that is defined by the
    maxima and minima of the Elements in that Set. 
    
    Then the Maturity of the Set is given by the Union of all Tags for
    the Maturities of all individual elements as defined by their
    
        - Integrity                     (see EDDDa4_  )
        - Status                            (see EDDDa6_  )
        - Stability                         (see EDDDa6_  )
        - Importance                        (see EDDDa6_  )
    
    associated with the particular semantic versions of the particular
    Semantic Units that define the Set.
    
EditIntegrity  and other Integrity types
    Is solely the status of editing of a file as assessed by the Author
    without any review and test so far; Purpose: avoid wasting time
    when people look at KO documents that are not finished,
    and not yet intent for public consumption / review.
    
    All other types of Integrity are added as needed, but 
    EditIntegrity is always included *first*.
    
Status  of Idea or Decision 
    Reflects the stage in the lifecycle of an idea / decision that best describes
    the stage of development of this idea / decision on its way from fleeting 
    thought to either commonly known dominating theory 
    or oblivion or anything else.
    
    
Stability (Code, Interface, Concept)
    Indicates how likely there will be a change
    that breaks backwards compatibility.
    
    All work on the same scale for easy uniform classification. 
    If changes are expected, they should not yet be in Semantic Version 1.0.0
    
    

Importance  
    Is solely based on the combined assessment of the
    Developers involved: How important do they and especially the 
    lead developer  think all this is?
    
    
    
    
Importance (Code, Interface, Concept) Tags
================================================================================
    
Importance   is solely based on the combined assessment of the
Developers involved: How important do they and especially the 
lead developer  think all this is?

 ImportanceTags  (maybe measure explicitly on a scale of bits, from
 
    Essential = 32 bit
                down to
                6 bit
                
                
    ==> Maybe add a bit for each of the Jira Workflow states...
    =>  efficient encoding of importance tags...            
                
                Where the gap fills the time:
                Perspecive taken when assessing importance
    
                Essential   = 32bit
                VeryHigh    = 31 bit
                High        = 29 bit
                Medium      = 28 bit
                Low         = 27 bit
                VeryLow     = 26 bit
                None        = 26 bit
    
    
    IncomingNew = 8 bit
    SeaOfIdeas = 7 bit
    DecidedAgainst = 6bit
    LongTerm  = 5bit
    MediumTerm  = 4bit
    ShortTerm  = 3bit
    Instant  = 2bit                 // not Hack, this may be reused for other stuff...
    Exists = 1st bit set to 1 (vs Missing = 0 = No Assessment)
    Undefined  Missing = NA = NotAssessed = 0 = Default


    
// MaybeHigh is not a true Importance; it is a dummy value to indicate that
// this still needs to be set, but that is it probably somewhat important...


    
        
    
    
// = Longterm Essential Core Process    





    
    
Stability Tags for Evolvix Code, Interfaces, Concepts  
================================================================================

Different Lifecycle stages for Code, Interface, Concept   are reflected by different Tags.

To distinguish the stability of various aspects touching APIs in
Evolvix we use the following 
Stability levels sorted with increasing stability:

{Undefined, Local, Experimental, Testing, Recommended, Stable, HasErrors, UnderReview, Frozen, Archive, Deprecated}



Overview: 

  *  Undefined          = 0;  
  *  Local              = 1; 
  *  Experimental:      = 2; 
  *  Testing:           = 3; 
  *  Recommended:       = 4; 
  *  Stable             = 5; 
  *  HasErrors          = 6;
  *  UnderReview        = 7;
  *  Frozen             = 8; 
  *  Archive            = 9; 
  *  Deprecated         = 10; 

In Detail:

  *  Undefined      = 0; Does not exist. (no statement on Stability is available)
  *  Local:         = 1; Does exist. Any local experiments not shared openly on the web. Anything can happen to this API. 
  *  Experimental:  = Anything can happen to the API; but it is shared across the web and thus in principle usable. May need substantial design work.
  *  Testing:       = API is reasonably complete and now needs wide testing / use to ensure it is reasonably complete for higher stability levels. Will try to keep backwards compatibility, but no promises are made.
  *  Recommended:   = Substantial maturity to warrant wide use and API that will probably remain stable, but there might still be room for improvement.
  *  Stable:        = Becomes V1.0.0 only here. Changes to these will only be accepted if they increase functionality without affecting backwards compatibility. Improvements are accepted, but may have to wait for Version 2 before being released (reduce version confusion).
  *  HasErrors      = If new errors are found in a released (incl stable) function/package, then the old versions are assigned to this status to make affected results easy to identify. HasError changes overrides the Stability concerns as the API needs to be correct. Maybe we need an Error counter in the versions...
  *  UnderReview    = Status if problems are suspected but not really clear yet. This may or may not be published and could go away without notice. Use to communicate that there Might be a problem with some stable functionality, but its not clear yet.
  *  Frozen:        = Improvements to API are no longer accepted (even if backwards compatible)
  *  Archive:       = Stable releases / functions that are no longer needed go here to support backwards compatibility. Must be frozen.
  *  Deprecated:    = Only for non-stable releases: use no longer recommended (newer API is so much better). All stable Functions must go to Archive.
    
    
 On Errors in Stable Package ==> link to EDDDa2_ Semantic Versioning (needs extensions). 


    #. Each new release of a DesignDoc that had been accepted by peer-review
       requires re-review before it can be
       accepted again at a certain Stability level (See EDDDa6_). 
       This is not what "UnderReview" means;
       
       Use UnderReview only when there might be a problem that is to be communicated to potential users to say: don't use this that was declared stable until we clear this version again or know more.




All work on the same scale above for easy uniform classification. 

This is related to the Coding guidelines part, where it says
that 

*   public and stable API functions/features are to start 
    with Uppercase Characters, whereas

*   nonstable or not-for-public consumption intended 
    functions/features are to start with lower case characters,
    solely to quickly indicate to any caller/reader what
    the general stability status of this function/feature is.
        

CodeStability == IsNow
    {Undefined, Local, Experimental, Testing, Recommended, Stable, HasErrors, UnderReview, Frozen, Archive, Deprecated}
    Reflects the current code quality and reliability assessment that
    decides about how to formally  treat the Package
    or Semantic Unit in the Evolvix system. 
    Separate from IdeaStatus, to reflect circumstances, where
    reliable and stable code can later to be found to be based on the wrong ideas.
    
    Stability reflects the *actual Stability* of code on the ground in terms
    of code quality, reviews of integrity etc.
    
    It is not based on the "Intended" stability, which is better reflected
    in the InterfaceStability, which could be high despite low code stability.
    
InterfaceStability  == DesignIntention
    {Undefined, Local, Experimental, Testing, Recommended, Stable, HasErrors, UnderReview, Frozen, Archive, Deprecated}
    reflects how likely it is that changes to the API or File or other
    communication interfaces will remain the same or change.
    
    
    
ConceptStability    == BiggerContextChanges
    {Undefined, Local, Experimental, Testing, Recommended, Stable, HasErrors, UnderReview, Frozen, Archive, Deprecated}
    reflects how stable the underlying mathematical, scientific etc concepts are
    that are used for designing a certain functionality.
    Is closely linked to the various Idea and Integrity assessments and 
    provides an overall way of grading these other more nuanced processes.
    
    




Workflow Status Tags for any Development Tasks in Evolvix 
================================================================================

Workflow    (currently freeform, Later Jira...)



Workflow    Import tags from Jira WorkflowStates...

see what fits...

TODO Later....


Concider combining with 
Importance Tags for Code, Interface, Concept  

or maybe some other better home can be found for these...

maybe add a bit for each of the Jira Workflow states...

    =>  efficient encoding of importance tags...            
                
                Where the gap fills the time:
                Perspecive taken when assessing importance
    
                None        = 26 bit
    
Encoding using bits? Is that more generally a good concept for all these
Lifecycle tags?

=> make the system available in Evolvix?




Status Tags for Ideas or Decisions in Evolvix 
================================================================================

Anybody looking at the DesignDoc Ideas has to know that what they see
are a bewildering array of "might be" possibilities that are presented
in nutshells, unpolished raw and undeveloped from. Some Ideas might be 
brilliant (but need polishing) and others might look brilliant 
(but will crumble) and others are just clutter. 

Anybody developing a DesignDoc Idea is responsible for 
keeping it clean and grade it on an appropriate Idea Status Scale (ISS). 



Here is the positive part of the Evolvix Idea Status Scale (EISS), which can be
extended as needed (aim to keep as short as reasonable):



 IdeaIncoming  
    Incoming idea with unclear potential. Need to assess.
    
 IdeaHasPotential
    Interesting Idea looks promising; Needs to develop. 
    
 IdeaIsDeveloping
    Decision was made to develop a Prototype of the Idea.
    
 IdeaPrototypeWorks
    Good, but more work is needed for production quality.
    
 IdeaPrototyping
    Prototype is under active development or testing.
    
 IdeaTesting
    Idea is being tested for production use.
    
 IdeaInProduction
    Idea is in production (at least somewhere) maybe bad.
    
 IdeaRealSuccess
    Idea in production works well; Limits known;
         
         IdeaMovedToDecision
            Now in EDD Decisions because accepted as good for some reasons. 
            Go there to look up why. Decisions can be about good, bad and ugly aspects.
        
         IdeaDocumentClosed
            Idea development officially closed for reason given.


Add these for Decisions:


    Undecided
    Reopened
    Decided
    Closed

 
Here is the **negative** part of the Evolvix Idea Status Scale (EISS), which 
can be extended as needed (aim to keep as short as reasonable)
and which complements the successes with corresponding failures at each level:




 IdeaUnusable
    Do not use this Idea. Give reason: patent, law, etc.
 
 IdeaPrototypeFailed
    Maybe the next prototype works. Idea has not failed.  

 IdeaIsLimited
    Idea is limited in ways that matter.

 IdeaIsComplicated
    Using or implementing this is more complicated than it should ideally be.

 IdeaAbandoned
    But not yet Failed. Nobody works on this right now to the knowledge
    of the maintainers of this EDDI and nobody seems interested. 
    Feel free to reopen this and investigate. It may be worth it or not;
    no guarantees are made, so use your own judgement.

 IdeaNotNeeded
    Looks like we do not need this idea here now.

 IdeaIsTricky
    Works well if many conditions are met. Careful!

 IdeaIsDangerous
    Rarely works well; too many conditions need to be met.

 IdeaIsUnreliable
    Always misleading, sometimes only a bit, non obvious. 
    Conditions cannot be satisfied precisely, but sometimes closely 
    enough to make it look like it works. Cost of failing is known to be low.

 IdeaIsDeceptive
    Always misleading, but not always obvious. 
    Like IdeaIsUnreliable, only cost of failing is high.
    
 IdeaIsWrong
    Always misleading, is always obvious when trying.   
 
 IdeaIsTrivial
    Boring (Not simple!); little gain. No need to pursue.
 
 IdeaIsTooCostly
    Costs outweigh Benefits; no need to pursue.

 IdeaFailed
    Final Fail. Development pointless. Do not try. Closed.
 
             IdeaMovedToDecision
                Now in EDD Decisions because rejected as bad for some reasons. 
                Go there to look up why. Decisions can be about good, bad and ugly aspects.
            
             IdeaDocumentClosed
                Idea development officially closed for reason given.

 

Add these for Decisions:


    Undecided
    Reopened
    Decided
    Closed







    
    


General Software Lifecycle applied to Evolvix
================================================================================

This is a brief overview of the various stages of development of Evolvix code.

As taken from http://evolvix.org/dev/development-stages 

For a system as complex as Evolvix, different coding projects will be at 
different stages in the software development lifecycle. It helps to distinguish 
the following stages of development:

  *  Idea                   EDI
  *  Planning               EDI , .
  *  Research               EDI , EDD
  *  Design                 EDI , EDD
  *  Implementation         EDI , EDD
  *  Prototype               .    EDD
  *  Review                  .    EDD
  *  Production                   EDD

Then the cycle can start over again with an Idea for how to improve.

In more detail:

  *  Idea: some high-level insight into future needs or opportunities for solving current needs; user stories generated by us or others. Incoming ideas get sorted into postponed ideas and ignored ideas. The former get revisited and will hopefully be implemented some day. The latter are ignored for current planning, until they may get upgraded to postponed ideas.
  *  Planning: analyze requirements, check for prior art and existing solutions, set priorities on which ideas to pursue in light of limited resources, flesh out user stories into more detailed use cases, define tests, identify code libraries and tools to use. Write a project proposal to document why this is needed. Review before next stage starts and decide whether research is needed.
  *  Research: sometimes planning will highlight the need for further research in maths, statistics or computer science, in order to help decide how to best design a given functionality. Should that be necessary, then do what is needed to write the corresponding paper for publication. This may result in a prototype that can serve as basis for the following steps.
  *  Design: take steps to develop an idea to the point where it can be implemented. Get feedback from potential Evolvix end-users before proceeding by asking undergraduate students and professional modelers to comment on potential uses of the proposed design. Technical design steps flesh out the details: class diagrams, proper naming schemes for important concepts, pseudocode for important algorithms, interface design, tests.  Review before implementation starts.
  *  Implementation: set up compile environment and automated test cases; write the code with developer documentation inside of the code; test code iteratively and improve test cases. Once a reasonable set of core functionality and test cases is working, a preliminary review may declare this code to be a prototype and invite outside testers to use it.
  *  Prototype: working code exists that needs more testing and refining; improve test cases, add integration testing, make sure all tests are fully automated; clean up hacks that should not be in the long-term code;  finish developer documentation in the code and write high-level documentation.
  *  Review: once everything is done, all code and documentation and test cases are reviewed and compared with the project proposal; requested changes need to be implemented, tested and reviewed before declaring this code production quality and publishing the sources as such.
  *  Production: production grade code that can be recommended for general use and is available for download along with clear documentation and feedback channels to collect suggested improvements and bug reports; bugs get fixed in 'hot-fixes' before potential feature upgrades.
  *  Legacy: will need to be spelled out in view of the Evolvix requirement of backwards compatibility. Code produced in research projects can quickly become legacy code once the project is over.

This mix of different stages helps development proceed in an orderly manner, while various capabilities of the system make their way from idea to production quality code. 

Here is a brief overview of which Evolvix coding projects have currently reached what stage in their development.




Model after rfc2026:

RFC  The Internet Standards Process -- Revision 3

http://www.rfc-editor.org/rfc/rfc2026.txt



Peer Reviewer and Community Input through the Code Stability Lifecycle
================================================================================

The development of a system as complex as evolvix requires answers to a large number of questions that often need to be looked at from many different angles by many different people. While the corresponding discussions are vital for developing a good design of the overall system, at some point decisions need to be made to be able to move forward. We want to document these decisions in order to:

*   Document where the decision process is at the moment for questions that are currently being discussed.
*   Allow everybody to contribute input to decision processes. 
    While final decisions currently rest with Laurence Loewe, it is important to get input from a broad range of people. 
    You may provide that critical insight that improves a certain aspect of Evolvix!
*   Have a central place where everybody can easily look up what decisions have been made up to now.
*   Have a place where additional comments can be made about decisions that have already been made. This could be anything from further evidence that helps solidify the point to new aspects that would question the wisdom of the decision that was made at the time. Such "after decision" documentation can be very helpful in cases, where decisions may need to be revisited. While anyone can suggest revisiting a decision, it is up to the lead developer whether any decision will actually be revisited.
*   Help new developers to understand why things are how they are and what they need to understand to move forward.







Lifecycle of Evolvix Decision Documents 

*    starts with an idea,
*    gets a number assigned from the EDD repository (contact Laurence Loewe if you need one),
*    goes through several iterations of drafts and discussions,
*    gets reviewed or peer reviewed (depending on science content)
*    finally gets decided by Editors and
*    can continue to be discussed, corrected, decided again as necessary, 
     but is never withdrawn from this EDD collection (even if rendered irrelevant 
     by some later decisions). The current status of each EDD is always 
     documented on the latest document.
     
*    Along the way NO version of the document is ever deleted.
*    It is illegal to rebase or squash commits that were designated "public" and
     made available for others to look at. 
     (hiding many small KO commits is OK, squashing them not, as this may delete
     the record of who contributed...)
     
     

The following (oder) decision :
Decision (2014-06-23) - Decision documents ID are pure names 
starting with EDD- and an increasing 4 digit integer, for 
example EDD-0001. These are immutable.  Once allocated, the ID can 
not be modified or deleted. The document must contain a status to 
indicate the current state of the decision document 
(status: draft, proposed, accepted, obsolete, superseded).

is superseded by (2014-07-26):


     

 
 
Measures of Maturity Condensed Keyword Overview of Concepts.
================================================================================

    
    
    Integrity on OKO scale  (OK, KO, OKO, ... for each Measure)
    
                Edit
                Semantic
                Proof
                Math
                Realism
                Functional
                Numeric
                Data
                Measure
    
    
    Status Tags for Ideas or Decisions  (any combination of the following tags for each Idea/Decision)
    
                Incoming
                HasPotential
                IsDeveloping
                PrototypeWorks
                Prototyping
                Testing
                InProduction
                RealSuccess

                Undecided
                Reopened
                Decided
                Closed
                            MovedToDecision
                            DocumentClosed
                
                Unusable
                PrototypeFailed
                IsLimited
                IsComplicated
                Abandoned
                NotNeeded
                IsTricky
                IsDangerous
                IsUnreliable
                IsDeceptive
                IsWrong
                IsTrivial
                IsTooCostly
                Failed
    





Stability Tags for Code, Interface, Concept   (any combination of the following tags for each area)
    

        CodeStability == IsNow
        InterfaceStability  == DesignIntention
        ConceptStability    == BiggerContextChanges

                Undefined
                Local
                Experimental
                Testing
                Recommended
                Stable
                HasErrors
                UnderReview
                Frozen
                Archive
                Deprecated
    
    
Importance Tags for Code, Interface, Concept    (any combination of the following tags for each area)
    

                Essential   = 32bit
                VeryHigh    = 31 bit
                High        = 29 bit
                Medium      = 28 bit
                Low         = 27 bit
                VeryLow     = 26 bit

                IncomingNew = 8 bit
                SeaOfIdeas = 7 bit
                DecidedAgainst = 6bit
                LongTerm  = 5bit
                MediumTerm  = 4bit
                ShortTerm  = 3bit
                Instant  = 2bit                 // not Hack, this may be reused for other stuff...
                Exists = 1st bit set to 1 (vs Missing = 0 = No Assessment)
                Missing = NA = NotAssessed = 0 = Default

            // MaybeHigh is not a true Importance; it is a dummy value to indicate that
            // this still needs to be set, but that is it probably somewhat important...


Workflow    (currently freeform, Later Jira...)


    
    
    
 
 
Node.js has the following scheme for stability
================================================================================

They have an Enum with
    0 = Deprecated                                 (allow same in Evolvix at 0!)
    1 = Experimental
    2 = Unstable
    3 = Stable          
    4 = API frozen          
    5 = Locked               (don't want to hear another discussion about this). 






 
 
 
 