|  _`EDDDb54`                                   = brief stable EDD link target 
|  _`EDDDb54-External-Dependencies-JavaScript-All`                              = explicit stable EDD link target

.. Please Scroll to the great white space at ca line 100-150. Start typing there.
   Ignore the following header (unless you learned how to read it).

################################################################################
EDDDb54-External-Dependencies-JavaScript-All
################################################################################


AuthorsList_____For_Instructions_see_EDDDa1_

In Scope 
    Provide_a_generic_EDD_form_for_speeding_up_allocation_of_new_DesignDocs.
    
Out of Scope 
    Pre_fill_with_info_for_any_specific_EDD.
    
RevisionInfo:
| Filename       : EDDDb54-External-Dependencies-JavaScript-All.rst                               (see EDDDb31_ )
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

Created  by Laurence Loewe   on 2014-09-17 version v0r0c1 "To facilitate recording the decisions form this important discussion"


.. TODO::  

..     * List all TODOs here.
..     * Adjust Header above... 
..     * Review and grading 
..     * TODO: Adjust Links + commit address!
..     * Deletable Comment on using TODO lists: 
         Remove leading ".." to activate items. You can add such TODOs everywhere.





Introduction 
################################################################################











        Start Typing Here....
        
        Don't worry about formatting for now.
        
        Just get started writing.
        
        Commit to your Git space with EDDD Title in commit and KO after its name 
        (unless your texts are ready for reviewing, see EDDDa4_ ).
        
        
        
        If you want to format, 
        stick to 80 characters per line and 
        use instructions on reStructuredText in links at the bottom of file ...
        
        
        Ignore header above
        (unless you already know how to navigate it).




        If you just have raw material that you are happy to commit to the repository 
        please add it below.






















--- Raw Material for this-------------------

LL to Vaibhav and everybody else (email 2014-09-17 excerpts):

Here is a summary on plotting in Evolvix. Some thought already went into preselecting D3 
and related multi-dimensional data extensions (I searched for quite some time over the last year). Here are the links to what I currently consider the best available:

	http://d3js.org
	http://dc-js.github.io/dc.js/
	http://square.github.io/crossfilter/
	https://github.com/dc-js

Ideally, the goal is to find a CallingConvention that allows Evolvix expressions 
to be mapped to Javascript in such a way that this is safe to do and that we can 
call most or all of the library functions in these libraries. That would enable 
Evolvix users to direct the construction of their graphs in JavaScript and would
 be ultimately cool. 

Tanner and I had some early sessions on how this might work, but much needs 
to be done to flesh that out. In the mean time other less elegant solutions 
(e.g. like the stopgap R solution) might help us stay functional.

Any plotting library that would want to be considered at that level will 
have to be very advanced; Maybe there is a Graphical Grammars Plotting 
solution out there that would be worth considering, but last time I checked 
this wasn't available in Javascript and R unfortunately didn't make the long-term 
cut to be at the core of Evolvix for various reasons.






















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
    


