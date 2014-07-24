================================================================================
Evolvix Code Organization
================================================================================

Laurence Loewe


Filename : EDD-a5-Code-Organization.rst             
Version  : v0r2c0
Date     : 2014-07-23
Superseded by : None Supersedes: none  
Updated by: none Updates: none..... (see RFC)


Evolvix Project Code Folder Structure Overview
======================================================================


The following folders exist within the Evolvix top Build structure:

* Build (generated or in place with .gitignore to make sure it is never committed)
* Build_Scripts
* CMake  (differentiating Files to be edited by developers and those that are not to be touched)
* Documentation
* Examples ( example code for trying stuff out)
* Testing  (all high level integration  test case code that is not elsewhere)
* License  (repeat or point to License in Documentation folder)
* Package  ( one big folder wich all immutable + unique package links for download)

  - UniquePackageName1/SemanticVersion1.2.3/CMakeList ( using one build function for downloading and building....)
  - UniquePackageName1/SemanticVersion1.2.3/RepoContentOfPackage (for downloading and building....)
  - UniquePackageName1/SemanticVersion2.3.1/CMakeList (for downloading and building....)
  - UniquePackageName3/SemanticVersion0.0.1/CMakeList (for downloading and building....)
  
  
  
* Source   (== sources of THIS project/repo, incl test cases...)

  - Core    (= enough for command line only use...)
  
    - Packages   (= Packages that are all permanently in core)
    
  - WebGUI  (= mix of browser + node, mostly following Tanners organization)    



Package-Structure
===============================

Each package has the following folders:

* Version   = File with version name + info + ... in format to be specified, right now informal
* Quality   = File with status = from Local to stable in Quality grades specified in EDD-xyz
* Documentation = see struct below
* Examples
* Testing
* Source    (or Source-Dev to distinguish from frozen versions if git is not used for that)
* Dependencies   (Txt with versions, later replace by package manager info)
* License
* CMake   (ideally following E principles...)
* Build_Scripts  (defined scripts for easy use
* Build folder with git-ignore inside to automate integration into x...
 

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
* Manual_Intermediate
* Manual_Introduction
* Manual_Professional
* Manual_Programmer
* Manual_Reference
* Reference                 (human written docs for each function...)
* Reference_Autocompiled   (Doxygen ...)
* Release_Notes
* Tutorials






If you need to do fancier things than what has been shown in this document,
you can mail the list or check Sphinx's `reStructuredText Primer`_.

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html
