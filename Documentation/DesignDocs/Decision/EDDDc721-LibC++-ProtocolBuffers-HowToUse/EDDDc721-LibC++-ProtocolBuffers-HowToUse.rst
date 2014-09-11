|  _`EDDDc721`                                   = brief stable EDD link target 
|  _`EDDDc721-LibC++-ProtocolBuffers-HowToUse`                              = explicit stable EDD link target

.. DELETE Below THIS LINE until you see a similar Line DELETE Below THIS LINE DELETE Below THIS LINE DELETE Below THIS LINE 
 
 
################################################################################
EDDDc721-LibC++-ProtocolBuffers-HowToUse
################################################################################


AuthorsList_____For_Instructions_see_EDDDa1_

In Scope 
    Provide_a_generic_EDD_form_for_speeding_up_allocation_of_new_DesignDocs.
    
Out of Scope 
    Pre_fill_with_info_for_any_specific_EDD.
    
RevisionInfo:
| Filename       : __EDD_Empty.rst                               (see EDDDb31_ )
| Date           : 2014-00-00                                    (see EDDDb32_ )
| EditIntegrity  : KO                                            (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra0Ca1                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra0Ca1 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
|                       Delete the following lines to adapt to your use case
| IntegrityTotal      : KO                                       (see EDDDa4_  )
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
| Importance Tags     : Undefined=0 Exists=1 Instant=2 ShortTerm=3 MediumTerm=4
|   LongTerm=5 VeryLongTerm=6 Immutable=7 IncomingNew=8 SeaOfIdeas=9 
|   DecidedAgainst=10 PriorityMin=11 9bit..30bit PriorityMax=31 Essential=32
    
| Workflow NextStep   : Undefined New Plan Incubate Consulting   (see EDDDa6_  )
      DesignReview Implement Documenting CodeReview (TODO see Jira workflow ...)  


Ways to shorten the sections above:

| Maturity       : Edit OKO | Semantic OKO | Realism OKO   
| Status Decision: InProduction Testing Undecided Decided
| Status Idea    : RealSuccess IsLimited IsComplicated IsTricky
| All Stability  : Undefined Local Experimental                    (see EDDDa6_)
| All Stability  : Testing Recommended Stable                      (see EDDDa6_)
| All Importance : Essential VeryLongTerm                          (see EDDDa6_)
| Stability  Code, Concept, Interface: Testing Recommended Stable  (see EDDDa6_)
| Importance Code, Concept, Interface: Essential LongTerm          (see EDDDa6_)




ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by AuthorName   on 2014-00-00 version v0r0c1 "Brief_comment_on_what_was_done_to_get_started"


.. TODO::  

..     * List all TODOs here.
..     * Get stable EDD Identifier approved
..     * Do pre-review consultation(s) with _________________ 
..     * Review and grading 
..     * TODO: Adjust Links + commit address!
..     * Deletable Comment on using TODO lists: 
         Remove leading ".." to activate items. You can add such TODOs everywhere.





Introduction 
################################################################################







            Explains how to use Protobuff in Evolvix
            
            
            
            
            
            
            
            1. Respect the TagNumbers:
            
            
            
Quote from the Protobuff-Manual by Google:
            
    As you can see, each field in the message definition has a unique numbered tag. 
    These tags are used to identify your fields in the message binary format, 
    and should not be changed once your message type is in use. Note that tags 
    with values in the range 1 through 15 take one byte to encode, including the 
    identifying number and the field's type (you can find out more about this in 
    Protocol Buffer Encoding). Tags in the range 16 through 2047 take two bytes. 
    So you should reserve the tags 1 through 15 for very frequently occurring 
    message elements. Remember to leave some room for frequently occurring 
    elements that might be added in the future.
    
    The smallest tag number you can specify is 1, and the largest is 2^29 - 1, 
    or 536,870,911. You also cannot use the numbers 19000 though 19999 (
    
          -  FieldDescriptor::kFirstReservedNumber through 
          -  FieldDescriptor::kLastReservedNumber
            
    ), as they are reserved for the Protocol Buffers implementation - 
    the protocol buffer compiler will complain if you use one of these 
    reserved numbers in your .proto.




Summary of Tag Numbers in ProtoBuff
--------------------------------------------------------------------------------    

    1 - 15 
        For superfast and frequent use: take only one byte to encode.
        Reserve the tags 1 through 15 for very frequently occurring 
        message elements. Remember to leave some room for frequently occurring 
        elements that might be added in the future.
        
        Here are some reservations recommended in that group fro Evolvix:
        
        No need to specify the absence of a field; ProtoBuff does that
        by indicating there is nothing there by other means.
        
    1   SemanticState_ID_Enumeration_Message
        Important Compiler Status flag 
        
    16 - 2047 
        take two bytes and are hence faster than bigger bytes.

    19000 - 19999
        Reserved for ProtocolBuffers Internal Use.
        FieldDescriptor::kFirstReservedNumber through 
        FieldDescriptor::kLastReservedNumber
        

    536 870 911
        = 2^29 - 1, the largest tag number that can be specified (hard limit)

See EDDDc721-LibC++-ProtocolBuffers-HowToUse for more details and the 
Authoritative version.





Summary of Enum Numbers in ProtoBuff
--------------------------------------------------------------------------------    

    Whatever the name of an EnumDef , they shall end with 
        "..._EnumMsg" or
        "..._EnumerationMessage"
        

    Maximal Enum Values == 2^31 bit = 2billion...:
        Do not use Negative (are possible, but inefficient)
        Reserved the following Enum Items (=Phantom-Types) throughout all
        Evolvix Messages, CompactTypes, Enumerations:
        
        
                Invalid         = 0 ; // All map to the same ID...
                Valid           = 1 ; //  
                
                Type_is_KO      = 0 ; // Invalid == False == HasTooManyErrors...
                Type_is_OK      = 1 ; // Valid   == Consistent   == True  == AllPerfect, No need to spell out; details are stored elsewhere ...
                Type_is_OKO     = 2 ; // Between OK and KO; hard to decide; Inconsistent Conflicting Integrity Info.
                
                Type_is_Unknown = 3 ; // = Undefined = Could be AnyType, or known Type or Invalid
                AnyType         = 4 ; // Known to be AnyType
        
                DefaultType     = 5 ; 
                    // Important for later extensions, where older messages will be assumed to have this value.
        
                
                // Main Enum here...
        
                
                // No LastEnum Needed for Iterations, as
                // ProtoBuff allows Iterations for all Enums
                // Max Enum = 2^31 bit.
                
        
        
        Enumerator constants must be in the range of a 32-bit integer. 
        Since enum values use varint encoding on the wire, negative values are 
        inefficient and thus not recommended. You can define enums within a message 
        definition, as in the above example, or outside – these enums can be reused 
        in any message definition in your .proto file. You can also use an enum type 
        declared in one message as the type of a field in a different message, 
        using the syntax MessageType.EnumType.



Recommended Field Rules for Evolvix Messages in ProtoBuff
--------------------------------------------------------------------------------    

Only Use:

    optional        Don't use Required. 
        a well-formed message can have zero or one of this field (but not more than one).
        Required Is Forever You should be very careful about marking fields as required. 
        If at some point you wish to stop writing or sending a required field, it will 
        be problematic to change the field to an optional field – old readers will 
        consider messages without this field to be incomplete and may reject or drop 
        them unintentionally. You should consider writing application-specific custom 
        validation routines for your buffers instead. Some engineers at Google have 
        come to the conclusion that using required does more harm than good; 
        they prefer to use only optional and repeated. 
        However, this view is not universal.

    
    repeated        with option [packed=true]
        this field can be repeated any number of times (including zero) 
        in a well-formed message. The order of the repeated values will be preserved.
        For historical reasons, repeated fields of basic numeric types aren't 
        encoded as efficiently as they could be. New code should use the 
        special option [packed=true] to get a more efficient encoding. 
        For example:         repeated int32 samples = 4 [packed=true];


    

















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
| Importance Tags     : Undefined Exists Instant ShortTerm MediumTerm 
|   LongTerm  VeryLongTerm  Immutable  IncomingNew  SeaOfIdeas 
|   DecidedAgainst  PriorityMin  9bit..30bit PriorityMax  Essential
| Workflow NextStep   : Undefined New Plan Incubate Consulting   (see EDDDa6_  )
|      DesignReview Implement Documenting CodeReview (TODO see Jira workflow 
|       see EDDDa6_ EDDDa4_ for OKO )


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
    


