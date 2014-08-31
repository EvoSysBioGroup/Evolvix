|  _`EDDDc409`                                   = brief stable EDD link target 
|  _`EDDDc409-EIR-Symbol-Data`                              = explicit stable EDD link target

################################################################################
EIR Symbol Data Structures and Semantics Definition Details 
################################################################################


Laurence Loewe

In Scope 
    Full authoritative description that defines all the possibilities that
    Symbols enable. Symbols are built by sequences of 64bit integer Symbol
    Word IDs, that are interpreted in special ways by convention.
    This doc describes the low-level convention of how Symbol_IDs are stored. 
    Linked to API Implementation at EDDDc410-EIR-API-Symbol_
    This EDDD defines the CompactType HDF5 and MessageType Protobuff 
    data structures for EIR Symbols that carry everything else.
    
Out of Scope 
    The C++ or Evolvix API for accessing Symbols (which are important to
    encapsulate Users from the complexity of handling these formats.
    
RevisionInfo:
| Filename       : EDDDc409-EIR-Symbol-Data.rst                  (see EDDDb31_ )
| Date           : 2014-08-06                                    (see EDDDb32_ )
| EditIntegrity  : KO                                            (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra1Ca1                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra0Ca1 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
| IntegrityTotal      : KO  All these are needed (!)             (see EDDDa4_  )
|   ..Semantic        : KO                                       (see EDDDa4_  )
|   ..Proof           : KO                                       (see EDDDa4_  )
|   ..Math            : KO                                       (see EDDDa4_  )
|   ..Realism         : KO                                       (see EDDDa4_  )
|   ..Functional      : KO                                       (see EDDDa4_  )
|   ..Numeric         : KO  // needed for int storage...         (see EDDDa4_  )
|   ..Data            : KO                                       (see EDDDa4_  )
|   ..Measure         : KO  ???                                     (see EDDDa4_  )

| Status Idea         : Testing                                  (see EDDDa6_  )
| Status Decision     : IsDeveloping              (all Tags apply see EDDDa6_  )
| Stability  Code, Concept, Interface: Testing Recommended Stable  (see EDDDa6_)
| Importance Code, Concept, Interface: Essential VeryLongTerm      (see EDDDa6_)

| Workflow NextStep   : Incubate Consulting DesignReview Implement 
|                       (TODO see Jira workflow ...)  




ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by AuthorName   on 2014-08-06 version v0r1c1 "Got started by moving older material into this from Design papers and notes etc."


.. TODO::  

     * Move over all Design paper GiantPostits
     * Move over the SymbolID Power points
     * Move over the SymbolsID tables in EIR...
     * Move over anything else...
     * Check against robust syntax.
     
..     * Do pre-review consultation(s) with __??? Jeff Ballard? Miron? Jignesh? Michael? 
..     * Review and grading 
..     * TODO: Adjust Links + commit address!





Introduction 
################################################################################

Describe everything about Symbols here, at the lowest implementation details
level. Key corner points are:

    * Symbols are NOT accessible directly from Evolvix. ???
      (Do not allow to write directly to any SymbolWordID!!! That would allow
      Pointer arithmetic....)
      
    * All access to Symbol information MUST go through an API that checks 
      what could possibly be legal code and use. 
    
    * The collection of all Symbols of an EIR File are always implemented as  
    
        *   a sequence of unsigned integers of the Type :SymbolWordID, 
            where the details of that type and sequence are defined below.
            
        *   a very large *chunked*, 1-Dimensional HDF5 DataSet.
            The index in this DataSet is the 
                SymbolWord_ID 
            of the MainHeader of the Symbol, and is also called 
                Symbol_ID. 
            The dataset must be chunked, as this is the most efficient 
            way of storing it. 
            
        *   Do NOT assume anything about the size of these symbols.
            The size can vary in principle (to save RAM for smaller 
            spaces, where as the biggest problem is that the big ones are hard. 
      
      *     NO CODE MUST EVER ASSUME THAT SYMBOLS OR SYMBOLWORDS HAVE ANY
            PARTICULAR FIXED SIZE. 
            ALWAYS Call a (possibly at compile time, or else dynamic) number
            that could be set by a Quest to limit the use of RAM.
          
          
      *     CompactDataTypes in Evol all have their Symbol ID...
      



Have 2 implementations of Symbol??? (and just Protobuf to get started...?): 

    *   HDF5    (most efficient..., certainly when it comes to large size...)
    *   Protobuff   (might be enough for small ones....)
    *   C++ access Class (Read/Write)
    *   JavaScript (only Read, no write allowed!)
    *   Evolvix can read, but not write this either (directly). 






------ Copied as IS from File 9 July 2014 (SymbolNode-HDF5_V1)



// File: SymbolNode-HDF5



// CompactTypes of SymbolNodes
//
// Name Fragments:  ************************************************************
//  - Symbol                    = the core interest here
//  - Node                      = denotes that this datastructure is 
//                                1 node of this symbol
//  - Speed                     = Access speed to this node: 
//                                Design is optimized to be one of:
//    *  Fast       = Only the most important info; 
//                    keep small to save cache lines
//    *  Slow       = Everything else that is not that urgent is kept away here.
//  - PositionOfNodeInSymbol    =  Indicates which access pattern is needed
//    *  Head       = Start of it all with main header
//    *  Tail       = Expansion place as needed if Symbol Construct grows.
//  - Consistency               = Original or CacheCopy
//    *  (nothing)  = Original data
//    *  Cache      = Cache copy that might be out of date as it is managed 
//                    by another machine (can update on request). 
//
// Fragments above yield the following names (where each node must indicate which it is:
// (Fast and Slow have the same CTID of Fast SymbolID)

// CTID 1 = SymbolNodeFastHead          = SymbolID points to header of this.
// CTID 1 = SymbolNodeFastTail          = In case the fast content must grow.
// CTID 2 = SymbolNodeSlowTail          = All slow symbol info is only in tails. 

// CTID 3 = SymbolNodeFastHeadCache     = referenced from SymbolID for updates.
// CTID 3 = SymbolNodeFastTailCache    
// CTID 4 = SymbolNodeSlowTailCache  



4bit SymbolNodeTypeID
    - Speed_Fast = true
    - Speed_Slow = true
    - PositionOfNodeInSymbol_Head = false. 
    - PositionOfNodeInSymbol_Tail = false. 



closed or not for extensions.

2bit Memory Management color??
    - 


///////////////
//
//    SymbolNodeFastHead   
// 
//    All others are equally equipped, except for some header bits.
//


Header:

    1bit 
    -   IsHeaderFast






     Mutability
     2bits for the following 4 states.
     -   IsConstant              = false;    // Default: cannot ever write everything in Symbol (only compiler can!)
     -   IsImmutable             = true;     // Currently ONLY support for immutability; Do state later...
     -   IsStateful              = false;    //  Not yet....
     -   IsTempLocked            = false;   Temporarily locked FOR EVERYONE, but otherwise Stateful. 
                                            ????? Could be only certain parts, using specification syntax to ...
                                            ( what is locked?? only the reference, or also the content, or many refs or not...)
     Messages
     2bits for quick checks of associated messages. 
     -   NoMessages
     -   HasInfoMessages
     -   HasWarnings
     -   HasErrors
     
     
     AccessControl
     1bits for access control in 4 states:
     -   NoAccessControl         = true ;     // Get started.
     -   IsAccessControlled      = false;     // if yes, then some other datastructure (TBD) must exist to store the details. 
                                              //  Such details include whether read/write / etc is allowed.
                                              //  ==> No need to support these: 
                                                    IsWriteProtected        = false;    // Such Protection is only temporary...Default: can write everything in Symbol
                                                    IsReadAccessProtected = false; // Default: world readable, else needs Auth
                                              //  The ones above make no sense. What write protection?


    Visibility
    1bit for visibility... a la finder. 
        IsVisible               = default visibility for main users (like the ".Filename" invisibility in OSX)
        IsInvisible             = true;     // Default: visible; can turn invisible.
    
    Enum over these Alternatives:
        IsNoExpression              //=== See Early Parser - epsilon theory: we must have a way to handle NULL there too...
        IsAnyExpression             // == just any sequence of Expression_Fragment_Messages qualifies. Doesn't have to make sense
        IsExpression                //=== is general experesion only .. all others are specific... Everything is an expression.
        IsBasicContent              // == Literals in parser...
        IsFunctionCall              // Each Fn call must have a symbol... The bit in the code where a function is called...
        IsFunctionInterface         // could be method? could be with or without contracts...
        IsFunctionImplementatiton    // == Method... 
    
    
    
    IsManagedByDelayedFunctionCall = false; // Set this if the whole symbol is inside a lamda function or closure. Set the same flag for all lower 
        level symbols as well. ==> memory manager does not need to worry now.
    
    2bits for Memory Management...(see ppt slide)
    
    
    2bits for Callback. 
        IsNotMonitored                  // No callbacks.
        IsMonitoredByCallbacks          // ANY call backs exist... Should the most important ones be in the header???
                    // probably yes, to ensure they are fast.... 
                    IsMonitoredByWriteNewCallback   // only call, when new is written
                    IsMonitoredByWriteOldCallback   // only call when?? 
                    IsMonitoredByChangeCallback     // only call when change
                    IsMonitoredByReadCallback (?)   // does any callback function exist in this symbol, so that any write change conditions a callback to a function that does something meaningful with the knowledge of change.
                    IsMonitoredByMemoryScarcityCallback     // running out of memory?
                    IsMonitoredByFileAccessCallback         // make sure this is called, whenever this accesses any file.... (can probably be slow...)
        MonitorDirectContent too.... // change container or content... 
    
    
    
The following Header Flags exist for each Symbol Feature Type XYZ (eg Context):   

// FlagValue  FlagName                              ExtraCounters in Header of
//                                                  Fast (Fixed)  Slow (Fixed) 

//  0   Symbol_Has_XYZ_IDs_Nowhere  // absent       0                0

//  1   Symbol_Has_XYZ_IDs_1inFastFixed_0inSlowFixed_Node   
//  2   Symbol_Has_XYZ_IDs_0inFastFixed_1inSlowFixed_Node   
//  3   Symbol_Has_XYZ_IDs_1inFastFixed_1inSlowFixed_Node   

//  4   Symbol_Has_XYZ_IDs_1inFastFixed_NinSlowFixed_Node   
//  5   Symbol_Has_XYZ_IDs_NinFastFixed_NinSlowFixed_Node   
//  6   Symbol_Has_XYZ_IDs_NinFastFixed_0inSlowFixed_Node   
//  7   Symbol_Has_XYZ_IDs_1inFastFixed_NinSlowMultiTail_Node   
//  8   Symbol_Has_XYZ_IDs_NinFastFixed_NinSlowMultiTail_Node   
//  9   Symbol_Has_XYZ_IDs_NinFastMultiTail_NinSlowMultiTail_Node   

//  Fill up the remaining 16 values in 4bits with useful info. 
//  e.g. e.g. Read - Write protection for this type of symbol...


All 16 (or so) values above will be needed for EACH of the following
Symbol Features (missing is only the header word):


    Symbol Feature List  
    -------------------
    
    (all are 64bit unsigned ints)
    
    SymbolValidHeadNext                 // Link to neighbors
    SymbolValidHeadLast
    
    NodeHead_ID                         // link to all Tails and head
    NodeFast_TailNext_ID
    NodeFast_TailLast_ID
    
    NodeSlow_TailNext_ID
    NodeSlow_TailLast_ID
     
    NodeSize (for each Feature in each Node) ...
    
    
    
    
    Symbol_Array_for_Type       
    
    Symbol_Context_Array      
    
    Symbol_SemanticState_Array   
    
    Symbol_Code_Array    
    
    Symbol_Tags_Array    
    
    Symbol_Dictionary_Array    
    
    Symbol_Array_for_Content_MemoryID   32bit CTID, 32bit CMID, 64 bit CCID       
    
    Symbol_Array_for_Content_Range_MemoryID
    
    Symbol_Array_for_Content_SymbolID
    
    Symbol_Array_for_Integer_Small            // below some big limit of CCID
    
    Symbol_Array_for_Proofs_Probabilities_Uncertainties
    
    Symbol_Array_for_Message_Report 
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       
    
    Symbol_Array_for_Type       

    
    
------ Copied as IS from File 9 July 2014 (SymbolNode-HDF5_V1)
    












How to document the Maturity of a Section in an EDD
================================================================================

If a more compact representation is desired, you can use 1-few lines like:

| Maturity: Edit KO | Status Incoming | Stability Local | Importance IncomingNew MaybeHigh 

Selected from the options given below in the Appendix.






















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




Appendix
################################################################################


Document History
================================================================================

ChangeLog of Older Entries

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by AuthorName   on 2014-00-00 version v0r0c1 "Brief_comment_on_what_was_done_to_get_started"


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
    


