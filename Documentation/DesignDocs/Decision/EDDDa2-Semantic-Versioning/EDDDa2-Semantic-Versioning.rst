================================================================================
Semantic Versioning in Evolvix Code and Documentation
================================================================================

Laurence Loewe

DesignDoc Scope : 
    Explain why we need Semantic Versioning and how it works, including
    all edge-cases.
    
Out of scope:
    Design of an automated system for how to implement it other than manual.

Filename        : EDDDa2-Semantic-Versioning.rst             
Version         : v0r1c0 (SemanticVersion)
Date            : 2014-08-03
Importance      : High              // = Longterm Important Feature    
Stability       : Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion



ChangeLog:

Created  by Laurence Loewe  on 2014-08-03 version v0r1c0 "Initial Draft from memory (with recent ideas)."

TODO: 1. Spell out more details
TODO: 2. review by Seth and then Group


 


Core of Semantic Versioning
################################################################################


We follow the core idea explained in more detail at 

    http://semver.org ( currently as Semantic Versioning 2.0.0 ) 
    
as follows::

| Given a version number MAJOR.MINOR.PATCH, increment the:
| 
| * MAJOR version when you make incompatible API changes,
| * MINOR version when you add functionality in a backwards-compatible manner, and
| * PATCH version when you make backwards-compatible bug fixes.
| 
| Additional labels for pre-release and build metadata are available as extensions 
| to the MAJOR.MINOR.PATCH format.

The latter details still have to be integrated into the Evolvix Spec on 
Semantic Versioning Error correction below.


Adaptations of Semantic Versioning in Evolvix
################################################################################


Since a broad range of versioning philosophies may be used in Evolvix,
we seek to distinguish Semantic Versioning such that is easy and
automatically recognizable as such in Evolvix.

Thus we recommend against using the

    #.#.#
    
format, such as "1.2.3", as there is no indication in the version itself
whether Semantic Versioning was indeed used. This format can of course
be used, but since it does not make clear that Semantic Versioning is
used, Evolvix will have to make the assumption that it is not used 
(unless other clear ways exist to communicate this; TBD; e.g. 
public releases of Evolvix follow the SemVer format).

To provide such an indication, we combine Semantic Versioning with 
Sortable Counting as described in EDDDa3_ and always
use one of the following two formats for encoding Semantic Versioning


    Va0Ra0Ca0  (Purpose: maximal regularity) where
        
        * Va0 is the Version a0
        * Ra0 is the Release a0
        * Ca0 is the Change  a0
        
        * additions follow http://semver.org as needed.
        
    v0r0c0  (Purpose: less visual clutter) where
    
        * v0 is the Version from 0..9 max then MUST switch 
        * r0 is the Release from 0..9 max then MUST switch 
        * c0 is the Change  from 0..9 max then MUST switch      
        
    where the switch that MUST occur is from the simple "v#" to
    the slightly more complex "Vb#", "Vc#", ... that uses
    upper case V R C and Sortable Counting numbers.
    
    If one of the 3 MUST switch to upper case, all 3 MUST.
    
    Reason: make it easier to parse Semantic Versions, even if there are
    very high Sortable Counting numbers, such as c100, c101, ..., which 
    would lead to constructs such as v0r3cc102 and require logic to distinguish
    the different meaning of the two "c"s.
    

Evolvix Internal Extensions to Semantic Versioning 
================================================================================

Internally, the Evolvix Source Code Main Repository 
uses an extended form of Semantic Versioning, which 
starts in the same way as the public part,
but then provides the following additions 
(see the file CMake/Version.cmake.in ):

        
        
    * Version (backwards compatibility track):
      set(EVOLVIX_VERSION_MAJOR   "0") 
      Signifies incompatabilities between version
      
    * Release (public release):
      set(EVOLVIX_VERSION_MINOR   "3") 
      Signficant changes, enough for production release, 
      but compatability is guaranteed
      
    * Change  (publicly released patch):
      set(EVOLVIX_VERSION_PATCH   "0")  
      Bug fixes and minor modifications to existing features
      
    * Quality (of the patch if it were to be publicly released now):
      set(EVOLVIX_VERSION_RELEASE "10")  
      A one digit number between 0..9 that carries the following associations:
      
        - 0 = DEV, 
        - 1-3 = ALPHA1-3,  
        - 4-6 = BETA1-3,  
        - 7 = RC1,  
        - 8 = RC2,  
        - 9 = Release   (i.e. final production release)
      
    * Merge (counter :
      set(EVOLVIX_VERSION_MERGE   "999")  
      Every time an issue branch is merged into a dev- branch 
      the corresponding Commit should increment this counter or set 
      it to "999" for a public release (TODO: Fix this magic number, see below). 
      

This system enables the following extensions to the 
Va0Ra0Ca0 syntax:

    Va0Ra0Ca0-Q0Ma1  (Purpose: maximal regularity) where
        
        * Va0 is the Version a0
        * Ra0 is the Release a0
        * Ca0 is the Change  a0
        * Q0  is the Quality indicated by 0..9 (see above for translation)
        * Ma0 is the Merge  a0
        
We use "-" to append the Q0Ma1 information to conform to the SemVer 2.0 standard
(and we allow appending "+" additional Meta Information as specified in SemVer 2.0).




    (
    Seth: Potential change Eventually:
    use 1 for marking a public release and use
    use 0 for declaring that something is wrong with the overall version
    use 2...40000000000 (to denote incremental builds / merges
    
    This will enable more than 999 merges without generating a really
    weird bug should there be a very large number of merges at some point,
    for whatever reason. 
    )



Semantic Versioning and EditIntegrity 
================================================================================

A statement about the EditIntegrity on the OKO Scale about a File affects 
the Semantics of how the SemanticVersion of a file is interpreted:

*  **KO** EditIntegrity  =   SemanticVersion of committed file was probably not updated.
   While it can be updated in KO State, it does not have to be.
   
   Purpose:     Enable faster work on bigger changes with many small commits.
   There is no expectation that anybody looks at these changes that are not yet
   meant for outside consumption. (Note, however, that these changes are 
   not secret, so anybody **can** look at them!)
   
   No need to correct SemanticVersion errors in KO files (Git tracks them anyway).

*  **OKO** EditIntegrity =   SemanticVersion of committed file should be updated.
   While editing is still in progress, an OKO Integrity invites interested
   third parties to have a preview of upcoming changes, without explicitly 
   requesting a Consultation or Review. Thus an effort shall be made to 
   update the SemanticVersions. However, there is no guarantee that the update
   happened, as the work is still in progress.
   
   Purpose: Make an effort to help distinguish versions between commits, but
   without the effort needed to provide or enforce the OK guarantees on 
   SemanticVersioning
   
   No need to correct SemanticVersion errors in OKO files (Git tracks them anyway).
   
*  **OK** EditIntegrity  =   Guarantee correctness of SemanticVersion 
   of a committed file. An OK on EditIntegrity merely refers to the state of
   the *editing* process for the planned updates, as assessed by the 
   Corresponding Author. It does not make any 
   statements about the conceptual, semantic, etc higher level Integrity 
   of the content of the File that might still be in conflict with many 
   other requirements. 
   
   Purpose:  Guarantee that SemanticVersions of Reviewed and Published Files
   actually indicate what SemanticVersions are supposed to indicate.
   
   MUST correct SemanticVersion errors in OK files (Yes, Git tracks them anyway,
   but these files can be distributed much further than Git access is available).
   
   
   



     
Open Questions about Semantic Versioning
################################################################################


Correcting Errors in Semantic Versioning (Simple bit)
================================================================================

How to correct errors in Semantic Versioning if detected *after* a newer
Version has already been released? Does the detection of an older error
require the re-release and re-naming of ALL versions that came after it,
solely to keep the house in order? that can't be...
   

   
   
   Error correction: Whenever Errors are detected in the SemanticVersioning
   of a file with an OK EditIntegrity, then the following amendments shall
   be made:  
   
   1.   Immediately update the SemanticVersion of the new file to what it should 
   have been in the first place.
   
   2.   Start a list of "Known Versioning Conflicts" in the Style of the
   ChangeLog and place it above the ChangeLog at the beginning of the file
   (immediately after the block of meta-information for the file) to make
   it clearly visible. Take other measures to ensure that it is as easy as
   possible to clarify the confusion for users of the EDD system.
   
   This Log can be removed for higher Semantic Versions, that are not affected
   by these problems.
   
   3.   Describe at least one clearly distinguishing feature for each entry to  
   the Log of "Known Versioning Conflicts". This must be provided to enable 
   outside parties to determine which file belongs to which updated 
   semantic version.
   
   
 Experimental:  The following Syntax proposal looks to be dangerous,
 as it introduces more "." dots in the main vrc sequence
 and might lead to incompatibilities with some ways of denoting semantic
 versions. 
 
 Potential solution: Add "-" and then say what needs to be said.
 Problem: that is considered "pre-release" info which has lower precedence
 than the (erroneously released version with a wrong version number). 
 => Obviously a new release fixes this, but that doesn't say what to do 
 if a newer release already exists and can't be branched off 
 (makes no sense to add that high a number...).
 
 ==> stop here. TODO: Resolve this later and maybe we never need to fully resolve this. 
 
 Current proposed solution:  
 (The following may conflict badly with the SemVer standard 2.0) 
   
   4.   If these errors are detected too late, then add a ".1" and ".2" 
   (or which ever appropriate numbers if there had been multiple previous conflicts)
   to **all** files affected by the versioning conflict. 
   The existence of such ".#" Versioning-BugFixes indicates that the
   straight Semantic version is no longer valid and has to be resolved 
   to either of the newly renamed files that were previously in conflict.
   
   Example for two files erroneously versioned as "Va0Ra4Cb17". 
   Their new versions will depend on what the changes were that should 
   have been versioned:
   
   * Forgot to increment Change:   Va0Ra4Cb17 --> Va0Ra4Cb17.1 , Va0Ra4Cb17.2  
     (where the convention shall be used to put the oldest file first).
   * Forgot to increment Release:  Va0Ra4Cb17 --> Va0Ra4.1Cb17 , Va0Ra4.2Cb17  
     (where the convention shall be used to put the oldest file first *and*
     the Change counter shall not be modified).
     
   * Repeatedly Forgot to increment Release (this should really not happen!):  
     Va0Ra4.2Cb17 --> Va0Ra4.3Cb17 , Va0Ra4.4Cb17  
     (amendments shall keep increasing the corresponding VersioningBugFix 
     counter and MUST not introduce new ".1" additions.
 
   
   
 On Hard Errors in Stable Packages (the hard bit)  MUST extend semantic versioning.
================================================================================
 
 
 .. TODO: integrate this section with the one above.
 
 
 
 Is it a Bug or a Feature?  Well in some cases this is a matter of view. In others it is not, including in Science.
 
 Errors need to be corrected. However, how shall this go together with Semantic Versioning? Should each new Error always trigger a Fully blown new version?
 That seems out of proportion (Python 42.3 because there were 42 bugs that were found and thus changed some fine nuance of semantics that nobody may care about (except compiler specialists). 
 
 That can't be right. ==> Need to extend semantic versioning for capabilities to deal with Bug Detection. 
 
 E.g. SemVer Va1.21Rb28.23Cc204.4  = 
 
    - 4th irrelevant bug in c204 change that was related to interna that do not touch the Public Interfaces (non released functionality )
    - 23th bug in this release  (that touched new functionality that has not yet been declared stable, but was already recommended.
    - 21th bug that has affected the semantics of the overall system (i.e. any thing that was stable at 1.0.0 or that was declared stable afterwards). 
    
Think of a better syntax, but we do have to have some retrospective bug tracking facilities in our Versioning / relelase labeling... 
(don't label the bug (yet unknown) but label the released cure). ==> Make it easy to look up if there was a bug found...



    
TODO:   Maybe we also need "Buggy" or "Inconsistent" or "HasBugs" or "Erroneous"  HasErrors (ignore HasWarnings for these purposes)
        to label certain version such retroactively if found?

TODO:   And we need "UnderReview" for anything that was accepted and then is being changed (possibly for the worse??)

    #. Each new release of a DesignDoc that had been accepted by peer-review
       requires re-review before it can be
       accepted again at a certain Stability level (See EDDDa6_). 
       This is not what "UnderReview" means;
       
       Use UnderReview only when there might be a problem that is to be communicated to potential users to say: don't use this that was declared stable until we clear this version again or know more.


   
TODO add SemanticVersioning Algebra LL 
   
   
   
   
   
   
   
Collections and Semantic Versioning
================================================================================


1. Need for minima and maxima in Semantic Versioning of Collections of 
   objects that themselves use semantic versioning. 
   
   
   Somehow we have to separate the set from the elements in Semantic versioning.
   
   a.  Each Set has a semantic version.
   b.  Each Element has a semantic version.
   c.  SemVer 1.0.0 for the Set and all elements in it at the time define
       what is in the Set and must be kept for backwards compatibility reasons.
       
   d.  adding new Elements to the set increments the release if they add
       new functionality. (else only the change counter).
       
   e.  removing old elements (or their functionality) triggers a major
       version increase to indicate the breaking of backwards compatibility.
       
2. Viewing Collections of Semantic versioning objects provides the following 
   info:
   
        max     = determined by the component with the highest SemVersion
        min     = determined by the set with the lowest SemVer
        
   Together they indicate the spead of maturity of components in the set.
   
        ==> record both for EDDs etc in Evolvix, where applicable.
        
        
Eventually: Add illustration:


SemVer of Collection     SemVer of Part A      Part B       Part C   D

0.1.2                           0.1.0           0.0.4       0.0.3

0.1.3                           0.1.1           0.0.4       0.0.3           A change

0.1.4                           0.1.0           0.0.5       0.0.3           B change

0.2.2                           0.1.0           0.0.4       0.1.3           C triggers Release


0.3.1                           0.2.0           0.0.4       0.1.3           A triggers Release

0.3.2                           0.2.0           0.0.4       0.1.3  0.0.1    D triggers change, as not really usable yet 


This shows that SemVer of a collection MUST always be higher than the highest Part SemVers.


Now consider removing functions:

SemVer of Collection     SemVer of Part A      Part B       Part C   D

1.1.2                           1.1.0           1.1.4       1.1.3

2.0.0                           1.1.1           1.1.4       2.1.3           C change

3.0.0                           2.1.0           1.1.5       2.1.3           A change

4.0.0                           1.1.0           1.1.4       3.1.3           C change


and so on....

==> really, plan for keeping old functions around to avoid silly version increases...






     
Compatibility of SemVer and Evolvix Semantic Versioning
################################################################################


Evolvix aims to maintain an automated way for translating between  

* Evolvix Semantic Versioning and
* Semantic Versioning on http://semver.org

even if the syntax is different  (for reasons explained above).

These rules will accomplish this:

#. Use "V", "R", "C" as Prefixes for the Major.Minor.Patch numbers in SemVer.

#. Only use "v", "r", "c" as Prefixes if numbers are below 10 and no
   other complications occur.
   
#. Add "-Q" for Quality to indicate the general state of the code  
   (from 0 = DEV ... to 9 = Release, see the system above).
   
#. Add "M" for the running Merge counter
   (starting with 2- as 0,1 are reserved for NA, Release). 
   
#. Additional Version information can be added after a "." after the Merge counter.

#. Allow adding a "+" to indicate non-empty Meta-information 
   after the Build information 
   
   Example:      Va0Ra0Ca0-Q0Ma2.specialBuild+MetaInfos.24424   

     
To integrate these changes with the most complicated names from SemVer.org
consider this example (where we will assume the lowest Merge number in the 
absence of any other info):

    1.0.0-beta+exp.sha.5114f85.
    Va1.Ra0.Ca0-Q4M2+exp.sha.5114f85.

Given the complexity of such version names, the VaRaCa-Q0Ma system does not
sound too bad for the additional clarity it brings. It will probably 
make the rest of the long name obsolete, resulting in 

    Va1.Ra0.Ca0-Q4M2 
    
if used systematically.




Appendix
################################################################################


Discussion: Most readable Syntax
================================================================================

Winner (for now):

    Va0Ra0Ca0  
        Sorts well and is sort of OK readable, but not great; good
        compromise with length.




Shortlist:

    Va0Ra0Ca0-Q0Ma2   
        Sorts well and is sort of OK readable, but not great.

    Va0.Ra0.Ca0     or      Va0.Ra0.Ca0-Q0.Ma2    
        Best readability of those with explicit Semantic Version info.
        however, this is long.
        
    v0.r0.c0-q0.m2   
        Best readability of those with explicit Semantic Version info.
        length is better
    v0r0c0 
        Almost as compact as 1.2.3   


Idea:   

    allow the "." to be there or not. 
    They are not necessary, because we have other separators,
    but they help readability.
    Downside: allowing the flexibility increases parser complexity.
    
    

Candidates:

    Va0.Ra0.Ca0-Q0.Ma2   
        Best readability of those with explicit Semantic Version info.
        however, this is long.
        
    v0.r0.c0-q0.m2   
        Best readability of those with explicit Semantic Version info.
        length is better
        
    v0r0c0q0m2   

    v0r0c0 
        Almost as compact as 1.2.3   
    
    Va0Ra0Ca0-Q0Ma2   
        Sorts well and is sort of OK readable, but not great.
    
    V0R0C0-Q0M2   
        Has the type info, but reads terrible and doesn't sort well..
    
    V0.R0.C0-Q0.M2   
        Reads a bit better but doesn't sort well.
    
    a0.a0.a0-0.a2  
        Readable and sorts well, but needs external type info on versioning scheme

    0.0.0-0.2       
        Nice and readable, but does not sort well alphabetically and needs external type info on versioning scheme
    







External Definitions of Semantic Versioning 
################################################################################

Here is a full copy of the Specification of Semantic Versioning as given on 
http://semver.org for your convenience. 



Semantic Versioning 2.0.0
================================================================================


Summary
================================================================================

Given a version number MAJOR.MINOR.PATCH, increment the:

#. MAJOR version when you make incompatible API changes,
#. MINOR version when you add functionality in a backwards-compatible manner, and
#. PATCH version when you make backwards-compatible bug fixes.

Additional labels for pre-release and build metadata are available as extensions to the MAJOR.MINOR.PATCH format.


Introduction
================================================================================

In the world of software management there exists a dread place called "dependency hell." The bigger your system grows and the more packages you integrate into your software, the more likely you are to find yourself, one day, in this pit of despair.

In systems with many dependencies, releasing new package versions can quickly become a nightmare. If the dependency specifications are too tight, you are in danger of version lock (the inability to upgrade a package without having to release new versions of every dependent package). If dependencies are specified too loosely, you will inevitably be bitten by version promiscuity (assuming compatibility with more future versions than is reasonable). Dependency hell is where you are when version lock and/or version promiscuity prevent you from easily and safely moving your project forward.

As a solution to this problem, I propose a simple set of rules and requirements that dictate how version numbers are assigned and incremented. These rules are based on but not necessarily limited to pre-existing widespread common practices in use in both closed and open-source software. For this system to work, you first need to declare a public API. This may consist of documentation or be enforced by the code itself. Regardless, it is important that this API be clear and precise. Once you identify your public API, you communicate changes to it with specific increments to your version number. Consider a version format of X.Y.Z (Major.Minor.Patch). Bug fixes not affecting the API increment the patch version, backwards compatible API additions/changes increment the minor version, and backwards incompatible API changes increment the major version.

I call this system "Semantic Versioning." Under this scheme, version numbers and the way they change convey meaning about the underlying code and what has been modified from one version to the next.


Semantic Versioning Specification (SemVer)
================================================================================

The key words "MUST", "MUST NOT", "REQUIRED", "SHALL", "SHALL NOT", "SHOULD", "SHOULD NOT", "RECOMMENDED", "MAY", and "OPTIONAL" in this document are to be interpreted as described in RFC 2119.

#. Software using Semantic Versioning MUST declare a public API. This API could be declared in the code itself or exist strictly in documentation. However it is done, it should be precise and comprehensive.

#. A normal version number MUST take the form X.Y.Z where X, Y, and Z are non-negative integers, and MUST NOT contain leading zeroes. X is the major version, Y is the minor version, and Z is the patch version. Each element MUST increase numerically. For instance: 1.9.0 -> 1.10.0 -> 1.11.0.

#. Once a versioned package has been released, the contents of that version MUST NOT be modified. Any modifications MUST be released as a new version.

#. Major version zero (0.y.z) is for initial development. Anything may change at any time. The public API should not be considered stable.

#. Version 1.0.0 defines the public API. The way in which the version number is incremented after this release is dependent on this public API and how it changes.

#. Patch version Z (x.y.Z | x > 0) MUST be incremented if only backwards compatible bug fixes are introduced. A bug fix is defined as an internal change that fixes incorrect behavior.

#. Minor version Y (x.Y.z | x > 0) MUST be incremented if new, backwards compatible functionality is introduced to the public API. It MUST be incremented if any public API functionality is marked as deprecated. It MAY be incremented if substantial new functionality or improvements are introduced within the private code. It MAY include patch level changes. Patch version MUST be reset to 0 when minor version is incremented.

#. Major version X (X.y.z | X > 0) MUST be incremented if any backwards incompatible changes are introduced to the public API. It MAY include minor and patch level changes. Patch and minor version MUST be reset to 0 when major version is incremented.

#. A pre-release version MAY be denoted by appending a hyphen and a series of dot separated identifiers immediately following the patch version. Identifiers MUST comprise only ASCII alphanumerics and hyphen [0-9A-Za-z-]. Identifiers MUST NOT be empty. Numeric identifiers MUST NOT include leading zeroes. Pre-release versions have a lower precedence than the associated normal version. A pre-release version indicates that the version is unstable and might not satisfy the intended compatibility requirements as denoted by its associated normal version. Examples: 1.0.0-alpha, 1.0.0-alpha.1, 1.0.0-0.3.7, 1.0.0-x.7.z.92.

#. Build metadata MAY be denoted by appending a plus sign and a series of dot separated identifiers immediately following the patch or pre-release version. Identifiers MUST comprise only ASCII alphanumerics and hyphen [0-9A-Za-z-]. Identifiers MUST NOT be empty. Build metadata SHOULD be ignored when determining version precedence. Thus two versions that differ only in the build metadata, have the same precedence. Examples: 1.0.0-alpha+001, 1.0.0+20130313144700, 1.0.0-beta+exp.sha.5114f85.

#. Precedence refers to how versions are compared to each other when ordered. Precedence MUST be calculated by separating the version into major, minor, patch and pre-release identifiers in that order (Build metadata does not figure into precedence). Precedence is determined by the first difference when comparing each of these identifiers from left to right as follows: Major, minor, and patch versions are always compared numerically. Example: 1.0.0 < 2.0.0 < 2.1.0 < 2.1.1. When major, minor, and patch are equal, a pre-release version has lower precedence than a normal version. Example: 1.0.0-alpha < 1.0.0. Precedence for two pre-release versions with the same major, minor, and patch version MUST be determined by comparing each dot separated identifier from left to right until a difference is found as follows: identifiers consisting of only digits are compared numerically and identifiers with letters or hyphens are compared lexically in ASCII sort order. Numeric identifiers always have lower precedence than non-numeric identifiers. A larger set of pre-release fields has a higher precedence than a smaller set, if all of the preceding identifiers are equal. Example: 1.0.0-alpha < 1.0.0-alpha.1 < 1.0.0-alpha.beta < 1.0.0-beta < 1.0.0-beta.2 < 1.0.0-beta.11 < 1.0.0-rc.1 < 1.0.0.


Why Use Semantic Versioning?
================================================================================

This is not a new or revolutionary idea. In fact, you probably do something close to this already. The problem is that "close" isn't good enough. Without compliance to some sort of formal specification, version numbers are essentially useless for dependency management. By giving a name and clear definition to the above ideas, it becomes easy to communicate your intentions to the users of your software. Once these intentions are clear, flexible (but not too flexible) dependency specifications can finally be made.

A simple example will demonstrate how Semantic Versioning can make dependency hell a thing of the past. Consider a library called "Firetruck." It requires a Semantically Versioned package named "Ladder." At the time that Firetruck is created, Ladder is at version 3.1.0. Since Firetruck uses some functionality that was first introduced in 3.1.0, you can safely specify the Ladder dependency as greater than or equal to 3.1.0 but less than 4.0.0. Now, when Ladder version 3.1.1 and 3.2.0 become available, you can release them to your package management system and know that they will be compatible with existing dependent software.

As a responsible developer you will, of course, want to verify that any package upgrades function as advertised. The real world is a messy place; there's nothing we can do about that but be vigilant. What you can do is let Semantic Versioning provide you with a sane way to release and upgrade packages without having to roll new versions of dependent packages, saving you time and hassle.

If all of this sounds desirable, all you need to do to start using Semantic Versioning is to declare that you are doing so and then follow the rules. Link to this website from your README so others know the rules and can benefit from them.


FAQ
================================================================================

How should I deal with revisions in the 0.y.z initial development phase?
    The simplest thing to do is start your initial development release at 0.1.0 and then increment the minor version for each subsequent release.

How do I know when to release 1.0.0?
    If your software is being used in production, it should probably already be 1.0.0. If you have a stable API on which users have come to depend, you should be 1.0.0. If you're worrying a lot about backwards compatibility, you should probably already be 1.0.0.

Doesn't this discourage rapid development and fast iteration?
    Major version zero is all about rapid development. If you're changing the API every day you should either still be in version 0.y.z or on a separate development branch working on the next major version.

If even the tiniest backwards incompatible changes to the public API require a major version bump, won't I end up at version 42.0.0 very rapidly?
    This is a question of responsible development and foresight. Incompatible changes should not be introduced lightly to software that has a lot of dependent code. The cost that must be incurred to upgrade can be significant. Having to bump major versions to release incompatible changes means you'll think through the impact of your changes, and evaluate the cost/benefit ratio involved.

Documenting the entire public API is too much work!
    It is your responsibility as a professional developer to properly document software that is intended for use by others. Managing software complexity is a hugely important part of keeping a project efficient, and that's hard to do if nobody knows how to use your software, or what methods are safe to call. In the long run, Semantic Versioning, and the insistence on a well defined public API can keep everyone and everything running smoothly.

What do I do if I accidentally release a backwards incompatible change as a minor version?
    As soon as you realize that you've broken the Semantic Versioning spec, fix the problem and release a new minor version that corrects the problem and restores backwards compatibility. Even under this circumstance, it is unacceptable to modify versioned releases. If it's appropriate, document the offending version and inform your users of the problem so that they are aware of the offending version.

What should I do if I update my own dependencies without changing the public API?
    That would be considered compatible since it does not affect the public API. Software that explicitly depends on the same dependencies as your package should have their own dependency specifications and the author will notice any conflicts. Determining whether the change is a patch level or minor level modification depends on whether you updated your dependencies in order to fix a bug or introduce new functionality. I would usually expect additional code for the latter instance, in which case it's obviously a minor level increment.

What if I inadvertently alter the public API in a way that is not compliant with the version number change (i.e. the code incorrectly introduces a major breaking change in a patch release)
    Use your best judgment. If you have a huge audience that will be drastically impacted by changing the behavior back to what the public API intended, then it may be best to perform a major version release, even though the fix could strictly be considered a patch release. Remember, Semantic Versioning is all about conveying meaning by how the version number changes. If these changes are important to your users, use the version number to inform them.

How should I handle deprecating functionality?
    Deprecating existing functionality is a normal part of software development and is often required to make forward progress. When you deprecate part of your public API, you should do two things: (1) update your documentation to let users know about the change, (2) issue a new minor release with the deprecation in place. Before you completely remove the functionality in a new major release there should be at least one minor release that contains the deprecation so that users can smoothly transition to the new API.

Does semver have a size limit on the version string?
    No, but use good judgment. A 255 character version string is probably overkill, for example. Also, specific systems may impose their own limits on the size of the string.


About
================================================================================

The Semantic Versioning specification is authored by Tom Preston-Werner, inventor of Gravatars and cofounder of GitHub.

If you'd like to leave feedback, please open an issue on GitHub.

License

Creative Commons - CC BY 3.0 (for the SemVer2.0.0 text above)
