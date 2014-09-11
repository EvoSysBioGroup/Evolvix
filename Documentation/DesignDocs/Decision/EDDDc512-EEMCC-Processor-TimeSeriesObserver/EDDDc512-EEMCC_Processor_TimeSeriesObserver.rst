|  _`EDDDc512`                                   = brief stable EDD link target 
|  _`EDDDc512-EEMCC_Processor_TimeSeriesObserver`                              = explicit stable EDD link target

################################################################################
EDDDc512-EEMCC_Processor_TimeSeriesObserver Calling Convention
################################################################################


Iratxo Flores-Lorca and Laurence Loewe

In Scope 
    Full description of the EEMCC_Processor_TimeSeriesObserver Calling Convention.
    Including all combinations that cause errors in the TimeSeriesObserver ...
    
Out of Scope 
    This just describes the Calling Convention, not the full
    TimeSeriesObserver and also not the Processor_TimeSeriesObserver, which 
    is described in EDDDb93-Processor_TimeSeriesObserver.
    
RevisionInfo:
| Filename       : EDDDc512-EEMCC_Processor_TimeSeriesObserver.rst (see EDDDb31_)                           (see EDDDb31_ )
| Date           : 2014-09-07                                    (see EDDDb32_ )
| EditIntegrity  : KO                                            (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra0Ca1                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra0Ca1 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
| IntegrityTotal      : KO                                       (see EDDDa4_  )
|   ..Semantic        : KO                                       (see EDDDa4_  )
|   ..Proof           : KO                                       (see EDDDa4_  )
|   ..Math            : KO                                       (see EDDDa4_  )
|   ..Realism         : KO                                       (see EDDDa4_  )
|   ..Functional      : KO                                       (see EDDDa4_  )
|   ..Numeric         : KO                                       (see EDDDa4_  )
|   ..Data            : KO                                       (see EDDDa4_  )
|   ..Measure         : KO                                       (see EDDDa4_  )
| Status Idea         : Prototyping Testing                      (see EDDDa6_  )
| Status Decision     : Prototyping Testing       (all Tags apply see EDDDa6_  )
| Stability Code      : Experimental Testing                     (see EDDDa6_  )
| Stability Concept   : Experimental Testing                     (see EDDDa6_  )
| Stability Interface : Experimental Testing                     (all apply see EDDDa6_  )
| Importance Code     : VeryLongTerm ShortTerm MediumTerm        (see EDDDa6_  )
| Importance Concept  : VeryLongTerm                             (see EDDDa6_  )
| Importance Interface: VeryLongTerm                             (all apply see EDDDa6_  )
| Workflow NextStep   : DesignReview Implement Documenting CodeReview   (see EDDDa6_  )



ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by Laurence Loewe on 2014-09-07 version v0r0c1 "Put in place to give Iratxo a place where he can move the TS Calling Convention Code into a final place."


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














        Iratxo,     Start writing here: Describe your calling convention,
                    but use the terms and data structures defined in the
                    new ExpressionMessage as defined in: 
                    
                    EDDDc503-CC-EEMCC-DataStructure



    Full description of the Processor should go here:
    
                    EDDDb93-Processor_TimeSeriesObserver ...





----------------------------

    Decision: 2014-09-08  Iratxo + Laurence:
    
    For this EEMCC :
    
        ExpressionList_Message  ==== TimeSeriesValuesQuery    
            (== 1 TimeSeries ... Syntax construct in the Parser)

----------------------------













See ``Documentation/DesignDocs/_Start_Here/Evolvix_DesignDocs_Quickstart.rst``
for how to get started writing documentation.

This file is a place-holder to facilitate

    * quick install
    * fast to fill out, uniform File headers for DecisionDocs 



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
| Importance Tags     : Undefined Exists Instant ShortTerm MediumTerm 
|   LongTerm  VeryLongTerm  Immutable  IncomingNew  SeaOfIdeas 
|   DecidedAgainst  PriorityMin  9bit..30bit PriorityMax  Essential
| Workflow NextStep   : Undefined New Plan Incubate Consulting   (see EDDDa6_  )
      DesignReview Implement Documenting CodeReview (TODO see Jira workflow 
      see EDDDa6_ EDDDa4_ for OKO )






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
    


