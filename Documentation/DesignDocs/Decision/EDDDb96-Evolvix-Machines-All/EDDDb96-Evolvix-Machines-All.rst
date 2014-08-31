|  _`EDDDb96`                                     = brief stable EDD link target 
|  _`EDDDb96-Evolvix-Machines-All`             = explicit stable EDD link target
################################################################################
Evolvix Machine Types Complete Overview
################################################################################


Laurence Loewe

In Scope         : 
    Define a classification of all Types of Machines in Evolvix and their purpose.
    
Out of Scope     : 
    Implementing anything.
    
RevisionInfo:
| Filename       : EDDDb96-Evolvix-Machines-All.rst              (see EDDDb31_ )
| Date           : 2014-08-07                                    (see EDDDb32_ )
| EditIntegrity  : OKO                                           (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra3Ca0                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra1Ca0 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
| IntegrityTotal      : OKO                                      (see EDDDa4_  )
|   ..Semantic        : OKO                                      (see EDDDa4_  )
|   ..Realism         : OKO                                      (see EDDDa4_  )
| Status Decision     : Testing                   (all Tags apply see EDDDa6_  )
| Stability Concept   : Recommended                              (see EDDDa6_  )
| Stability Interface : Recommended                    (all apply see EDDDa6_  )
| Importance Concept  : Essential                                (see EDDDa6_  )
| Importance Interface: Essential                      (all apply see EDDDa6_  )
| 
| Workflow            : Undefined                                (see EDDDa6_  )


ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by
    Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"

Reviewed by Seth Keel and Laurence Loewe   on 2014-08-07 version Va0Ra3Ca0 "Reviewed partially by Seth; Changed Coordinator back; added GlobalLookupServer, Evolvix.app"
Modified by Laurence Loewe   on 2014-08-04 version Va0Ra2Ca0 "Added Anatomy of Function Call  "
Modified by Laurence Loewe   on 2014-08-04 version v0r1c1    "Renamed ESwitch (EvolvixSwitch) to ExpressionSwitch + some more clarifications"
Created  by Laurence Loewe   on 2014-08-03 version v0r1c0   "First draft of Evolvix Machine Nomenclature from paper draft yesterday"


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


Brief Overview
================================================================================


        Evolvix
            The only executable seen by Users.
            All others below are the inner workings of Evolvix and may be
            implemented as executables or classes or scripts, as needed.
        
        Coordinator
        
        Worker
        
        VirtualMachine        
            full VM API with all stages
            
        Processor             
            simple VM API with only Single Static Assignment Memory + Execute
            (or some version of that; see Iratxos TimeSeries_Observer_Processor
            
        ExpressionSwitch   
            inside of a VM Find the right EvolvixMachine for a given Expression
            (and hand off to Coordinator if non-local)
            
        Proxy                 Transactions
        
        UserInterface 
            GUI or REPL or Look at LightTable!!! (in the future)
            Maybe there should be a clean API that does the same for all 3 
            to allow seamless switching from the Evolvix point of view?
        
        Server Types 
            Maybe allow only more specific names only, like:
                GUIServer
                NodeServer?
                
                WebServer
                WebCacheServer
                HighScroreServer
                
                TimeServer
                RNDServer
                
                FileServer
                StorageServer ?
                QueryServer
        
            
        GlobalLookupServer      
            (mostly for hashes, try avoid anything else)
            
         
        Scheduler       
        Collector 
           
        PackageManager
        




Full Table
================================================================================



+---------------------------------------+--------------------------------------+--------------------------------------+
| Machine Type                          | Input/Output                         | Executes / Purpose / Comments        | 
+=======================================+======================================+======================================+
|                                       |                                      |                                      | 
| Evolvix                               | UI choice on command-line            | Start up the selected UserInterface, | 
| Evolvix.app                           | will get stored in file.             | regardless, whether GUI, REPL, etc.  | 
| Evolvix.exe                           | Sets maxima for local resource       | (Store default UI choice).           | 
| or similar                            | consumption.                         |                                      | 
|                                       |                                      |                                      | 
|                                       |                                      |                                      | 
+=======================================+======================================+======================================+
| All other Machine Types are hidden from ordinary users.                      |                                      | 
+=======================================+======================================+======================================+
|                                       |                                      |                                      | 
| Coordinator                           | QuestSources/QuestReports            | Does ALL coordination that is not    |
|                                       |                                      | done by binaries and scripts that are
|                                       |                                      | called by the Coordinator in response|               
|                                       |                                      | to run a Quest.                      |               
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Worker                                | EIR WorkUnit/EIR Results             | Perform ANY Work in Evolvix Workflow | 
| (binary with EVM inside)              |                                      | Parse, Compile, Compute, Simulate... | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Evolvix Virtual Machine EVM           | Module, EIR / EIR                    | Modules have the Code (stored in EIR)| 
| (all have the full VM API, all stages;| (Module = Execution Unit vs          | EIR stores Code and Data (=Content)  | 
| EVM can call Evolvix, LLVM, JS)       |  Package = Source Code Unit in E.)   | EVMs execute most of what Workers do.| 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Processor                             | FunctionCalls/ExecutedCalls          | * Call Pack to Expression_Message    | 
|                                       | Expression_CodeBlock_Message         | * Call Process Expression_Message    | 
| Simple VM API (SSA Form?)             | EIR                                  | * Call Execute Stored CodeBlock      | 
| Has : CommandSet, Memory              |                                      | * Exploit Combinatorial Complexity by| 
| Does: **Pack, Process, Execute**      |                                      |   executing the Expressions in order.| 
|                                       |                                      |                                      | 
| Example:                              |                                      |                                      | 
| TimeSeries_Observer IsA Processor     |                                      |                                      | 
| that must register with Expr.Switch   |                                      |                                      | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| ExpressionSwitch                      | EIR File,EIR Modules,EIR Expressions | Sends Expression to right Machine    | 
|                                       | + List of all Workers,VMs,Processors | for Execution *Inside* of Worker/VM; | 
| Knows all locally accessible Machines | --> Right Symbol_ID, Global_ID...    | Knows all local Processors + VMs,    | 
| that work for a Worker/VM             |                                      | all local Workers + >=1 Coordinator  | 
|                                       |                                      | (give to Coordinator if non-local)   | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Proxy                                 |   Transaction In/Out                 | Transaction_IDs (Local...Global)     | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| UserInterface                         |  In/Out Messages ...                 | GUI or REPL or Lighttable            | 
|     (with shiny name...)                                  |                                      | Same API for all UI-Machines?        | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Server of different Types:            | Request, Answer                      | Be prepared for defined requests     | 
|                                       | Time, File, Web, RND, Storage, ...   | and answer them fast.                |
| GUIServer                             |                                      |                                      | 
| NodeServer?                           |                                      |                                      | 
|                                       |                                      |                                      | 
| WebServer                             |                                      |                                      | 
| WebCacheServer                        |                                      |                                      | 
| HighScroreServer                      |                                      |                                      | 
|                                       |                                      |                                      | 
| TimeServer                            |                                      |                                      | 
| RNDServer                             |                                      |                                      | 
|                                       |                                      |                                      | 
| FileServer                            |                                      |                                      | 
| StorageServer ? same as FileS/QueryS? |                                      |                                      | 
| QueryServer ?                         |                                      | storage with local Query compute?    | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| GlobalLookupServer                    | take any EIR and find its home       | using clever hashing...              | 
|                                       |                                      | to do global finding...              | 
|                                       |                                      |                                      | 
|                                       |                                      | Finds Destination for each Global_ID | 
|                                       |                                      | Makes Global_IDs true pure names.    | 
|                                       |                                      | No need to register IDs here...      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Scheduler                             | EIR-Task / WorkUnit                  | Schedules WorkUnits to Workers       | 
| Scheduler                             | WorkUnit / Key to Workunit           | Hands off Keys to Collectors         | 
| (Key-Value Remember)                  |                                      |                                      | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| Collector                             | Key + Result of WU /                 | * Accept the computed work, check    | 
| (Key-Value Check)                     | HighScores + CheckedResult           |   Integrity, compute highscores      | 
|                                       |                                      | * Use Key from Scheduler             | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+
|                                       |                                      |                                      | 
| PackageManager                        | Packages, UpdateLists, C++, Evolvix  | PackageInstall or Remove             | 
|                                       |                                      | See Nix functionality                | 
|                                       |                                      |                                      | 
+---------------------------------------+--------------------------------------+--------------------------------------+




What Machine Do: Anatomy of Function Calls
################################################################################

| Maturity: Edit OKO | Status Testing | Stability Recommended | Importance Essential 


By definition: Machines do Work.

In Evolvix this work is packaged in (decreasing order of minimal complexity):

    * WorkUnit 
    * Task 
    * FunctionCall 
    * ExpressionEvaluation.

Since Everything in Evolvix is an Expression (that is evaluated by calling
a Function that may define a Task that can be packaged in a WorkUnit),
it is very important to know where the evaluation of these Expressions works.

Here are the detailed steps that need to be taken:

1.  Know what to execute
    Fn Definition, and Contract (SemanticTests "?")

2.  Know where to execute
    $Try, $Cost, ... allocating Machine $Limits...
    
3.  Know how to find the Machine that does the work
    ExpressionSwitch finds it.
    
4.  Know when to execute 
    Have the RunGraph managed by the Symbols of the EVM Core do this.
    
5.  Be able to store all Parameter Values
    Normal Fn Call

6.  Be able to store *some* Parameter Values
    Set defaults or do partial capture of Variables local to the Fn.
    
7.  Closures
    Capture Values in a local environment
    Store all local variables that are needed for continuing Execution.
    Is like an Interrupt, Snapshot, Continue...
    Store Partial Results on way to completion...


8.  Store Snapshots.

All these various steps are facilitated by various Machines.

Goal: Make FunctionCalls as general as they can be...==> flexibility.



Appendix
################################################################################


Rejected Naming Alternatives
================================================================================

Evolvix
    Rejected: Differently named binaries that each start up a different 
    user interface (that is just confusing).
    While this will always remain an option,
    the fully integrated user interfaces will be started by a binary with the
    name "Evolvix" (on the command line) or "Evolvix.app" on OSX or whatever
    naming convention for applications is used the corresponding OS.
    Which UI gets started is then a matter of (1) storing a default or
    (2) passing a command line parameter.



Coordinator
    Rejected: QuestRunner is too specific (Seth); we can call the global switch
    something else. ==> this is the ultimate Coordinator that either delegates or
    coordinates itself, what can't be delegated.
    Rejected: Coordinator, as needed for the global switch role using Global_IDs
    QuestRunner is most descriptive.

Worker
    Rejected: Virtual Machine, Parser, Compiler, Simulator, Transformer, ...
    VM is an API of one type (which does not necessarily have to be a single
    binary executable; multiple VMs could be in one worker (??? I think ???); 
    a Worker has an API of a different type AND is ONE
    binary executable. A worker can be very specialized (as can be a VM)
    but there is a mapping between them that is flexible in how VMs are packaged
    into Workers.
    
    About Parser, Compiler, Simulator, ... All these are either 
    Stages of the execution or a special form of VM that might get 
    packaged into a standalone worker if that sort of work is best coordinated 
    that way.
    
    Interfaces of Workers: EIR in and EIR out usually; more broadly
    files in and files out...... what's in them doesn't 
    concern the Worker, but rather the code called by the Worker.... 

VirtualMachine        
    full VM API with all stages
    
Processor             
    simple VM API with only Single Static Assignment Memory + Execute
    (or some version of that; see Iratxos TimeSeries_Observer_Processor
    
ExpressionSwitch   
    Rejected:
    Switch, VM_Switch...
    
    inside of a VM Find the right EvolvixMachine for a given Expression
    (and hand off to Coordinator if non-local)
    
Scheduler     
    Rejected:
  
Collector 
    Rejected: Dispatcher
   
PackageManager
    Rejected:
    
Proxy 
    Rejected:   TransactionsProcessor (gives the wrong idea)
    
    Maybe Define as Transaction everything that is such that it 
    Fails as a whole if one part fails?
    
    Need a difference between Message (= the Protobuff wrapping...)
    and the ZeroMQ Messages that wrap Protobuf msg 
    => Decision some time ago (ca. Jun? 2014)
    that the ZeroMQ messages are called Transactions
                    
                    
UserInterface 
    Rejected:   (GUI or REPL)

Server 
    
    There are different types of Server. Maybe they all need their special name:
    
    Time 
    File 
    Web 
    RND 
    Storage 
    
    NodeServer
    
    WebCacheServer
        Rejected: WebProxyServer or ProxyServer, as Proxy is needed
        for the Transactions above.
    
      
GlobalLookupServer
    Can find the Destination for each Global_ID to make
    Global_IDs true pure names. Any other Global Identifiers or names
    in Evolvix would be resolved by this server as well.
    
    Rejected Name Alternatives: 
    Not Coordinator: Needed for the ultimate Evolvix Coordinator.
    
    Could also be called NetworkSwitch (not good: confusion with 
    actual Networkswitches that make any IP network work...)
    or EvolvixNameServer (also not good, as this might imply a role
    similar to a Dictionary that serves BEST Names...
    also, it is not a server, as it does not really mainly "reply"
    to whoever requests; it is more like a postmaster or dispatcher or switch
    or, well, a coordinator...)
 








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
    


