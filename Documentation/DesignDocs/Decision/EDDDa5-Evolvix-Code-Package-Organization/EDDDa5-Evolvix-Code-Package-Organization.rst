================================================================================
Evolvix Repository Folder Organization
================================================================================

Laurence Loewe
Seth Keel

Filename        : EDDDa5-Evolvix-Code-Package-Organization.rst             
Version         : v0r5c2 (SemanticVersion)
Date            : 2014-07-28
Stability       : Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion


ChangeLog:

Reviewed by Seth Keel and Kurt Ehlert  on 2014-07-28 version v0r5c2 "."
Modified by Laurence Loewe  on 2014-07-27 version v0r5c1 "OK. OnlyMoved File to final destination. Done for now: First part is I think stable. After Review by Seth, Details can be cleaned up."
Modified by Laurence Loewe  on 2014-07-27 version v0r5c0 "OK. Done for now: First part is I think stable. After Review by Seth, Details can be cleaned up."
Modified by Laurence Loewe  on 2014-07-26 version v0r4c1 "KO Intermediate version."
Modified by Laurence Loewe  on 2014-07-25 version v0r3c2 "More cleaning up + overview at beginning"
Modified by Laurence Loewe  on 2014-07-25 version v0r3c1 "Details on Package structure written up"
Modified by Laurence Loewe  on 2014-07-24 version v0r3c0 "Clean up and tighten specification + add CMakeBuildPackage_FunctionDefs"
Reviewed by Seth Keel       on 2014-07-24 version v0r2c0 "Unify all packages of any language and purpose; how to make transition easy"     
Created  by Laurence Loewe  on 2014-07-23 version v0r1c0 "First draft after years of experimenting and many discussions with Seth"

TODO: Review by Seth of part 1 before cleaning up details.
TODO: fix Build/Code_Binary (review by Seth)



Evolvix Project Code Folder Structure Overview
================================================================================

This is an overview of the folder structure presented below in more detail.
Folders end with "/", files end with nothing, links end with "-->". 
Each table-row corresponds to a top level folder.
Since the Evolvix Main Repository Folder layout is nearly identical to the
recommended Repository Folder layout for Packages developed for direct inclusion
into Evolvix, we only report this table once. 

It is up to Package authors to decide where to omit/modify the structure
recommended below; it is up to the Evolvix Code Reviewers and Leadership to 
decide whether to accept a particular set of modifications at a particular 
code stability level (See EDDDa6_). 

+---------------------------------------+--------------------------------------+
| Folder in Evolvix Main Repository     | Brief Comment on Purpose or Content  |
+=======================================+======================================+
|                                       |                                      | 
| AllDownloads/                         | Like the "Build" folder, this is a   | 
|                                       | temporary folder not committed to the| 
|                                       | Repository. It stores all downloads  | 
|                                       | that are made during Building for    | 
|                                       | future reuse to save bandwidth.      | 
|                                       | Name chosen to be next to "Build"    | 
|                                       | to ease deleting them both.          | 
|                                       | Make sure the Paths are Unique       | 
+---------------------------------------+--------------------------------------+
| Build/                                | All deletable auto-generated code    | 
+---------------------------------------+--------------------------------------+
| Build/Documentation_HTML/             | HTML target from reST using Sphinx   |
+---------------------------------------+--------------------------------------+
| Build/Documentation_PDF/              | PDF  target from reST using LaTeX    |
+---------------------------------------+--------------------------------------+
| Build/BuildsystemName/ XCode/make...  | BuildsystemName has XCode Project    | 
|                                       | etc, so several systems can be next  | 
|                                       | to each other.                       | 
+---------------------------------------+--------------------------------------+
| Build/Install_Packages                | Folder: CPack may build >1 installers| 
| Build/Install_Packages/FunctXPlatformY| Each Installer carries Functionality,| 
|                                       | Platform and Version in its name.    | 
+---------------------------------------+--------------------------------------+
| Build/Home_Folder_LatestCompile -->   | Convenience link to a working install| 
|                                       | based on the latest compile          |
|                                       | (IFF possible for Seth)              |
+---------------------------------------+--------------------------------------+
|                                       |                                      | 
+---------------------------------------+--------------------------------------+
| Build_Scripts/                        | Build all-with-one-call for users    | 
+---------------------------------------+--------------------------------------+
| CMake/                                | Dragons. No user serviceable parts.  | 
|                                       | CMake-build infrastructure.          |
+---------------------------------------+--------------------------------------+
|                                       | The following 2 files could help make| 
|                                       | the build system easier by making    | 
|                                       | each package both an independent     | 
|                                       | project and a Package that fits into | 
|                                       | the Evolvix CMake System.            | 
|                                       | Use is TBD by Seth                   | 
+---------------------------------------+--------------------------------------+
| CMakeList.txt                         | Dragons. Explain at top of file that | 
| (TBD by Seth)                         | this is here solely to make it easy  | 
|                                       | to include this project/package into | 
|                                       | other CMake Projects.                |
|                                       | This can't be moved and can't be     |
|                                       | renamed, as CMake expects this name. |
+---------------------------------------+--------------------------------------+
| ?CMakeFunctionBuildPackage.txt        | This file defines the CMake function |
| ?CMakeFunctionBuildPackage_XYZ.txt    | that builds this whole package up to |
| (TBD by Seth)                         | the specification provided (see      |
|                                       | CMakeBuild_NameOfMyLibraryToBeBuilt  |
|                                       | as specified below).                 |
|                                       | The "NameOfMyLibraryToBeBuilt"/"XYZ" |
|                                       | MUST be unique in Evolvix, so these  |
|                                       | Names are centrally managed (ask     |
|                                       | early if you need a name eventually) |
|                                       | TBD by Seth, if this file has a      |
|                                       |                                      | 
|                                       |  - generic name known to CMakeScripts|
|                                       |  - carries the package name "_XYZ" or|
|                                       |  - best lives in CMakeList.txt or    |
|                                       |  - maybe in the CMake folder.        |
|                                       |                                      | 
+---------------------------------------+--------------------------------------+
|                                       |                                      | 
+---------------------------------------+--------------------------------------+
| Documentation/                        | reST sources to build formatted docs.| 
|                                       | Of the following folders only use    |
|                                       | what you need, avoid introducing new |
|                                       | folders, do not make up new names for|
|                                       | what is essentially the same concept.|
|                                       | Collect Docs content scraps early on.| 
|                                       | Leave formatting for later doc stage.|  
|                                       | Each folder here has its own build   |
|                                       | code stored in itself to allow for   |
|                                       | independent layout for each folder.  |
+---------------------------------------+--------------------------------------+
| Documentation/_Start_Here/            | Quick intro overview of all folders: |
|                                       | What-is-where help. Replaces ReadMe. |
+---------------------------------------+--------------------------------------+
| Documentation/DesignDocs/             | Authoritative Source on Design of    |       
|                                       | this system and how it evolved.      |
|                                       | Has immutable DesignDocDecision (DDD)|
|                                       | and DesignDocIdea (DDI) numbers that |
|                                       | document it all like a journal       |
|                                       | (`see RFC system                     |
|                                       | <http://www.ietf.org/rfc.html>`_).   |
+---------------------------------------+--------------------------------------+
| Documentation/DesignDocs/_Start_Here  | Quick intro overview for DesignDocs  |              
+---------------------------------------+--------------------------------------+
| Documentation/DesignDocs/Decision/    | DDD-# = Design_Document_of_Decision-#|
|                                       | Immutable Journal of Decision DDDs   | 
|                                       | The first few are reseved to spell   |
|                                       | out some general best practices.     |
|                                       | A new Package can copy/adapt the     |
|                                       | Evolvix counterparts as long as they |
|                                       | change the name of the "Journal" and | 
|                                       | make it impossible to confuse these  |
|                                       | (see License for details).           |
+---------------------------------------+--------------------------------------+
| Documentation/DesignDocs/Idea/        | DDI-# = Design_Document_of_Idea-#    |
|                                       | Immutable Journal of Idea DDIs       |         
|                                       | Decisions are more permanent,        | 
|                                       | Ideas more fleeting and will use more| 
|                                       | numbers during evaluation.           | 
|                                       | Each project needs "scrap-space" for | 
|                                       | developing ideas. This is the        | 
|                                       | scrap-space idea-workbench for       | 
|                                       | Evolvix eventually producing         | 
|                                       | positive (Do) or                     | 
|                                       | negative (Don't)                     | 
|                                       | Decisions. Since already formatted as| 
|                                       | reST, moving a matured Idea from DDI | 
|                                       | to DDD is quick. Use Confluence if   | 
|                                       | such quick moves are not important.  | 
+---------------------------------------+--------------------------------------+
| Documentation/DesignDocs/Index        | Mutable collection of indices making | 
|                                       | it easy to navigate the DDD and DDIs |              
+---------------------------------------+--------------------------------------+
| Documentation/DesignDocs/Intro        | Mutable introduction to current state| 
|                                       | of design, pointing to DDDs/DDIs.    |         
+---------------------------------------+--------------------------------------+
| Documentation/ExampleCode/            | Any Code examples that demonstrate   |
|                                       | use of this Package                  |
+---------------------------------------+--------------------------------------+
| Documentation/HowTo/Beginner/         | Practical steps to help beginners    |
|                                       | with specific tasks. No big picture. |
+---------------------------------------+--------------------------------------+
| Documentation/HowTo/Teacher/          | ... same for teachers                |
+---------------------------------------+--------------------------------------+
| Documentation/HowTo/General/          | ... same for general/advanced users  |
+---------------------------------------+--------------------------------------+
| Documentation/HowTo/Programmer/       | ... same for programmers             |
+---------------------------------------+--------------------------------------+
| Documentation/HowTo/Administrator/    | ... same for admins                  |
+---------------------------------------+--------------------------------------+
| Documentation/index.html              | Index to main file in _Start_Here    |
+---------------------------------------+--------------------------------------+
| Documentation/International/          | For translations as they appear      |
|                                       | replicate this docu-folder inside    |
|                                       | a language folder in here.           |
+---------------------------------------+--------------------------------------+
| Documentation/Legal/                  | Actual License Texts etc Legal Info  |
+---------------------------------------+--------------------------------------+
| Documentation/Manual/Beginner/        | More coherent presentation of the    |
|                                       | bigger picture for Beginners.        |
+---------------------------------------+--------------------------------------+
| Documentation/Manual/Teacher/         | ... same for teachers                |
+---------------------------------------+--------------------------------------+
| Documentation/Manual/General/         | ... same for general/advanced users  |
+---------------------------------------+--------------------------------------+
| Documentation/Manual/Programmer/      | ... same for programmers             |
+---------------------------------------+--------------------------------------+
| Documentation/Manual/Administrator/   | ... same for admins                  |
+---------------------------------------+--------------------------------------+
| Documentation/Reference_Manual/       | Human written docs for each function |
+---------------------------------------+--------------------------------------+
| Documentation/Reference_Auto/         | Auto compiled from Code by Doxygen...|
|                                       | Put here what is to be added to the  |
|                                       | content collected from source code.  |
|                                       | The actual full compilation will then|
|                                       | be in the Build folder.
+---------------------------------------+--------------------------------------+
| Documentation/Release_Notes/          | What changed between versions summary|
+---------------------------------------+--------------------------------------+
| Documentation/Tutorials/              | Making it most easy to start         |
+---------------------------------------+--------------------------------------+
|                                       |                                      | 
+---------------------------------------+--------------------------------------+
| License   --> Documentation/Legal/    | Make it easy to find the License     |
+---------------------------------------+--------------------------------------+
|                                       |                                      | 
+---------------------------------------+--------------------------------------+
| Source/                               | All source code specific to this     |
|                                       | project/package. Here a minimalist   |
|                                       | command line version of Core Evolvix.|
|                                       | (WebGUI is extra Package).           |
|                                       | Any code structure is OK, but        |
|                                       | headers for external use need to be  |
|                                       | - known to CMake                     |
|                                       | - easy to include by other packages  |
|                                       | TBD by Seth (see Headers folder)     |
+---------------------------------------+--------------------------------------+
| Source/include/ProjectName/*.hpp      | All headers to be included for       |
|                                       | external use of the Package are here.|
+---------------------------------------+--------------------------------------+
| Source/testing/                       | All code that tests everything here, |
|                                       | Can call all tests of all packagers  |
|                                       | and subtests. Testing is not optional|
|                                       |  but using this folder is here is    |
|                                       | optional.    TBD common interfaces   |
|                                       | for tests of external Packages Seth  |
+---------------------------------------+--------------------------------------+
|                                       |                                      | 
+------------------------------------------------------------------------------+
| PackageInfo.txt::    Manual format for now, more organized in future.        |
|                                                                              |
|    * Name          = Official Name of Package (must be unique in Evolvix)    |
|    * Version       = Version identifier of the current version (see EDDDa2_) |
|    * Stability     = Stability of API status as specified in EDDDa6          | 
|                      {Local, Experimental, ... Stable, ...Deprecated}        |
|    * License       = Not text, just Type for automated lookups.              |
|    * PackagesNeeded= Text specifying versions of packages needed             |
|    * Dependencies  = Names+versions of Dependencies that are not Packages    |
|    * Info          = An Evolvix Infoblock on this PackageRelease             |
|    * ChangeLog     = What changed from the last version(s)                   |
|                                                                              |
+------------------------------------------------------------------------------+
|                                       |                                      | 
+------------------------------------------------------------------------------+
| Packages/                             | PackageStore for all Packages used.  |
|                                       | Decision: ALL packages go in here    |
|                                       | and are managed by CMake.            |
|                                       | Should we decide to also use another |
|                                       | system to manage packages at the     |
|                                       | Evolvix level in addition to this,   |
|                                       | then its PackageStore will get a     |
|                                       | different name (eg. PackagesNode...).|
|                                       | - PackageNames are controlled and    |
|                                       |   must be unique.                    |
|                                       | - Package code itself is stored in   |
|                                       |   external repositories. The Evolvix |
|                                       |   Repository only stores the code    |
|                                       |   needed for integrating the external|
|                                       |   Package into Evolvix. This allows  |
|                                       |   the easy integration of independent|
|                                       |   Packages into Evolvix.             |
|                                       | - External Dependencies that do not  |
|                                       |   use the Evolvix CMake system       |
|                                       |   MUST be managed by the Package and |
|                                       |   MUST be stored in "Dependencies".  |
+---------------------------------------+--------------------------------------+
| Packages/PackageNameX_EvolvixUnique/  | The Package_Home_Folder              |
+---------------------------------------+--------------------------------------+
| Packages/PackageY/VersionString/      | Package_Version_Home_Folder          |
|                                       |                                      | 
|                                       | This is the folder where the         |
|                                       | actual code of the package lives IFF |
|                                       | it follows the Evolvix Guidelines    |
|                                       | EXACTLY.                             |
|                                       | It then MUST have exactly the same   |
|                                       | folder layout as the Evolvix Repo    |
|                                       | described here to help make it       |
|                                       | easier to treat all packages in a    |
|                                       | consistent way. VersionString uses   |
|                                       | - semantic versioning (see EDDDa2_)  | 
|                                       | - any version string(but see EDDDa2_)|  
|                                       | - format allows automatic distinction|  
|                                       |                                      | 
|                                       | If the external Package does NOT     |
|                                       | follow EXACTLY the layout required   |
|                                       | by Evolvix, but the missing          |
|                                       | functionality is easily added,       |
|                                       | then this is done by code here.      |
|                                       | It uses the Evolvix Repository to    |
|                                       | supplement missing functionality or  |
|                                       | point to its location in the         |
|                                       | external package.                    |
|                                       |                                      | 
|                                       | IF such adaptation is necessary,     |
|                                       | then Store the external package in   |
|                                       | the Dependency folder.               |
|                                       |                                      | 
|                                       | See the transition policy below for  |
|                                       | how to handle versions in headers    |
|                                       | while Seth determines a good policy  |
|                                       | for CMake to automate this           | 
+---------------------------------------+--------------------------------------+
|                                       |                                      | 
+------------------------------------------------------------------------------+
| Dependencies/                         | ALL package specific dependencies    |
|                                       | MUST go here IF they are managed by  |
|                                       | the local build system of the package|
|                                       | and are NOT managed by the Evolvix   |
|                                       | CMake Build system.                  |
|                                       |                                      | 
|                                       | We may end up having to put all      |
|                                       | dependencies here unless there is a  |
|                                       | way for the general CMake system to  |
|                                       | select the right packages for any    |
|                                       | given build from the general pool of |
|                                       | Packages in its Store.               |
|                                       | TBD by Seth if this can me made to   |
|                                       | work recursively with a reasonable   |
|                                       | amount of effort.                    |
|                                       | Until then all dependencies are in   |
|                                       | this folder and managed by the       |
|                                       | Package's own CMake.                 | 
+------------------------------------------------------------------------------+

              
              
              
              

Content of each Evolvix Package_Version_Home_Folder
================================================================================

Each CMake Package_Version_Home_Folder has the following path:

EvolvixRepository/Packages/Package_Home_Folder/Package_Version_Home_Folder/

This folder is organized in exactly the same way as the Evolvix Repository
and in fact should be its own Package specific repository.



Adapting to different layouts in External Repositories
--------------------------------------------------------------------------------

Needless to say, not every folder in the Evolvix Repository layout above 
has to be present in each Repository. It is up to the owners of the 
repository to determine which parts to use or not. However, if the package
uses functionality that is in the scope of one of the folders defined above,
then it MUST use the folder names specified above to maintain consistency.

If a package has been developed independently or chooses not to conform 
to the format specified here, then an Interface Adapter must be written that
conforms to the Evolvix Package Specification. It will:

- Store the external package in its Dependency folder
- Use the Evolvix Repository Layout defined above to point to or supplement the
  functionality provided by the external package.




AllDownloads/ is a Cache for External Repository Code
--------------------------------------------------------------------------------

CMake will attempt to download the requested version of external packages, which 
should under no circumstances be committed to the Evolvix Repository.

To avoid unnecessary repeated downloads and a clear organization, all these
downloads must be stored at  

EvolvixRepository/AllDownloads/

The recommended structure inside of this folder is: 

    Package_Home_Folder/Package_Version_Home_Folder/

but CMake is free to organize this differently. 

Package CMake scripts that download something MUST be able to store it
in a location that can be set by CMake automatically whenever that Script is 
called as with the Build folder that must remain flexible; this requirement adds
the parameter "AllDownloads_Folder" to the CMakeBuildPackage Function API
for each package.




Handling Versions in Folder Paths, CMake and Headers
--------------------------------------------------------------------------------

Repeat from above:

+---------------------------------------+--------------------------------------+
|                                       | See the transition policy below for  |
|                                       | how to handle versions in headers    |
|                                       | while Seth determines a good policy  |
|                                       | for CMake to automate this           | 
+---------------------------------------+--------------------------------------+


**Transition plan**

Very rough tentative roadmap with no dates attached:

1. Keep version in the path of include headers as for now

2. Seth hardcodes the version into CMake (=> upgrade == 1 CMake change vs many includes)

3. Seth finds a dynamic way to adjust the version in CMake so the requested
   version is pulled down from the repository and compiled.
   

TODO: Specify examples for how include paths will look like for

 - Evolvix
 - Packages in evolvix including other packages
 - ...





Recommended Package-Structure for Independent Packages developed for Evolvix
================================================================================

Same as above if possible, else write an Adaptor Package as described above.

  
  
  
  


Calls to the CMakeBuildPackage Function Family 
================================================================================ 

Eventually each package should get a CMake function that, if called with 
the right parameters, builds everything that Evolvix needs to work.


This function should be as regular as possible with the following Semantics:
    
    CMakeBuild_NameOfMyLibraryToBeBuilt (   
        
        Version_RequestedFor_Build_Min
        Version_RequestedFor_Build_Max
        
        Stability_Requested_Min
        Stability_Requested_Max
        
        BuildType                           (Debug, Release,     maybe Release-Debug (only eventually))
        
        Build_Folder                        (any path in a bigger folder; have default inside of Repo, if nothing given)
        AllDownloads_Folder                 (any path in a bigger folder; have default inside of Repo, if nothing given)
        
        License_MustBeCompatibleWith           
        
        Optimization_Level_Release          // ignored if no differences are offered (If that is a choice needed)
        
        Cores_UsableFor_ParallelBuild       (Default = 2? or 8? or 32?)   /// test for low powered RAM to avoid crashing a machine when building.
        
        Build_Documentation                 (Default = false or not)
        
        Build_Static_Or_Dynamic             (default "Static") if dynamic not averrable, then error
        
        Build_Target                        ("TargetString"   == only build if supported, else return error message or warning)
        
        
    ) 
    
    /// to be expanded by Seth as needed during implementation at some point in the future... 
  
Where the standard location of this function in the repository layout will be
is to be determined (see repeat from above):

+---------------------------------------+--------------------------------------+
| ?CMakeFunctionBuildPackage.txt        | This file defines the CMake function |
| ?CMakeFunctionBuildPackage_XYZ.txt    | that builds this whole package up to |
| (TBD by Seth)                         | the specification provided (see      |
|                                       | CMakeBuild_NameOfMyLibraryToBeBuilt  |
|                                       | as specified below).                 |
|                                       | The "NameOfMyLibraryToBeBuilt"/"XYZ" |
|                                       | MUST be unique in Evolvix, so these  |
|                                       | Names are centrally managed (ask     |
|                                       | early if you need a name eventually) |
|                                       | TBD by Seth, if this file has a      |
|                                       |                                      | 
|                                       |  - generic name known to CMakeScripts|
|                                       |  - carries the package name "_XYZ" or|
|                                       |  - best lives in CMakeList.txt or    |
|                                       |  - maybe in the CMake folder.        |
|                                       |                                      | 
+---------------------------------------+--------------------------------------+

  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  

Additional Details  TODO: Text above is up to date and consistent. Below is not.
================================================================================

TODO: Discuss text above with Seth before cleaning up text below.




Evolvix Project Code Folder Structure  (OKO  NEEDS UPDATING)
--------------------------------------------------------------------------------


The Evolvix Project lives in what can be called the 
    
    * Evolvix Repository             which is equivalent to  
    * Evolvix Main Repository        which is equivalent to  
    * Evolvix Developer Home


It has the following top level folders within:

* Build 
   
   - generated if absent  
   - generally gitignored to make sure it is never committed to a repository
    
* Build_Scripts

    - all scripts that any user would ever want to call to build everything
    - different scripts for different build purposes are OK (within reason)

* CMake  

    - has all files needed for CMake to build everything
    - clearly marks files to be edited by developers (eg to add a library...)
    - clearly marks files that are not to be touched

    
* Documentation

    - standard structure to make it easy to prepopulate docu with scraps 
      that help later to write the docs. Only have the folders that are needed.
    - see below for standard structure.
    
* Examples 

    - example code for trying stuff out for newcomers
    
* Testing  

    - all high level integration  test case code that is not elsewhere
    - different from examples, because it has to cover rare edge cases
    
* License  

    - just point to License in Documentation folder
    
  
* ????? Seth to sort out  Source/Core   or  Core ???

    - all the sources needed for building a command line usable Evolvix install
    - only include code that does not belong to another package
    - include some test cases where appropriate 
    - all packages needed for Core are still in the big main Package folder,
      marked as "Core" to be as uniform as possible for a future package manager
    - packages that are used in Core must reach the "Stable" Level to 
      ensure we can provide backwards compatibility.
    - future C++ etc package management system will help manage it all
    - Think of this as the "Evolvix-Core"-package


* Source/WebGUI  ???   or separate package Evolvix_WebGUI...

    - all the sources needed for building WebGUI usable Evolvix install
    - only include code that does not belong to another package
    - include some test cases where appropriate (mocha, robotest)
    - all packages needed for WebGUI are still in the big main Package folder,
      marked as "Core" to be as uniform as possible for a future package manager
    - packages that are used in WebGUI must reach the "Stable" Level to 
      ensure we can provide backwards compatibility.
    - use Node package mangagement system (Node Server)
    - Think of this as the "Evolvix-WebGUI"-package



* Package  

                                - one big folder with all immutable + unique package links for download)
                            
                                        UniquePackageName1 == ONLY unique library name and NOT any Language in the name (multi-lang projects??) Put Lang in Package folder...
                                                           === uniqueness is guaranteed by us talking for now (and in the future by some package management automatism that guarantees it..
                                                
                                
                                      - UniquePackageName1/1.2.3/CMakeLists.txt         ( the reserved CMAKE MAIN starter file name.....  using one build function for downloading and building....)
                                      - UniquePackageName1/1.2.3/PackageRepository ( could be git or svn or etc or unzipped file.... as long as CMake knows how to work with this.... using one build function for downloading and building....)
                                                    PackageRepository  could be 
                                                        - a submodule in git
                                                        - a directly populated source folder that will be moved out at some point in the future
                                                        - a CMake mediated download form an independent project....   === we have a Gitignore on THIS (ie. don  t commit this...)
                                                            if downloaded a copy will be kept either at one folder up or in the Evolvix Developer Folder.. (Seth will test...)
                                                
                              
                                      - UniquePackageName1/SemanticVersion1.2.3/RepoContentOfPackage (for downloading and building....)
                                      - UniquePackageName1/SemanticVersion2.3.1/CMakeList (for downloading and building....)
                                      - UniquePackageName3/SemanticVersion0.0.1/CMakeList (for downloading and building....)

   
  



-----replace above by commit from Uni------



* Package
    
    - Goal: one big folder with all packages of any language.
        
        - We have a gradual mix of Languages that differentiate from
          similar (C89, C99 (or just C?), C++98, C++11, C++14 (or just C++/C?))
          to very different (C++ vs JavaScript): No point in trying to 
          classify by drawing some arbitrary boundaries.
        - Packages may become compatible to newer versions or have different
          language bindings.
        - Packages may genuinely use completely different languages.
        
      Conclusion: Do not try to sort languages. Leave it to package names
      to specify where they belong to, if needed.
      
    - Name: "Packages", not "Modules". 
      Purpose: Reserve "Modules" for LLVM-Modules, so it is easy to differentiate
      when talking about it. Evolvix units of code are "Constructs", which could
      be external Packages or be compiled to LLVM-Modules.
      
    - TODO Resolve Question: Should we consider this alternative:    ??????????
      Potentially create::
       
          one Package folder for each Package-management mechanism
          
      This would make it easier to transition from one package manger to
      another or help each package manager determine more easily its 
      range of responsibilities. Potential Package Folders:
      
        - Package_Node              = managed, downloaded and 'built' by Node
        - Package_CMake_Download    = downloaded and built by CMake
        - Package_CMake             = built by CMake in main-repo as we have for all of them at the moment (do a separate one for CMake using sub-repos?) 
        - Package_Evolvix           = Evolvix code that is actually a package (eg. Evolvix Standard Library or some other contribution)    
      
      More such folders if ever we need more different package managers 
      (eg. Python PyPi, etc...) or if we write a new package manger (eg. 
      based on Nix (http://nixos.org/nix) or other such ideas)
      
    - Goal: make packages as independent as possible.
      Why:  make it easy for author to get credit for their work and facilitate its use in other projects as well. 
      How:  each package should be its own repository, 
      but must meet certain standards to be accepted into Evolvix 
      at a certain stability level. GitHub now provides a citable DOI for
      any repositories there, a big plus for any academic work.

      
    - Structure of a Package Folder:
      At least for Packages in Package_CMake_Download and Package_CMake
      the following folder structure and paths shall be used::
      
        Evolvix_Developer_Home/Packages/CMake/Download/  = Package_Store_Folder
        PackageNameXYZ_GuaranteedToBe_Unique/           = Package_Home_Folder
        1.2.4-Beta2/                                    = Package_Version_Home_Folder        
    
    - Notes on Versioning:
      
        - Package_Version_Home_Folder may use non-semantic Versioning for 
          experimental and other non-stable packages and allows for gaps to match  
          external versioning schemes used by a given project. 
          Treat versioning info as a string to enable the inclusion of 
          HotFix, beta and other fine-grained versioning information.
        - Goal for Non-Stable packages: 
          Recommended: Should use Semantic Versioning (see http://semver.org) 
          for all packages at the Evolvix Level.
          Allowed: This can lead to diverging version-numbers for 
          external projects that do not use semantic versioning.
          Allowed: Skip an externally published version if that is not needed
          in Evolvix.
          Allowed: Use only parts of an external API for Evolvix.
          If only parts of an API are used, then this should be repackaged as a 
          new API in a new library that depends on the external one and that
          uses semantic versioning for the new API. Such libraries MUST choose
          a name that is similar but different from the original library to
          indicate this (eg. by appending _EvolvixAPI or _BasicAPI or other...).
        - Goal for Stable packages: 
          Requirements: 
            
            - MUST use Semantic Versioning (see http://semver.org) 
              for all packages at the Evolvix Level.
            - MUST use a name that name that indicates any external
              package that this is derived from (if any; but see trademarks) and 
              MUST indicate differences from the external package to avoid
              confusion with the external package itself.
            - Allowed: This can lead to diverging version-numbers for 
              external projects that do not use semantic versioning,
              but confusion is low, as the Evolvix package has a different name.
            - Allowed: Skip an externally published version if that 
              is not needed in Evolvix. Not a problem, since these are 
              two different packages that can evolve independently. 
        
        - MUST differentiate each version made available in Evolvix.
          Purpose: allow different versions to live next to each other without 
          conflicting names and forcing upgrades on unrelated code.
          The different paths make it easy to include version specific headers;
          but this can lead to link problems, if different versions are used
          in the *same* executable. 
          Future: we will develop automated mechanisms for addressing link 
          conflicts more systematically; for now there are not that many potential conflicts.
          In no case is there a reason to force the same version upgrades 
          on different *independent* executables if upgrading only a single
          executable.
          
        - MUST differentiate Semantic and non-semantic Versions in Format
          of the version number. 
          
            - Non-semantic Versions: String of any format except for one
              that looks like the SemanticVersionFormat described next.
              If a project is to be referenced that uses the 
              SemanticVersionFormat below, then prefix the name by
              "External_" to enable easy automatic differentiation between
              the Evolvix managed Semantic versions and other versioning schemes.
            - Semantic Versions MUST all use the following 
              SemanticVersionFormat. Example::
              
                Va0Ra0Ca1
                
              where::
              
                V = Version
                R = Release
                C = Change
              
              and:: 
              
                a0, a1, a2, ... a9, b10, b11, ... b99, c100, c101, ...
              
              are Sorted Counting Numbers (See TODO EDD-??), which ensure that
              any alphabetical sorting based on any of these counts produces
              a sequence that is identical with the numerical meaning
              (without having to have many silly leading zeros).
              
              

Content of each Evolvix Package_Version_Home_Folder  (OKO  NEEDS UPDATING)
--------------------------------------------------------------------------------

At least for Packages in Package_CMake_Download and Package_CMake
the following folder structure and content shall be used *inside* of each
Package_Version_Home_Folder::

Each package has the following files:

-   "CMakeList.txt" 
    This filename is fixed and required as such by CMake, so that cannot 
    be changed.
    Open Question:
    Does this define the big comprehensive 
    CMakeFunctionBuildingPackage_NameOfPackage
    (see below) or does this Actually build the project as a stand a lone?
    
-   "CMakeFunctionBuildingPackage_NameOfPackage.txt" 
    TODO: Decide if this is in an dedicated file, maybe to make it easier
    to swap these functions or have different ones for different uses....
    If the package already uses CMake, then simply call the corresponding
    CMake script. Mandatory: CMake of Evolvix must be able to find this
    automatically without having to adapt code inside of CMake.
    
-   "PackageInfo.txt"
    Contains the following information, currently in an unstructured
    format; later this will be a structured format (TBD):
 
    * Version       = Version name
    * Stability     = File with status = from Local to stable in Quality grades specified in EDD-xyz
    * License       = don't give text here, that should be in the Docu folder; Just indicate the Type for automated or quick lookups.
    * Dependencies  = Text specifying versions of other packages needed for building or using this, later replace by package manager info)
    * Info          = An Evolvix Infoblock on this PackageRelease
    * ChangeLog     = What changed from the last version(s) made available in Evolvix


Each package has the following folders   (as needed for now in the E repostory , but that doesnt scale well, so we will rethink where to put this in the future. but for now lets collect this info in the E repo):

                            
                            File for Package-Info-File
                                * Version   = File with version name + info + ... in format to be specified, right now informal
                            
                                * Languages   = list all language or compiler dependencies....
                            
                                * Stability   = File with status = from Local to stable in Quality grades specified in EDD-xyz
                                * Dependencies-Config   ( (should just point to other packages, here this is Txt with versions, later replace by package manager info)
                                * License
                            

                                    
                                    
                                    * Documentation = see struct below
                                    
                                    * Examples
                                    * Testing           (at the Evolivx CMake level...)
                                    
                                    
                                    * Source    ( the actua or external source code ..... or Source-Dev to distinguish from frozen versions if git is not used for that)
                                    
                                      // probably should be in source repo.......
                                        * CMake     (ideally following E principles...)
                                        * Build_Scripts  (defined scripts for easy use
                                    
                                        // *No build folder here, should all be in big build folder (unless that project wants an indpedent build folder here for other occasions) Build folder with git-ignore inside to automate integration into x...
                                      =======
 
Each package has the following folders:

* "Documentation":  (see below for more details)

* "Examples": Easy way in using example code.

* "Testing": Rare edge case testing. 

* "Source": store actual source code here; include dependencies here only if
  necessary; 
  
* "Package" (or Packages-folders): any external packages that might be needed.
  Ideally dependencies are kept as separate projects that are linked
  in the same way as done here for Evolvix (to avoid the need to rebuild the
  same package for numerous occasions, even if all use the same version;
  however, this is not mandatory.)
  
* "CMake":  following the Evolvix specifications etc on this  

* "Build_Scripts": defined scripts for easy building of the package (as needed)

* "Build": a folder that is set up to be git-ignored it it exists and that
  can always be deleted, as it is easy to recreate using the corresponding 
  Build_Script. However, it must also be easy to remap the Build folder to any
  external location (e.g. the Build-folder of Evolvix as a whole).
  



Recommended Package-Structure for Independent Packages developed for Evolvix
================================================================================

Independent projects can develop any way they like to accomodate a broad 
range of needs and legacy structures. To simplify the review for and
inclusion into the Evolvix system, we recommend using the same 
high-level project structure as described above for the 
Content of each Evolvix Package_Version_Home_Folder. 

If an external Package provides all the information needed by Evolvix, then
there is no need to set up corresponding structures in the
Evolvix Package_Version_Home_Folder, as it will be enough to provide simple
soft-links to the corresponding files/folders in the external Package. 

If an external Package cannot provide all the information needed by Evolvix,
then the Evolvix include will add whatever is needed in addition to what the
Package already provides and then point to whatever Package information
exists for more details.


  