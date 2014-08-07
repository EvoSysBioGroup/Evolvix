================================================================================
Name Keywords for EDD File Names
================================================================================

Laurence Loewe

DesignDoc Scope : 
    Explain why we need a DesignDocs Journal and how to run it.
        
Filename        : EDDDb31-Name-Keywords-for-EDD-FileNames.rst     
Version         : v0r0c1 (SemanticVersion)
Date            : 2014-07-31
Stability       : Testing
Importance      : Readability               // = Longterm Important for Navigation   
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion

Comments        :  

ChangeLog:

Modified by Laurence Loewe  on 2014-08-02 version v0r0c2 "Added negative list, general format."
Created  by Laurence Loewe  on 2014-07-31 version v0r0c1 "Start semi-controll over EDD-FileNames."

TODO: review by Seth and then Group





Evolvix EDD FileNames: Why try to control?
================================================================================

Consistency. Readability. Navigability.


General Format for EDD FileNames
================================================================================

Add the sequence of the following Texts to an empty Text "":

    +   "EDD"
    
    +   (   One of the following Alternatives:
    
        - "D" for Design or 
        - "I" for Idea
        
        )
        
    +   Running number as recorded in 
        DesignDocs/Index/AllAssigned_DesignDoc_Identifiers.rst 
        using EDDDa3-Sortable-Counting 
        
    +   "-"
    
    +   Name-Keywords-Brief-or-Explicit-Following-Rules-Below-Separated-By-Minus

  ===== Gives EDD SubFolder in Decision or Idea Folder
  
    +   (   One of the following Alternatives:
    
        - "" = nothing for the most Current Document or 
        - "Va0Ra0Ca0" for older or specific Semantic Version (see EDDDa2_)
        
        )
    
    +   ".rst" for reStructuredText Source File (or .html, .pdf for files built)
    
    
    

Evolvix EDD FileNames: Other Relevant Lists:
================================================================================

See various Keywords lists....


(eventually provide an automated service to keep it all consistent....)



List of Banned Keywords
================================================================================

The following Keywords are banned from EDD filenames,
either because they are too long (wasting precious file-path-space) or
because they are misleading.


Banned Keyword                  Problem and Resolution with 
or Synonym                      --> Pointer to Recommended Keyword


Overview                        Is wasting space. Use --> All (is shorter)
Evolvix-Standard                Is wasting space. Use--> EvxSt (is shorter)



List of Recommended Keywords
================================================================================

Recommended Keyword             Meaning
or Synonym                      or --> Pointer to Recommended Keyword


All                             Overview of a complete and current list of all EDDDs of a particular type
Evolvix-Standard                --> EvxSt
EvxSt                           Abbreviates "Evolvix-Standard" in EDD filenames to save space
Overview                        --> All (is shorter)

Min
Max
Mid 

Data                            Data refers to a LowLevel Storage Format.
API                             API = The functionality specified for x. 

