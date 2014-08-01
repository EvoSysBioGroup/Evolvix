================================================================================
Evolvix Preface: Design Ideas
================================================================================

Laurence Loewe

DesignDoc Scope : 
Explain why we need the "Ideas" part of the DesignDocs Journal 
and how to run it.


Filename        : EDDIa1-Preface-Ideas.rst             
Version         : v0r0c1 (SemanticVersion)
Date            : 2014-07-26
Stability       : Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion


ChangeLog:

Created  by Laurence Loewe  on 2014-07-29 version v0r0c1 "KO: Based of Decisions counter part and older Overview"

TODO: review by Seth and then Group





Preface: Why an Evolvix Repository DesignDoc Ideas Journal?
================================================================================

The bulk of this question has already been answered in this DesignDocs 
counterpart for Decisions (EDDDa1_). We abbreviate:

     Evolvix Design Documents = DesignDocs = EDD

In this EDD Idea (EDDIa1_) we will focus on / restate / develop
the parts relevant for the Ideas section of the DesignDocs 
(even if already described in EDDDa1_).

EDDs are our way of avoiding collective amnesia while developing Evolvix!
The Idea EDDs develop at a faster pace and are more volatile than the 
EDD Decisions, but do so in clear anticipation that they might become 
decisions at some point.

Do not push to a public repository any information that you do not want to share!


Advantages of using Idea DesignDocs (over Wikis)
--------------------------------------------------------------------------------

The  DesignDocs Idea format somewhat competes with 
the Atlassian Confluence Wiki we are currently using. 

You may use either to capture your ideas about future 
developments, as long as all production relevant parts of the Design make it 
into "Decisions" and other relevant parts of the Documentation. 

*   Developing Ideas already in the reStructuredText format 
    we use for Decisions, makes it *easier to move them over*.
    
*   You can work on DesignDocs Ideas efficiently when offline and
    when the website is slow.

*   Published DesignDoc Ideas are distributed more widely, as they travel 
    with every source code repository. You may want that, as it increases
    the chances of further development of these ideas.
    Everything is easily and openly accessible to reduce the time it takes
    to get new contributors up to speed, including 
    - an easy way to provide stable longterm links that can be used across the 
      web for easy and permanent inclusion in 3rd party documentation 
    - easy websearching by facilitating unique names
    - easy storing, printing and other types of processing.

*   There is a reliable track-record of who commented/contributed/changed 
    which of your ideas and when. It is easy to merge/keep separate/publish
    in a controlled way/revert/compare etc different versions of ideas
    using all the great tools you are used to from source code.
    Confluence is not bad in comparing earlier versions, but may be a bit
    more cumbersome for some use cases.
    Code Repositories are a more stable environment for long-term DecisionDocs
    Ideas that undergo complex changes (and possible merges etc..).
    EDD Ideas are designed to used semantic versioning and long-term stability
    (both of which are harder to do in a wiki).
    
*   Working with associated files is easier for Ideas (these files are just
    stored in the same folder as the main EDDI rst file) than for Confluence
    (you can upload PDFs, power points or whatever else, but before looking
    at them or modifying them, you need to download them...)
    
*   Full power of LaTeX equation type setting is available in Ideas due to reST,
    on Confluence this is more difficult (depends on install of MathJax). 
    
*   See changes whenever you look at a Repo.

*   Authorship is officially tracked and the long-term stability means a
    DesignDoc Idea can be cited (but it should be past version 1 for that in 
    the semantic versioning sense.



Advantages of Confluence over Ideas DesignDocs 
--------------------------------------------------------------------------------

Confluence itself has some advantages too:

*   It is easier to just type away. Confluence is faster to write tables 
    and line endings (eg. does automatic table width and line endings), 
    so less time on formatting. WYSIWYG looks nicer on the spot in Confluence; 
    comments are tracked and well integrated and you can get an update 
    as soon as someone adds a comment
    to a page you monitor. Downside: anybody can change anything, so 
    the speed of change leads to a less stable environment.

*   No need to ask for a "EDDI number".
    No hassle to change the title of a Confluence page. On EDDIs  
    comparison tools may get confused because "the file changed".
    
*   Ideas go through some (rudimentary) review process that may be too 
    cumbersome for some quick use cases.
    
*   Glyphy, the built-in diagram editor for Confluence can be helpful for some
    use cases and is integrated (vs the need to use etc an external program)
    
*   Relative anonymity (although not truly anonymous, you can't get credit for it).


Practical Rules for using EDD Ideas
--------------------------------------------------------------------------------

Ideas need owners etc just as Decisions do. 
 
The rest of this document explains scope, purpose and organization of the 
various parts of the Ideas in DesignDocs (go to EDDDa1_ for Decisions).

If you are looking for an easy introduction into Evolvix itself, please go to
the /Documentation/_Start_Here/ or to the /Documentation/Manual_Beginner/.

The split of Design Scopes between the main Evolvix repository and Package Scopes
is similar to that discussed for Decisions (EDDDa1_).

The Numbering and Versioning Scheme is the same as for Decisions (EDDDa1_), 
using prefix EDDI, EDDDa3-Sortable-Counting,  EDDDa2-Semantic-Versioning
and a few clear keywords for the Filename (should not change) and the Title
(may change between releases for Ideas). 

Getting a new EDDI identifier shall be made as easy as possible for anyone.

Review demands are *much* lighter (or tunable as needed).


How to submit DesignDoc Ideas? Follow the general instructions for 
Decisions (EDDDa1_).

Use the OKO Scale on the state of an Idea to signal if commenting on it makes sense. (EDDDa3_)



Idea Lifecycle
--------------------------------------------------------------------------------

As each EDD, so each Idea has a lifecycle. 

TODO: spell out and add to Decision  on stability....

*    starts with an idea,
*    gets a number assigned from the EDDI repository (contact Laurence Loewe if you need one),
*    goes through several iterations of drafts and discussions,

Version 1 = officially allowed to be cited...

if decided... ? what happens to the idea => have a status for that.... 

*    can continue to be discussed, corrected, decided again as necessary, 
but is never withdrawn from this EDD collection (even if rendered 
irrelevant by some later decisions). 
The current status of each EDD Idea is *always* documented on the latest document.



Why Evolvix Design Document Ideas?
--------------------------------------------------------------------------------

To provide a stable space for developing the Design of Evolvix, even if far
from implementation (and hence requiring long-term stability; see the RFC
layout for comparison!).


Purpose: make Evolvix long-term development less mysterious for anybody interested.
Record as Decision only something that is considered to have a certain
grade of stability. 

Less stable ideas should be developed in DesignDoc Ideas.


Why keep this in an independent series from Decisions? 
To keep the number of Decision Docs down; any good design usually requires
a substantial number of less optimal attemts/drafts/etc. 
The DesignDoc Ideas provide the room to experiment with these desings
in a safe environment, without confusing users or developers looking for 
more stable information. 

Anybody looking at the DesignDoc Ideas has to know that what they see
are a bewildering array of "might be" possibilities that are presented
in nutshells, unpolished raw and undeveloped from. Some Ideas might be 
brilliant (but need polishing) and others might look brilliant 
(but will crumble) and others are just clutter. 

Anybody developing their DesignDoc Ideas is responsible for 
keeping it clean and grade it on an appropriate Status scale:

 * IdeaHasPotential
 * IdeaIsTrivial
 * IdeaLooksGreat
 * IdeaFailed          == Frozen since further development is pointless
 * IdeaAbandoned
 * IdeaIsBeingDeveloped
 * IdeaPrototypeWorked
 * IdeaCopeidToDecision
 * IdeaDocumentClosed  == Frozen since further development is in Decisions


The role of posters: Facilitate coherent design
--------------------------------------------------------------------------------

Why are some Decisions or Ideas in the form of a (Omnigraffle or Powerpoint)
Poster?

 *   Posters provide much better space to bring together complex information. 
     No limitation to 1080p screensize or a letter-size view.
 *   Posters can be printed on paper and thus greatly expand the 
     "screen real estate" for design sessions. This is particularly helpful at early
     design stages.
 *   Some posters just make great introductions/overviews for certain concepts.
 
How to store posters?

Just put the original binaries in the DesignDocs folder and write
a reST text to explain what is on it and link to a PDF of the printout.    
     
Keep Decision Document Posters consistent with the actual code design
or mark them clearly as outdated.  





Reasons for using DesignDoc Ideas
--------------------------------------------------------------------------------

See the corresponding section in EDDDa1_: Any complex design needs a way to 
stay organized long-term.
