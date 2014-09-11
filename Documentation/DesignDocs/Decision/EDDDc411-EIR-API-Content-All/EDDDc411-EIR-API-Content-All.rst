|  _`EDDDc411`                                   = brief stable EDD link target 
|  _`EDDDc411-EIR-API-Content-All`                              = explicit stable EDD link target

################################################################################
EIR API: Overview of All C++ Evolvix Internal Representation Interface Classes
################################################################################


Laurence Loewe

In Scope 
    Define the API of all C++ Interface Classes that enable access to the EIR.
    Together these classes build the ContentNetwork that is stored in EIR-files.
    It is used everywhere: The Parser treats it as equivalent to what others
    call an AbstractSyntaxTree and Evolvix calls the ParseNetwork.
    the compiler treats it as the CompileNetwork, ... and so on.
    
    Generally:  The ContentNetwork stores a QuestRun or WorkUnit in an EIR File 
    that is accessed by a Worker running  a QuestRun or WorkUnit by
    executing all necessary ExecutionStages that transform the ContentNetwork
    which also stores the Results (ultimate goal, not in current release). 
    
    All ExecutionStages of the Worker have dedicated functions in these C++ 
    Classes that facilitate performing what is needed to execute that stage.
    
    Examples for ExecutionStages: Reading, Parsing, Compiling, Testing, ...
    (See April 2014 Evolvix Overview paper Table on VM stages of execution).
    
    Since this is an "Overview-All" document, the APIs presented here
    are brief. In-depth definitions and details will follow in subsequent EDDDs.
    
    
Out of Scope 
    Full documentation of all details (this here is a complete list of 
    all classes not a complete list of all details on all classes...)
    Implementation details or where and how to store she data. For that, see: 
        * EDDDc402-EIR-CompactTypes-All_
        * EDDDc402-EIR-MessageTypes-All_
        * EDDDc403-EIR-Homoiconicity_
        * EDDDc404-EIR-Storing-Data-All_
        * EDDDc405-EIR-Storing-Code-All_
        * EDDDc406-EIR-Storing-Modules-All_
        * EDDDc407-EIR-Storing-Info-All_
        * EDDDc408-EIR-IdentifierTypes_
        * EDDDc409-EIR-Symbol-Data_
        * EDDDc410-EIR-API-Symbol_
    
RevisionInfo:
| Filename       : EDDDc411-EIR-API-Content-All.rst              (see EDDDb31_ )
| Date           : 2014-08-09                                    (see EDDDb32_ )
| EditIntegrity  : KO                                            (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra0Ca1                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra0Ca1 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
| Integrity      : Edit OKO | Semantic OKO | Realism OKO | Functional OKO   
| Status Decision: Prototyping Testing Undecided Decided
| Stability  Code, Concept, Interface: Testing Recommended Stable  (see EDDDa6_)
| Importance Code, Concept, Interface: Essential Immutable         (see EDDDa6_)
| Workflow Next  : DesignReview Implement                          (see EDDDa6_)
 




ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by Laurence Loewe   on 2014-08-09 version v0r0c1 "Write down first EIR API overview"


.. TODO::  

       * Adjust Semantic Status....
       * Do pre-review consultation(s) with _________________  
       * Review and Grade the Semantics... 
..     * TODO: Adjust Links + commit address!





Introduction 
################################################################################


See Scope. 



General Pattern for all Classes in EIR C++ API 
################################################################################


All these classes define the:: 

    ContentNetwork that is stored in an EIR File and describes a complete
    
        QuestRun   or 
        WorkUnit   that is accessed by a
        
            Worker that can store a
            
                CheckPoint of the current state 
                of (this Worker's local) ContentNetwork 
            
            while working to produce a
            
        Result     or
        Report     that then becomes part of the final
        
    ContentNetwork that is stored in an EIR File as the final QuestRun.
    Ultimately, this ContentNetwork shall also stores all Results 
    (or knowledge of where they are stored; Results not in this release). 
    

All ExecutionStages of the Worker have dedicated functions in these C++ 
Classes that facilitate performing what is needed to execute that stage.

Examples for ExecutionStages: Reading, Parsing, Compiling, Testing, ...
(See April 2014 Evolvix Overview paper Table on VM stages of execution).

What is a class in the C++ API?
================================================================================

 * Each Keyword in Evolvix gets a dedicated C++ API ContentClass
 * Fundamental concepts like "Expression" and "OperatorBinary" etc 
   may get base classes.



Everything is an Expression
================================================================================

Going back to Aldor's design and related functional Ideas:

    Everything in Evolvix is Expressed. 
    i.e. is an Expression or 
    i.e. implemented as if it was an Expression.

Examples:
    * Simple Elementary Algebra Expressions:    (2+54*3/(1+4))
    * Equations and Relations are Expressions that return a KUP value
      and have Costs and Limits for their Evaluation Execution:
      a = b+c !L are just different operator precedences and return types
    * Expressions declaring a Function Interface/Requirement/Guarantee 
      return an indicator on if this is legal to add or if this is nonsense.
      Why might this not be legal? Eg. declare a function that clashes with
      another one that does not allow overloading... Return False if test 
    *  
      
      
Expressions exist in the following ExpressionForms that can be seen as 
Types of Expressions (:Expression:Basic)     

Expressions ultimately either

**Define**      
    Stores  Definition for Calling elsewhere
    
**Transform**   
    Change Definition for Calling elsewhere  (substituting x by y...)

**Do**          
    Call Definition (with parameters, and variable capture and 
    half-executed waiting for finish...) for Execution elsewhere
    
**Assign**      
    Stores  Something under a new name.

**Group**       
    Stores  individual Content together, so it can be used as a Group.
    
    
    
    
List of expressions
-----------------------    
    
    
Define    * Form: ExpressionBasic         = anything parseable: in Source indicates Literal Content = DigitSequence, UnicodeSequence, Identifier, Punctuation, Bracket, Whitespace, ControlSymbol, ByteSequence (see EDDDb99 and Lexer SymbolTypes ,   eventually expand to add UnicodeDigitSequence, UnicodeIdentifier, UnicodePunctuation, UnicodeBracket, UnicodeWhitespace, UnicodeControlSymbol)
Define    * Form: ExpressionNumber        = a number recognized by Parser = in Source indicates that this Expression returns the number specified   (initially: has NumberAsText and Type => call the overloaded cpp fns to get the corresponding C++ Number of the right type. )
Define    * Form: ExpressionText          = a text recognized by parser = in Source indicates that this Expression returns the texttype specified (initially: has Text (UniCode UTF-8) and Type => call the overloaded cpp fns to get the corresponding C++ string guaranteed to be the right type. )

 Do   * Form: ExpressionCall          = a link or fn/contract/etc or any call recognized by parser as such (includes all parameters that maybe included prefix or postfix)= in Source indicates that this Expression is to be called in this Context.
        
Do            ExpressionCallFunction
Do            ExpressionCallContract
Do            ExpressionCallSentence
Do            ExpressionCallAnonymous  = call lambda...
Do            ExpressionCall...


Define            * Form: ExpressionInterface     = Defines a fn interface recognized by parser = in Source indicates the existence of an ExpressionFunction with this Interface in this Context but details are anywhere in the Source
                        may include ContractCall with conditions or references to external Requirements or Gurarantees (= like fn calls to conditions...)
        
Define            * Form: ExpressionContract      = Defines collection of req or guarant application to a fn as recognized by parser; can define the req/grnt or point to externals = Apply Requirement or Guarantee to an Interface or a Function or a Method.
                                                                                        Deletable            Probably the next two are Independently:    (but I considered Maybe part of Interface? Maybe part of ExpressionContract? )
                                                                                        Deletable            Advantage of independent Requirements and Guarantees: Use Standard Forms to combine conditions that come from a library...?
Define            * Form: ExpressionRequirement   = Defines a single fn... requirement recognized by parser = in Source indicates that this Expression requires that the bool Conditions listed as Requirement must be met EVERYTIME the Expr is called (unless the caller is willing to accept risks).     
Define            * Form: ExpressionGuarantee     = Defines a single fn... guarantee  recognized by parser = in Source states that every execution of this Expression guarantees that the bool Conditions specified are met.
        
Define            * Form: ExpressionFunctionCore  = Defines a fn... with Core = body , but NO Interface , No contracts  recognized by parser = in Source that provides a unified dispatcher for all methods or ist the method CodeBlock that returns the answer
Define            * Form: ExpressionFunctionFull  = Defines a fn... with body + Interface + contracts + Methods recognized by parser = in Source that provides a unified interface for all methods (= MethodConstructs that implement this Function)
                                                Expression Functions come with a default method (which either implements the only method)
                                                or selects the right ExpressionMethod to be called (statically, dynamically or which ever way... compiler controls the execution...)
        
 Define           * Form: ExpressionMethod        = Defines a CodeBlock that executes a Method associated with the Fn referenced - in Source provides a sequence of ExpressionCalls that take all Input provided and produces all Output required; Cannot be called except through FunctionConstruct.
Group Define Do          * Form: ExpressionCodeBlock     = Any Sequentially executed block of code, can have many BasicBlock of Code 
Group Define Do          * Form: ExpressionCodeBlockBasic     =  1 entry, 1 exit
Group Define Do          * Form: ExpressionCodeBranch     =  1 entry, 2 or many exits, depending on type of branch  (can be:  BranchIfThenElse, BranchSwitchCase, BranchFiniteAutomaton, ...)
Group Define Do          * Form: ExpressionCodeRepeat     =  1 entry, 1 exit, but various loops + parallel computing options.... (can be:  RepeatForEach, RepeatUntil, RepeatWhile, ...)
    
Do    * Form: ExpressionSentence     =  full call of a function, that belongs to Subject and has objects as parameters
Do    * Form: ExpressionSubject     =   list of subject names is enough == 1 or more subjects that have to have all verbs
Do    * Form: ExpressionVerb    =       list of fn names may be enough if calling convention is trivial; else specify calling convention...   ==  1 or more verbs that are all executed in the sequence given for all subjects with all objects
Do    * Form: ExpressionObject    =     list of names is NOT enough!  MUST specify Roles (= Parameters) to avoid unreadability.... (compiler can get rid of code) 0 or more objects that are all handed to each function that is executed.
                             
Group    * Form: ExpressionList          = Can be Subject/Verb/Object or any other list...                    
                             
                                                                 Use ExpressionList in stead of the following:                                                   
                                                                                * Form: ExpressionSubjectList     =  = as above, only list of Subjects (= ordered sequence for execution???)
                                                                                * Form: ExpressionVerbList    =    
                                                                                * Form: ExpressionObjectList    =    
                 Object = Parameter = .Item ..Role combination
    KEY RULE::   Object ::== NP of Item + RP RolePhrase*  (if missing, then assume that a default has been defined by the Function Interface)
    * Form: ExpressionVerbPhrase    =  any non-trivial Verb Specification i.e. expression returning a verb  fn in usable form....
    * Form: ExpressionRolePhrase    =  any non-trivial Role specification that is required for making NPs into Objects  
    * Form: ExpressionNounPhrase    =  any non-trivial Item that can be part of a Subject or Object specification. 
       
      
ExpressionFunction      
      
      
      
***EVERY Expression has ALL the following ExpressionFragments ***
(Unless the compiler removes them when transforming into a more efficient
expression just for computing speed, as it is clear that some of these are not
needed):



EVERY Symbol Must have this....

    *   Tag             List of all tags that ARE APPLIED to this Expression (is not the List of BEST Tags that exist!)
    *   Keyword         List of all Keywords AS UsedInSource in order used  NOT List of all BEST Keywords (can be added to the :Type of the Expression, but is special since used in Source)
    *   UserIndex   
    *   Name            BEST Names Info List in Dialects... DEFINED Here
    *   OneLineSummary  BEST Info DEFINED Here (or pointing to here from some "InfoBlockMain" in other file, using Names...)
    *   InfoDetails     BEST Info DEFINED Here (or pointing to here from some "InfoBlockMain" in other file, using Names...)
    *   LinkTarget      BEST Names List of Target LinkNames that can be used to call this expression
    *   R
    
    
    Semantic State tests are Semantic Proofs of compilers, Prolog, Predicate logic or similar. No probabilities here...
    KUP has no proofs only probabilities.... ; assesses probability that the proofs are right....
          
          
For each Fragment above, store the Front/Back/End position OR some count of the position of the Fragment in the Source code.??? or store line + pos in file...???          
      
      
KUP Values:
    
    *   Quantify Knowledge, Uncertainty and Probability (KUP)
    *   Store as Float64 and interpret as P value. 


Expressions are grouped into Constructs
================================================================================

    *   Each Construct must define ONE default Expression it returns 
        if called in an Expression without parameters.
        This default Expression must also accept all Input/Parameters/Roles
        that may be passed on to that function, when called (else error). 
    *   Each Construct must return a list of all its Content Constructs
        if called in OperatorChains like .Construct.SubConstruct.SubSubConstruct 
        so it becomes easy to access Expressions nested in Constructs.
    *   All Expressions that are not the DefaultExpression of this Construct
        become ZoomedInConstructs with the Name of those Expressions and that are
        stored in the ZoomedOutConstruct.


2014-09 Short-Term  List of Messages +  Classes in EIR C++ API -------  Short-term....
################################################################################

EIR now needs the following classes:


C++  Class                      wraps           ProtoBuff Message

QuestRun                        wraps           QuestRun_Message

        

        
ExpressionListMemory            wraps           ExpressionListMemory_Message
  ExpressionList                wraps             ExpressionList_Message
    Expression                  wraps               Expression_Message
      Expression Fragment       wraps                 ExpressionFragment_Message



Symbol                          wraps            Symbol_Message




   #### no
    Interface
    Requirement
    Guarantee
    CodeBlock...
    Function.... (see above)
    Binary
    UnaryPrefix
    Assignment
    
Equation
Relation    (inequalities or databases??)
Distribution



QuestRun
    Cost            // may be defined by context...
    Limit
    Identity
    InfoBlockMain

Model               Reserved: 0 = Invalid, 1 = "GlobalDefaultModel";  As Needed:  2,3,4... are specific named constructs
    Action
        ActionZone
            ActionEvent
                ActionEventFragment
        
        Does the RandomTimeChangeRepresentation change the following bits?        
        Action_Rate           = Directest multiply into MAA. And everybody does it.                 Default=1    assume same :["1 Event/TimeUnit"] 
        Action_DoublingTime  !L make conversions automatically to Rate assume same :["TimeUnit"]    Default=Inf = Rate = 1
        Action_HalflifeTime  !L make conversions automatically to Rate assume same :["TimeUnit"]    Default=Inf = Rate = 1     
        Action_WaitingTime  (Mean = implicit, we don't add mean to Doubling time either) assume same :["TimeUnit"]    Default=1 = 1/1 at Rate 1
                   !L = expected waiting time between events = mean of exponential distribution  = http://en.wikipedia.org/wiki/Exponential_distribution  
                    No Needed: ActionScale         !L = 1/Rate  see http://en.wikipedia.org/wiki/Scale_parameter  == same as Action_WaitingTime!
                
    Part

Query               Reserved: 0 = Invalid, 1 = "GlobalDefaultQuery";  As Needed:  2,3,4... are specific named constructs
    TimeSeries
    
Task                Reserved: 0 = Invalid, 1 = "GlobalDefaultTask";   As Needed:  2,3,4... are specific named constructs
    Simulate
    Analyze
    Plot
    Search...
    
    Simulation Deterministic  of Model x Answering QueryName
    
Report              Reserved: 0 = Invalid, 1 = "GlobalDefaultReport"; As Needed:  2,3,4... are specific named constructs

Data =          stateful Construct of ANYTHING (input, output, code, whatever...) just to have a place to put unnamed "other". 
Construct           Reserved: 0 = Invalid, 1 = "Data" = GlobalDefaultConstruct; As Needed:  2,3,4... are specific named constructs  Contain Data Now...
        anything in Construct and Data...

Result  == IMMUTABLE WRITE ONLY ONCE             Reserved: 0 = Invalid, 1 = "GlobalDefaultResult", eg, of a Global Default Task; As Needed:  2,3,4... are specific named constructs

Infoblock
Input  = not changeable
Output = Immutable WORM
Error
Warning


Initial         Initiazlize....
Complete        Terminate















List of all Classes in EIR C++ API     --- Long-term to review....
################################################################################

EIR now needs the following classes:


Construct               replaces global Data...
Expression
    Interface
    Requirement
    Guarantee
    CodeBlock...
    Function.... (see above)
    Binary
    UnaryPrefix
    Assignment
    
Equation
Relation    (inequalities or databases??)
Distribution



QuestRun
    Cost            // may be defined by context...
    Limit
    Identity
    InfoBlockMain

Model               Reserved: 0 = Invalid, 1 = "GlobalDefaultModel";  As Needed:  2,3,4... are specific named constructs
    Action
        ActionZone
            ActionEvent
                ActionEventFragment
        
        Does the RandomTimeChangeRepresentation change the following bits?        
        Action_Rate           = Directest multiply into MAA. And everybody does it.                 Default=1    assume same :["1 Event/TimeUnit"] 
        Action_DoublingTime  !L make conversions automatically to Rate assume same :["TimeUnit"]    Default=Inf = Rate = 1
        Action_HalflifeTime  !L make conversions automatically to Rate assume same :["TimeUnit"]    Default=Inf = Rate = 1     
        Action_WaitingTime  (Mean = implicit, we don't add mean to Doubling time either) assume same :["TimeUnit"]    Default=1 = 1/1 at Rate 1
                   !L = expected waiting time between events = mean of exponential distribution  = http://en.wikipedia.org/wiki/Exponential_distribution  
                    No Needed: ActionScale         !L = 1/Rate  see http://en.wikipedia.org/wiki/Scale_parameter  == same as Action_WaitingTime!
                
    Part

Query               Reserved: 0 = Invalid, 1 = "GlobalDefaultQuery";  As Needed:  2,3,4... are specific named constructs
    TimeSeries
    
Task                Reserved: 0 = Invalid, 1 = "GlobalDefaultTask";   As Needed:  2,3,4... are specific named constructs
    Simulate
    Analyze
    Plot
    Search...
    
    Simulation Deterministic  of Model x Answering QueryName
    
Report              Reserved: 0 = Invalid, 1 = "GlobalDefaultReport"; As Needed:  2,3,4... are specific named constructs

Data =          stateful Construct of ANYTHING (input, output, code, whatever...) just to have a place to put unnamed "other". 
Construct           Reserved: 0 = Invalid, 1 = "Data" = GlobalDefaultConstruct; As Needed:  2,3,4... are specific named constructs  Contain Data Now...
        anything in Construct and Data...

Result  == IMMUTABLE WRITE ONLY ONCE             Reserved: 0 = Invalid, 1 = "GlobalDefaultResult", eg, of a Global Default Task; As Needed:  2,3,4... are specific named constructs

Infoblock
Input  = not changeable
Output = Immutable WORM
Error
Warning


Initial         Initiazlize....
Complete        Terminate

















Appendix
################################################################################


Document History
================================================================================

ChangeLog of Older Entries

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by Laurence Loewe   on 2014-08-09 version v0r0c1 "Write down first EIR API overview"


________________________________________________________________________________


Delete all below when finalizing for review.


Most Documents will have some appendix with more involved Details that
should be kept out of the way. 

Here we use this to store formatting details for fast copy and pasting,
some of them specific to the use of reST in Evolvix.


Use Evolvix Standard Text Headings 
################################################################################

For a unified appearance of Headings in Evolvix Documentation we recommend 
the following order for Symbols to be used for Headings with deepening
sublevel nesting  (see EDDDb32-TextHeadings.rst):

  +---Main Nesting----+  +---Rare Nesting--------+  +--Transition---+
      # = -                  : .                       _


Choose the Nesting of your Heading and copy the corresponding of these lines
for quickly generating the corresponding heading:

################################################################################
================================================================================
--------------------------------------------------------------------------------
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
................................................................................
________________________________________________________________________________

The last one was a transition line.

You MUST use these consistently and cannot skip a level. For Examples see
``Documentation/DesignDocs/_Start_Here/Evolvix_DesignDocs_Quickstart.rst``
and for more background see EDDDb32_, especially if you need more headers.


How to document the Maturity of a Section in an EDD
================================================================================

If a more compact representation is desired, you can use 1-few lines like:

| Maturity: Edit KO | Status HasPotential | Stability Local Experimental | Importance MaybeHigh  

or (other similar lines; feel free to add yours here and commit them as long as you don't take other's peoples lines away)

| Maturity: Edit OKO | Status Testing | Stability Interface Recommended | Importance LongTerm VeryHigh  
| YourLine  could be here....

________________________________________________________________________________

All MaturityLines above select from the COMPLETE list of options given below 
(same as in header of File, only layout is different; keep complete!):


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




Documentation Links for reStructuredText (reST)
================================================================================

A list of all DesignDocs is here: `Index/AllAssigned_DesignDoc_Identifiers.rst`_

Official reStructuredText Documentation:

*  See ``Documentation/DesignDocs/_Start_Here/Evolvix_DesignDocs_Quickstart.rst``
   for how to get started writing documentation for Evolvix.
* `Quick Reference <http://docutils.sourceforge.net/docs/user/rst/quickref.html>`_ 
* `reStructuredText Homepage <http://docutils.sourceforge.net/rst.html>`_
* `reStructuredText Specification <http://docutils.sourceforge.net/docs/ref/rst/restructuredtext.html>`_

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html

Documentation examples: 

* The Template that started this document: http://llvm.org/docs/SphinxQuickstartTemplate.html 
* A really nice Example that showcases what reST can do: http://matplotlib.org/sampledoc/
* Another style guide that may present some useful formats: http://docs.plone.org/about/styleguide.html
    


