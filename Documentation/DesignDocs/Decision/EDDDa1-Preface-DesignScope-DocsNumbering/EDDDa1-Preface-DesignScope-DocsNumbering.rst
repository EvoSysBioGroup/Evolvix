################################################################################
Evolvix Preface: Design Scope and DesignDocs Numbering Scheme
################################################################################

Laurence Loewe

DesignDoc Scope : 
    Explain why we need a DesignDocs Journal and how to run it.
        
Filename        : EDDDa1-Preface-DesignScope-DocsNumbering.rst     
Version         : v0r2c1 (SemanticVersion)
Date            : 2014-07-26
Stability       : Testing
Importance      : High               // = Longterm Essential Core Process    
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion

Comments        :  

ChangeLog:

Modified  by Laurence Loewe  on 2014-08-02 version v0r2c1 "Moved the naming scheme and modified standard approach."
Created   by Laurence Loewe  on 2014-07-26 version v0r2c1 "Merged earlier drafts that were less concise and useful."

TODO: review by Seth and then Group





Evolvix Repository DesignDocs Journal Preface: Why?
################################################################################

Welcome to the Evolvix Repository and to the part of it that documents
the various design Ideas and Decisions that make Evolvix what it is.
EDDs are our way of avoiding collective amnesia while developing Evolvix!

The purpose of the DecisionDocs Journal of Ideas and Decisions is to document
how the design of Evolvix evolves by providing a place where:

 * good Ideas can be stored in a way that is easy to develop them, even if
   it is impossible to do so in the near future
 * Decisions about these Ideas can be made in a way that documents the reasons
   behind the decisions
 * the current status and all potentially applicable updates about a
   decision document are easy to find along with the reasons that caused them.
 * standards can be developed in way that documents why certain design decisions
   where made in a certain way
 * everything is easily and openly accessible to reduce the time it takes
   to get new contributors up to speed, including 
    - an easy way to provide stable longterm links that can be used across the 
      web for easy and permanent inclusion in 3rd party documentation 
    - easy websearching by facilitating unique names
    - easy storing, printing and other types of processing.
 
The rest of this document explains scope, purpose and organization of the 
various parts of the DesignDocs.

If you are looking for an easy introduction into Evolvix itself, please go to
the /Documentation/_Start_Here/ or to the /Documentation/Manual_Beginner/.




Evolvix Design Scope and Package Scope
################################################################################

The scope of the Evolvix DesignDocs is to document every aspect of the design
of the Evolvix modeling and programming language and of the Evolvix system that
implements it. 

This scope is too wide for any single project (to say the least). 
Therefore the following Decision was made:

EDDDa1-Decision1_Evolvix_uses_Packages:

    #. All functionality in Evolvix will be implemented by implementing
       Packages with the corresponding functionality. 
    #. These Packages shall be made as generally useful to other projects as 
       possible without compromising their usability for Evolvix. 
    #. Each Package defines its own scope, purpose, roadmap, coding guidelines,
       governance, repository, license etc. 
       This can happen in many ways from close collaboration with Evolvix 
       (eg. by copying vast parts of the corresponding EDDDs) to complete 
       independence (eg. as in independent open source projects that are later
       imported into Evolvix using appropriate adaptors) or anything in between.
    #. All Packages accepted into the Evolvix System will have to meet 
       certain quality standards as defined in the EDDDs (in the versions valid
       at the point of submission for code review of the package). 
    #. Each Package needs to name one person ultimately responsible for 
        
       - Design         : "Designer", responsible for external API
       - Implementation : "Implementer", responsible for code quality & tests  
       - Documentation  : "Documenter", responsible for documentation
       - Maintenance    : "Maintainer", responsible for getting bugs fixed 
       - Management     : "Manager", optional, only needed for big teams
       
       Additional persons contributing to each area of Package development
       can be named (usually ordered according to importance of contributions).
       The person ultimately responsible can be changed 
       if all involved parties agree.
    #. Each new release of a Package requires code review before it can be
       accepted as an Evolvix Package at a certain Stability level (See EDDDa6_)
       


This means that each Package will define its own Scope and could have its own
Journal of Design Decisions etc. These can potentially overlap.

To avoid confusion, it is recommended that the Documenters and Designers of 
Evolvix and the Documenters and Designers of that Package synchronize to 
minimize confusion. The outcomes are not prescribed and can vary from:

* Design and other conceptual documentation like manuals resides in the Evolvix
  Repository and the Package merely points to the relevant places.
  This is relevant for cases, where the designs have been developed in the 
  Evolvix Repository long before Package implementation started and there is
  no real need to move docs.
  In that case, the Package must still provide Documentation/ content for  
  
    - _Start_Here      (links to all relevant Docs anywhere: here, Evolvix, etc) 
    - Example_Code     (guarantee that this example code is working properly)
    - Reference_Manual (as auto generated from code for the Evolvix online help)
    - Reference_Auto   (all relevant Doxygen content)
    - Release_Notes    (what changed in the latest release/ what is new?)
    - Relevant HowTo's that are best written by people close to the code
    - Required Legal texts (must provide Licenses due to formal independence)
    
  while all other relevant Documentation can be merely linked to from the
  _Start_Here folder/doc. 
  
* Almost nothing is in the Evolvix Repository, as the Package was developed
  independently and provides an exemplary clear documentation that does not
  require any additions. 
  In this case Evolvix will merely provide 
  
    - pointers to the relevant parts of the package documentation and store 
      these in the standard Evolvix Documentation locations to make it easy 
      for Users that can navigate the Evolvix format quickly.
    - a statement of scope describing the scope of the package and how it
      fits into the broader Evolvix context.












Evolvix DesignDocs Numbering Scheme
################################################################################

To provide a name to a new DesignDoc, we use a scheme that has
running (pure) numbers at its core and is augmented by an optional
(but stable combination of keywords from the EDD).
Example:

    EDDDa1-Preface-DesignScope-DocsNumbering

Where EDDDa1 is a pure name using EDDDa3-Sortable-Counting 
(running number given by the central authority) and the prefix
is EDDD for Evolvix_Design_Docs_Decision and EDDI for ... _Idea.

Choose a few well placed Naming Keywords to indicate the main content of a 
Prefix (and do so also in the Folder containing the main file for 
easier navigation). See  EDDDb31_ for more on how to choose Keywords 
(including recommended abbreviations to keep names short and consistent). 
 
Use EDDDa2-Semantic-Versioning within the document iself, in its Commit Message
and in all explicit extracts of particular versions.


Evolvix Documentation, DesignDocs and Packages
################################################################################


Here is the short version:
1.      You can contribute to, point to or copy the Evolvix Documentation and 
        DecisionDocs as they are without modifications OR 
2.      you can develop your own completely independent System for your package. 
3.      Just don't copy the Evolvix Documentation and change it then (as this
        is likely to create confusion on the web). 
      
Now the more nuanced and longer version.
Packages in the Evolvix System have various options:

   #. They can use the Evolvix Documentation Infrastructure in the 
      Evolvix Repository and store nothing in Package Repository.
   #. They can develop their own independent DesignDocs that are 
      incompatible with any Evolvix Documentation system available.
      
   #. They can adopt or even copy all relevant parts of the 
      Evolvix Documentation System, but only under the following conditions:
      
      #. They must follow (and enforce by code / documentation review)
         all relevant formats defined in the EDDDs to ensure
         fully automated interoperability when all Evolvix Documentation 
         parts are linked together. 
         TODO: generate a concise list describing formatting for 
         Package Documentation.
         If Package Documentation does not pass the corresponding tests
         (that will eventually all be automated), then the corresponding
         Package version will not pass code review for inclusion into Evolvix. 
         
       #. Consider this clause as an option: 
          Any Package anywhere on the Web with or without connection to Evolvix
          can copy from Evolvix Documentation (and maybe even modify it
          maybe all that is too permissive; see what RFCs do to protect
          the integrity of their texts in the age of Google.)
          Certain Decision: Make sure the next clause works:
          BUT ONLY if it is made very clear that this Package is NOT Evolvix
          or some modified version of it and that any copied / adapted 
          Documentation is NOT from Evolvix. This has to be distinct enough,
          so unsuspecting users and search engines are not in danger to 
          confuse any document versions from the two projects. Specifically:
          
          #. Packages are not allowed to use the names EDDD or EDDI, 
             EvxSt, Evolvix, Evolvix Standard, Evolution@home (or similar)
             or any other related names of Evolvix or Evolution@home
             that could create confusion if used in a misleading way by
             third parties pointing to Documentation that breaks
             the Semantic Versioning Scheme used in Evolvix and 
             Evolution@home. The names above and their use in the naming
             schemes that build the backbone of the Evolvix Documentation
             System are copyrighted by Laurence Loewe and cannot be used
             in that way. Evolvix and Evolution@home are Registered Trademarks
             by Laurence Loewe and there will be no consent given to use
             these Trademarks in copies of texts from the Evolvix Documentation 
             System that are in danger to be confused with past, current or 
             future Semantic Versions of texts from this system
             (i.e. using the same set of prefixes and pure names with 
             similar keywords and content is not OK, as this will create confusion.
             
           #. Packages are obviously not forbidden to have "DecisionDocs" or to
              use semantic versioning as defined in EDDDa2_. 
              To make the distinction clear, they MUST replace at least the 
              
                * "E" from "EDDD" and "EDDI" and
                * any mention of "Evolvix" or "Evolution@home" or similar names 
                  that could be viewed as endorsing or being the source of
                  the modifications made to any Text copied from
                  Evolvix.  
              
              by 
              
                * E --> "Some Package specific abbreviation that does not start
                  with E or e" and in addition to that 
                  does not possess any letters or letter combinations that 
                  are otherwise in danger of being confused
                  with Evolvix or Evolution@home.
                * "Evolvix" (etc.) --> "ThePackageProjectName", which 
                  is more likely to be different, simply because it is longer.
                  
                  
              It is recommended to discuss the naming scheme with whoever will
              then set the Evolvix Documentation System Naming Standards
              (currently Laurence Loewe), to ensure that names are not likely
              to cause any confusion, neither for users of the Package, nor
              for users of Evolvix. 
              
              See the Licenses associated with EDDs (to be developed; until 
              then, please contact us first if you want to copy the system).
              
     


How to submit DesignDocs
################################################################################

The following Decision details the instructions for submitting DesignDocs.


EDDDa1-Decision3_HowToSubmit_DesignDocs:

    #. Review existing DesignDocs and if you still think a new one is needed,
       on the topic of your choice then, prepare at least  
    
       - Title
       - Identifier Keywords
       - Initial Scope 
       
       for the DesignDoc you want to develop. It is usually helpful to have
       a rough idea of what follows too in case the Editor asks about scope.
       
    #. Ask the designated Evolvix DesignDoc Editor (Currently Laurence Loewe)
       for a DesignDocs Identifier by providing the above and an AuthorContact. 
       
       If reasonable, the request should be granted, but it is up to the
       Editor to decide, whether an EDDD or an EDDI number will be allocated.
       
       The Editor may ask for more details on what you want to develop in the 
       DesignDoc to reduce the probability that many abandoned DesignDocs
       clutter up the system. At some point in the future, the Editor may ask
       for a draft before allocating a number.
       
       Should you not get a number at first, you are always free to allocate 
       your own internal temporary number until the design doc is more fully
       developed. You can then always ask again for an Identifier.
       
       There shall be no censorship of design ideas in the EDD repository, 
       which means you should get your ideas in there if they are reasonably 
       well written and relate to any aspect of Evolvix. 
       
       However, there shall be rigorous review of design ideas and you are not
       allowed to claim that your idea has been reviewed unless it has actually
       passed the appropriate form of review.
       
       Once your DesignDoc has an Identifier, you will need to submit  
       or have on record a valid contributors license agreement (CLA) that
       allows you to contribute to the corresponding Evolvix repository.
       Once you do, you will get access to the repository in which DesignDocs
       are currently developed, so you can submit an update any time you want
       
       All your co-authors and other contributors will need valid CLAs as well
       to be able to push any changes to the DesignDocs repository.
       
    #. How to commit:
       
        - You can keep one personal DesignDocs branch in your personal gitolite
          folder for all DesignDocs you develop; you are also free to 
          create a new branch for each DesignDoc you work on.
          
        - NEVER commit changes for more than one DesignDoc in the same commit, 
          if all your DesignDocs are in 1 branch, unless changes are related.
          
        - You MUST start all corresponding commits with the DesignDocIdenifier
          to enable later searching (if you change multiple docs, you must
          order identifiers by the magnitude of the change.
          
        - You MUST increase APPROPRIATELY the Semantic Version (see EDDDa2_) 
          in the headers of all DesignDocs that you changed as part of the 
          commit (see rules in EDDDa2_).   
          
        - NEVER commit  *actual text changes* together with *mere whitespace 
          re-formatting* like changing line endings, systematic tab indent 
          changes, general cleaning up of spaces on a large scale etc  
          for any code or text file managed by git. 
          
          If you need to do such changes, then
          you MUST do them in a *separate commit* marked with a comment like
          **"Whitespace reformatted"** in addition to the other usual info
          (like DesignDocIdentifiers and versions ...).
          
          Reason: Many tools that are used for finding the differences between
          commits in particular files will treat the changed whitespace
          as a changed line; so it becomes impossible to say whether anything 
          actually changed in the file or not. 
          
          If you ignore this rule after repeated warnings, you may lose your
          rights to push up changes to the repository.


        - You MUST *comment on what you changed*. This comment has to be 
          meaningful and substantial for any important change and for
          any even small change to any DecisionDoc that has been reviewed
          or that has a semantic version of 1.0.0 or higher.
          
          Add the same comment to the ChangeLog of the DesignDoc (at beginning
          or at the end of the text; see EDDDb35-Keeping-ChangeLogs_)
          
          If work on a DesignDoc is part of working on a known JIRA Issue
          number, then specify that number, immediately *after* the 
          DesignDoc Identifier. 
          
          Do not mix changes to code with changes to DesignDocs; make two
          commits instead.
          
        - For any internal development not intended
          for the eyes of non-authors, you can use less formal commit messages
          or even "OKO, commit for the day", but don't ever provide no
          commit message at all (must at least mention Identifier or Issue and
          OKO state (see below and EDDDa4_) 
        
        - You must classify the quality of your committed text on the KO-OKO-OK 
          scale (KO = unusable, OK = good to go, OKO, mixed, not ready to be 
          reviewed; see EDDDa4_)
          
          
    #. Each DesignDoc needs to name at least one person ultimately 
       responsible for at least the following functions:
        
       - AuthorContact : who is responsible for handling all correspondence 
       - AuthorLead    : who did most of the work, can be joint 
       - AuthorSenior  : who was responsible for coordinating the big picture 
       
       which all can be the same person and must have filled out a contributors 
       license agreement (Editors may ask all other Authors etc to do the same).
       In addition a DesignDoc can name
       
       - AuthorOther   : any other author (some substantial contribution)
       - Maintainer    : replaces AuthorContact in absence of AuthorContact
       - Contributor   : any non-author contribution to be acknowledged.
       
       but does not have to. Authors are ordered according to importance and 
       size of contributions unless noted otherwise (provide optional
       Contributions statement at end of a Design Doc). 
       
       The AuthorLine after the DecisionDoc Title list all Authors ordered 
       according to their Contributions starting with 
       the most important AuthorLead(s) and ending with the AuthorSenior(s), 
       where the last is most important.
       
       Listed at the end of a DecisionDoc are Maintainers,
       Contributors and the Reviewers/Editors. They are not to be cited 
       as Authors of a DecisionDoc. A "CopyEditor" merely improving the
       language of a DesignDoc can be listed as Contributor, but not as Author.
       
       Authors may or may not suggest candidates for 

       - Reviewer      : who reviewed this (can be anonymous or not)
       - ReviewEditor  : orchestrates review or peer-review (indicate which)
       - Editor        : oversees the allocation of DesignDoc Identifiers and the quality of the review process
       
       These are ultimately assigned by the Evolvix DesignDocs Main 
       Editor (currently Laurence Loewe) and will eventually be published
       (including reviewers if they choose to waive anonymity).  
       
       
    #. Review: All DesignDocs accepted into the Evolvix System will have to meet 
       certain quality standards and criteria as defined in the 
       EDDDs (see the versions valid at the point of submission for review). 
       TODO: point to the EDDDs with the review criteria.
       
    #. Each new release of a DesignDoc that had been accepted by peer-review
       requires re-review before it can be
       accepted again at a certain Stability level (See EDDDa6_). 
       Before that the most current version will be designated "UnderReview".
       



See the Authors Instructions for RFC for comparison:

http://www.rfc-editor.org/index.html

http://www.rfc-editor.org/styleguide.html

http://www.ietf.org/id-info/checklist.html

http://www.rfc-editor.org/indsubs.html

http://www.rfc-editor.org/rfc-editor/instructions2authors.txt

http://www.rfc-editor.org/rfc-style-guide/iab-format.txt

http://www.rfc-editor.org/rfc-style-guide/terms-online.txt

http://www.rfc-editor.org/rfc-style-guide/abbrev.expansion.txt

http://www.rfc-editor.org/rfc-style-guide/status-memos.txt

Editorial Guidelines ... 

http://www.rfc-editor.org/policy.html

http://www.rfc-editor.org/rfc-style-guide/rfc-style




RFCs have an editor Queue

http://www.rfc-editor.org/queue2.html








Evolvix Design Documentation Strategy Overview
################################################################################
 
The general strategy for documenting Evolvix is detailed elsewhere (TODO Link
to DocumentationStrategy). 

The overview below is just for Documenting Design using DesignDocs. 


Why Evolvix Design Documents?
================================================================================

To provide a stable space for developing the Design of Evolvix.
Without the stability and ubiquitous accessibility (including on 
offline laptops) reduces the opportunities for improving the design,
especially by extensive peer review.
See above and below for more reasons. 


Why Evolvix Design Document Decisions?
================================================================================

Design can only happen by making decisions. Ideally the right decision
is made and fixed without the need for revisiting. 
Sometimes making a decision enables a better exploration of its consequences
and leads to a revision of that decision. 
Foreseeing these consequences is a large part of the design work.
Thus, to maximize the benefits, Decisions in Evolvix should be 
argued by weighing advantages and disadvantages. 
That makes it easier to revisit a Decision in light of new evidence
if the opportunity to revisit the decision presents itself. 

The DesignDoc Decisions are a track record of as many Decisions as possible
that were made in developing the design strategy of Evolvix.

Purpose: make Evolvix less mysterious for anybody interested.
Record as Decision only something that is considered to have a certain
grade of stability. Less stable ideas should be developed in DesignDoc Ideas.




Why Evolvix Design Document Ideas?
================================================================================

Mainly to make it easier to develop Ideas that may become DesignDoc Decisions
at a later stage. 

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
keeping it clean and grade it on the
Evolvix Design Document Idea Status Scale as detailed in 
EDDDa6-Stability-Lifycycle-Scale.rst_.


The role of posters: Facilitate coherent design
================================================================================

Why are some Decisions or Ideas in the form of a (Omnigraffle or Powerpoint)
Poster?

 *   Posters provide much better space to bring together complex information. 
     No limitation to 1080p screensize or a letter-size view.
 *   Posters can be printed on paper and thus greatly expand the "screen real estate" for design sessions. This is particularly helpful at early
     design stages.
 *   Some posters just make great introductions/overviews for certain concepts.
 
How to store posters?

Just put the original binaries in the DesignDocs folder and write
a reST text to explain what is on it and link to a PDF of the printout.    
     
Keep Decision Document Posters consistent with the actual code design
or mark them clearly as outdated.  




Organization of DesignDocuments
================================================================================

Other than separating Decisions and Ideas and storing each in a folder
that details the DesignDocID using essentially a pure name,
the following details are specified about how a DesignDoc folder is organized:


DesinDocFolder/
    
    CurrentVersion = File "NamedlikeIDandKeywords.rst"
    exported folders might have all or the most important previous versions.
    
    Have a scheme to automatically pull previous versions from Git as needed.
    
    If needed store them explicitly too. 
    
    Additional Files associated with the DesignDoc are stored in the same 
    folder. 
    
    If multiple versions are of interest at any point for improving efficiency
    of working with this, allow storing all file copies that still have
    non-merged info in them  (eg. Powerpoint, Omnigraffle, ...)
    


Each EDD has a person that is responsible for its current maintainence, 
i.e. an "owner". Ideally, all EDD content resides in these Confluence pages. 
However, sometimes additional files are necessary (e.g. OmniGraffle diagrams, 
Latex files, et). These are then stored in the EDD source code repository and 
independently backed up by Git.


An overview page that indexes the various DesignDocs and their accession numbers 
can be found in the Index folder. 

A written introduction is recommended for the "Intro" folder as soon as anybody
feels the need to be "walked through" the decision docs because of 
their complexity.













 
Additional Details
################################################################################



 
DecisionDocs and other forms of Documentation
================================================================================

Here is why DesignDocs are different and do not fit well in other
categories of Documentation:

 * Tutorials
   are for beginners, usually interested in quick visible success and not
   in grand fundamental design decisions.
   
 * HowTos
   are practical steps to solve a specific problem. Explaining design
   here is a confusing distraction (no, you don't need to know this to 
   just get a certain result). 
   
 * Manuals
   are coherent narratives that explain an arc of reasoning and features
   to users of a particular audience (Beginner, General, Programmer, Admin, ...)
   While they offer the opportunity to highlight certain points of the design
   (only when these points help get another point across, usually about how
   to better get a certain problem solved) they do not provide an adequate
   format for detailing all the ins and outs that made a certain 
   design decision what it is and that may enable revisiting that decision
   (if feasible or necessary).
   Also, writing for one audience usually means dropping all design details
   that are important for another audience.
  
 * References
   focus on specific classes, functions and variables. While they show the
   design as it is, they cannot provide the space for documenting reasons
   for why it is as it is and much less ideas about what might become.
   
 * Automated Doxygen References
   are like the other manual references, only closer to the source code.
   (and automatically compiled from source code).
   For Evolvix Code: These are compiled from InfoBlocks in a way that
   is similar to Docstrings in Python 
   (loved by those who use it, see
   https://groups.google.com/forum/#!topic/julia-users/2OvDfuBvnyA 
   https://github.com/JuliaLang/julia/issues/5200
   https://github.com/JuliaLang/julia/issues/3988 
   https://github.com/JuliaLang/julia/issues/762
   https://github.com/JuliaLang/julia/pull/1619
   https://github.com/JuliaLang/julia/issues/3407
   https://encrypted.google.com/search?q=julia%20documentation%20format&ie=utf-8&oe=utf-8
   )
   
 * Release notes and Example Code
   are much too specific and hands on for explaining any design. 
   As all other types of documentation, they can and should refer to
   design documents, but they cannot replace them.
   
 * IssueTracker (eg. like Atlassian JIRA)
   whether bugs of features, issue trackers are meant to be like task lists
   or maybe like project management tools that provide an overview of
   known tasks. They usually do not deal well with a flood of ideas about
   what could be done (which drowns the tasks that are next and need to be 
   done). Thus, they cannot provide a forum for discussing and developing 
   design in its initial stages. 
   
   However, any design that has been specified enough to make it to the
   implementation stage is often modified during implementation and code
   review. Thus aspects of design work can well end up in an IssueTracker.
   
   However, we maintain that IssueTrackers are not the place to expand
   on design ideas and the reasons or needs that drive them. 
   The documents that do this should be referenced by an IssueTracker,
   (but not replaced by it). 
   
   One type of reference in issue trackers is often to a Wiki.
      
 * Wikis (e.g. like Atlassian Confluence)
   Wiki pages associated with an Issue or freestanding are probably closest
   to offering a forum for DesignDocs.
   
   However, they do not offer the stability, referential integrity and the
   more rigorous peer review process that comes with DesignDocs.
   
   These Wikis are also not automatically published along with the
   documentation of Evolvix, so they are less accessible 
   (probably rightly so, if they focus on their best use case of helping
   to document the day to day programming work).
   
   Thus Wikis are not a good replacement for DesignDocs, but DesignDocs are
   also not a good replacement for Wikis.
   
   Wikis also have many other tasks that cannot be replaced by DesignDocs:
   
   - Recording the voice of Users, whether in User Epics or User Stories,
     the tight integration of Confluence and Jira for example makes it easy
     to facilitate progress towards implementing these and helps
     provide a dynamic overview of progress that would be very difficult
     do implement with the more static DesignDocs.
     
   - The more detailed descriptions of bugs, implementation strategies
     (that don't touch APIs) and other day-to-day documentation of
     programming should be done in a Wiki that will automatically 
     allocate a new page or issue number whenever requested.
     The review steps that come with the DesignDocs are unnecessarily
     cumbersome for such work. 
     All of this is to be reviewed along with the code at code review
     time. Reviewers should ensure that important ideas and decisions are
     highlighted appropriately:
     The more permanent design decisions and API designs should be
     recorded in DesignDoc Decisions, while ideas for the future
     should move to DesignDoc Ideas if they are more substantial.
     Everything else are low-level details that can safely be forgotten by 
     resting in a big archive, only to be looked up if anybody ever wants to 
     know everything about a certain commit in deep in the past...
     
   However Confluence Wiki pages can always be used for an even easier 
   way for developing design ideas in the initial stages. 
   They can always be moved to the DesignDocs eventually (and should be if 
   important).
     
     
 * Pure Websites are for inviting the public to download the real documentation
   and hence no place for through design docs unless managed by version control
   as the DesignDocs are. Then that system comes very close to what git and
   reStructuredText provides in combination with HTML and PDF exports.   
 
 



Reasons for using DesignDocs
================================================================================

The rest of this section provides more details about why Evolvix formalizes the
documentation of design ideas in a way that is similar to what the RFCs of the
Internet Engineering Task Force do 
(`see RFC system <http://www.ietf.org/rfc.html>`_).

After reading this you will understand the force behind documenting everything
about the design of Evolvix in a clearly organized manner.


The development of a system as complex as Evolvix requires answers to a 
large number of questions that often need to be looked at from many 
different angles by many different people. 
While the corresponding discussions are vital for developing a 
good design of the overall system, at some point decisions 
need to be made to be able to move forward. 

Before the arrival of the DesignDocs system in Summer 2014, much of that 
design had been managed for years by Laurence Loewe, the 
creator of Evolvix using a mix of 

 - Large design sheets (hand written)
 - Various smaller paper notes
 - Filing cabinets with relevant material
 - Semi-structured download folders on a personal hard drive
 - Electronic manuscripts or files on a personal hard drive formatted as 
   Text, Word, LaTeX, Cpp R ANTLR Protobuf etc Code, PowerPoint, Omnigraffle, 
   and probably some more 
 - Meeting notes
 - Bookmarks in Books
 - Browser bookmarks
 - emails over many years in many contexts and many folders
 - Websites related to Evolvix and evolution@home.
 - Several scientific publications (starting from 2002) 
 - Grant Application Texts
 - The whitewalls in the Loewe Lab and corresponding posters 
 - Atlassian's Jira BugTracking and Confluence Wiki System in the Loewe Lab
 - Code in repositories (S005 ... Evolvix_Design, Onward14, ... Evolvix_working)
 - Organization / papers in the large basement of the home of Laurence Loewe
 - Neurons in the brain of members of the Loewe Lab after many extensive 
   discussions of the Design of Evolvix, notably the brain of Seth Keel
   after countless discussions since early 2011
 - Neurons in the brain of Laurence Loewe after 15 years of experience 
   in building computational models in biology.
 
This type of "organization" is great for moving very quickly through very 
complex design spaces, as "user", "designer", "implementer", "reviewer" and 
"manager" are just different parts of one brain, communication lines are 
extremely short and quick and decisions can be made very
quickly at a minuscule cost compared to any closely knit working group, 
let alone a distributed committee. 
The result of a substantial time in this mode of organization has led to 
enormous advances in the design of Evolvix that are ground breaking in various
ways that would not have been possible in a more formal and thus less agile
environment. 

However, while this ad-hoc organization is great for designing some aspects 
of Evolvix, it is terrible for designing other aspects and in particular for 
working in a team: as it is near impossible for anybody else to keep up with the 
speed of such developments, the fluidity endangers more concrete and tangible
goals such as implementing a concrete piece of software for a specific purpose
(because there is little stability and those parts that are stable are hard to 
recognize as such, it can be difficult to know how to proceed without either
compromising the design or unduly slowing down).

Recognizing these problems, Laurence Loewe in consultation with Seth Keel 
and the rest of the Evolvix Team at the time decided to introduce the
Evolvix DesignDocs system in Summer 2014 with the express purpose of moving
as much of the Evolvix design currently stored as described above to the 
formalized DesignDocs that are tracked in the Version Control Repository 
of Evolvix-working.

While the design of Evolvix is far from finished, it has arrived at a point,
where formalizing large parts of it by committing it to DesignDocs written 
in reStructuredText is most likely not "unnecessary documentation overhead" for
designs that will mostly not exist tomorrow.

The decision to document the design of Evolvix at such a massive scale requires
efficient tools 
(lest it be doomed either because it takes too much time or
because the great tools of yesterday don't exist tomorrow and require
the moving of large parts of documentation at great cost).
In our specific case, these tools are 

 * The RFC system that has proven its worth in ordering the information 
   needed for managing the technical details of the Internet.
   Reasoning: If it can handle the complexity of the Internet reasonably well,
   it should be working fine for Evolvix. 
   Thus the decision was made to implement for Evolvix a system that
   documents the Design of Evolvix in a way similar to the way that RFCs
   document the design of the Internet. 
   `See the RFC system <http://www.ietf.org/rfc.html>`_ for many details,
   while we are working out which aspects of it we want to adopt for Evolvix.
   
 * The reStructuredText specification that enables writing documentation
   with minimal and lightweight addition of symbols for readable
   "unformatted" raw documentation texts, but that is powerful enough to 
   produce very large highly technical and complex documents in multiple formats
   using the conversion and formatting program "Sphinx"
   that can easily produce nicely formatted HTML (with a local
   JavaScript search function) or PDF (using the power of Latex). 
   Relevant Links:
   
   * Main specification: http://docutils.sourceforge.net/rst.html   
   * Quick Overview: http://docutils.sourceforge.net/docs/user/rst/quickref.html
   * Automatic formatting by: http://sphinx-doc.org
   
 * Git, the distributed version control system that can guarantee
   that a text can't change underneath of you without telling you about it,
   and that makes it easy to find who changed what and when.
   


So, why document Design Ideas and Decisions? Here are some more reasons:

*   Document where a certain Design or Decision process is at the moment to
    facilitate addressing the most pressing questions.
    
*   Allow everybody to contribute input to decision processes. While final    
    decisions can only be made by an Editor after consulting with Reviewers,     
    it is important to get input from a broad range of people.     
    You may provide that critical insight that improves a certain     
    aspect of Evolvix!

*   Have a central place where everybody can easily look up what     
    decisions have been made up to now. 
    Improves the consistency of ongoing work and reduces needless duplication.

*   Have a place where additional comments can be made about decisions that     
    have already been made. This could be anything from further evidence     
    that helps solidify the point to new aspects that would question the     
    wisdom of the decision that was made at the time. 
    
    Such *"after decision"* documentation can be very helpful in cases,     
    where decisions may need to be revisited. While anyone can suggest    
    revisiting a decision, it is up to the lead developer whether     
    any decision will actually be revisited.
    
*   Help new developers to understand why things are how they are and what     
    they need to understand to move forward.


