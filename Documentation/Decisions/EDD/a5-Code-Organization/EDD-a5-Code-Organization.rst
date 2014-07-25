================================================================================
Evolvix Code Organization
================================================================================

Laurence Loewe


Filename : EDD-a5-Code-Organization.rst             
Version  : v0r3c0
Date     : 2014-07-23
Superseded by : None Supersedes: none  
Updated by: none Updates: none..... (see RFC)


Evolvix Project Code Folder Structure Overview
======================================================================


The Evolvix Project lives in what can be called the 
    
    * Evolvix Main Repository   or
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
    
  
* Source_Core

    - all the sources needed for building a command line usable Evolvix install
    - only include code that does not belong to another package
    - include some test cases where appropriate 
    - all packages needed for Core are still in the big main Package folder,
      marked as "Core" to be as uniform as possible for a future package manager
    - packages that are used in Core must reach the "Stable" Level to 
      ensure we can provide backwards compatibility.
    - future C++ etc package management system will help manage it all
    - Think of this as the "Evolvix-Core"-package


* Source_WebGUI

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

    - one big folder wich all immutable + unique package links for download)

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
  
  




Package-Structure
===============================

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
 

Documentation-Structure
===============================

The following files/folders are in the documentation folder if appropriate. 
If not needed, then omit and put in place only once needed. 
Use consistent names across E projects to make it easier for users to navigate
projects.

* _Start_Here
* Decisions                     EDD + EDI Logs / Journal
* Evolvix-UserDocs-Sphinx
* HowTo_Beginner
* HowTo_Intermediate
* HowTo_Professional
* HowTo_Programmer
* index.html
* International             Any translations duplicate this inside of their language folder... 
* Legal
* Manual_Beginner
* Manual_       Intermediate
* Manual_Introduction
* Manual_Professional
* Manual_Programmer
* Manual_Reference
* Reference                 (human written docs for each function...)
* Reference_Autocompiled   (Doxygen ...)
* Release_Notes
* Tutorials


CMake-Function-Call for each package
======================================

Eventually each package should get a CMake function that, if called with 
the right parameters, builds everything that Evolvix needs to work.


This function should be as regular as possible with the following Semantics:
    
    CMakeBuild_MyLibraryToBeBuilt (
        
        Version_RequestedFor_Build_Min
        Version_RequestedFor_Build_Max
        
        Stability_Requested_Min
        Stability_Requested_Max
        
        BuildType   (Debug, Release,     maybe Release-Debug (only eventually))
        
        Build_Folder    (any path in a bigger folder; have default inside of Repo, if nothing given)
        
        License      
        
        Optimization_Level_Release   (If that is a choice needed)
        
        Cores_UsableFor_ParallelBuild    (Default = 2? or 8? or 32?)
        
        
        Build_Documentation (Default = true or not)
        
        Build_Static_Or_Dynamic    (default "Static")
        
        
        Build_Target ("TargetString"   == only build if supported, else return error message or warning)
        
        
    ) 
    


If you need to do fancier things than what has been shown in this document,
you can mail the list or check Sphinx's `reStructuredText Primer`_.

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html
