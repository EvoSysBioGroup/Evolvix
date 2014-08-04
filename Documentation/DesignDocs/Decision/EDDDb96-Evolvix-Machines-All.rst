|  _`EDDDb96`                                   = brief stable EDD link target 
|  _`EDDDb96-Evolvix-Machines-All`                    = explicit stable EDD link target
################################################################################
Evolvix Machine Types Complete Overview
################################################################################


Laurence Loewe

In Scope         : 
    Define a classification of all Types of Machines in Evolvix and their purpose.
    
Out of Scope     : 
    Implementing anything.
    
        
| Filename       : EDDDb96-Evolvix-Machines-All.rst                     (see EDDDb31_ )
| Date           : 2014-08-03                                    (see EDDDb32_ )
| EditIntegrity  : KO                                            (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra1Ca0                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra1Ca0 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
   
|                       Delete the following lines to adapt to your use case
| IntegrityTotal      : KO                                       (see EDDDa4_  )
|   ..Semantic        : OKO                                       (see EDDDa4_  )
|   ..Realism         : OKO                                       (see EDDDa4_  )
| Status Decision     : Testing                  (all Tags apply see EDDDa6_  )
| Stability Concept   : Recommended                                (see EDDDa6_  )
| Stability Interface : Recommended                      (all apply see EDDDa6_  )
| Importance Concept  : Essential                                (see EDDDa6_  )
| Importance Interface: Essential                      (all apply see EDDDa6_  )
| 
| Workflow            : Undefined                                (see EDDDa6_  )


ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
    Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"

Created  by Laurence Loewe   on 2014-08-03 version v0r1c0 "First draft of Evolvix Machine Nomenclature from paper draft yesterday"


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

There are a large number of VirtualMachines, Processors, Servers, Coordinators
etc in Evolvix and so far it has always been confusing what term to use 
for which type of machine. 

The classification below is intended to resolve that confusion by providing
clear names for the Machines and definitions for what they do.

The names in this doc shall be used throughout the Source code of 
Evolvix and all Packages that implement its Core facilities as well as 
in all Documentation and in the Syntax of Evolvix itself.


All Evolvix Machine Types
################################################################################


| Maturity: Edit OKO | Status Testing | Stability Recommended | Importance Essential 


QuestRunner
Worker
VirtualMachine        full VM
Processor             simple vm
Switch                == inside of a VM Find right Machine

Scheduler       
Collector 
   
PackageManager
Proxy                 Transactions
UserInterface (GUI or REPL)

Server 
    Time 
    File 
    Web 
    RND 
    Storage 
Coordinator           = EvolvixNameServer   == across the globe...
 





+---------------------------------------+--------------------------------------+--------------------------------------+
| Machine Type                          | Input/Output                         | Executes / Purpose / Comments        | 
+=======================================+======================================+======================================+
| QuestRunner                           | QuestSources/QuestReports            | Runs a Quest by calling workers      | 
|                                       |                                      | (was Coordinator)                    | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Worker                                | EIR WorkUnit/EIR Results             | Perform ANY Work in Evolvix Workflow | 
| (binary with EVM inside)              |                                      | Parse, Compile, Compute, Simulate... | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Evolvix Virtual Machine EVM           | Module, EIR / EIR                    | Modules have the Code (stored in EIR)| 
| (all have the full VM API, all stages;| (Module = Execution Unit vs          | EIR stores Code and Data (=Content)  | 
| EVM can call Evolvix, LLVM, JS)       |  Package = Source Code Unit in E.)   | EVMs execute most of what Workers do.| 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Processor                             | FunctionCalls/ExecutedCalls          | * Call Pack to Expression_Message    | 
| (Has : CommandSet, Memory (SSA);      | Expression_CodeBlock_Message         | * Call Process Expression_Message    | 
|  Does: Pack, Process, Execute )       | EIR                                  | * Call Execute Stored CodeBlock      | 
|                                       |                                      | * Exploit Combinatorial Complexity by| 
|                                       |                                      |   executing the Expressions in order.| 
+---------------------------------------+--------------------------------------+--------------------------------------+
| ESwitch                               | EIR File,EIR Modules,EIR Expressions | Sends X to right place for Execution | 
| (different from Network Switch)       | + List of all Workers,VMs,Processors | *Inside* of EVM                      | 
| Knows all Machines in VM that work    | --> Right Symbol_ID, Global_ID...    |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Proxy                                 |   Transaction In/Out                 | Transaction_IDs (Local...Global)     | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| UserInterface                         |  In/Out Messages ...                 | GUI or REPL                          | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Server                                | Request, Answer                      | Be prepared for defined requests     | 
|                                       | Time, File, Web, RND, Storage, ...   | and answer them fast.                |
+---------------------------------------+--------------------------------------+--------------------------------------+
| Coordinator                           | take any EIR and find its home       | using clever hashing...              | 
| = EvolvixNameServer                   |                                      | to do global finding...              | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Scheduler                             | EIR-Task / WorkUnit                  | Schedules WorkUnits to Workers       | 
| Scheduler                             | WorkUnit / Key to Workunit           | Hands off Keys to Collectors         | 
| (Key-Value Remember)                  |                                      |                               | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| Collector                             | Key + Result of WU /                 | * Accept the computed work, check    | 
| (Key-Value Check)                     | HighScores + CheckedResult           |   Integrity, compute highscores      | 
|                                       |                                      | * Use Key from Scheduler             | 
+---------------------------------------+--------------------------------------+--------------------------------------+
| PackageManager                        | Packages, UpdateLists, C++, Evolvix  | PackageInstall or Remove             | 
+---------------------------------------+--------------------------------------+--------------------------------------+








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

| Maturity: Edit KO | Status Experimental | Stability Recommended | Importance High  

as selected from the options given below (same as in header of File, only layout is different):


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
// this still needs to be set, but that is it probably somewhat important...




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
    


