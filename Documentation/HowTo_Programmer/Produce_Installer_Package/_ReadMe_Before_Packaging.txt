This folder will contain all shippable documentation that will be installed
along with Evolvix for ready reference.

This docu is currently developed in a separate 
Documentation repository ("Evolvix-user-docs") 


-----------------
To release: 
-----------------

0. Build the ReST files using Sphinx.... (Todo Add details)


1. Move a copy of these folders from repository "Evolvix-user-docs" to here:
         - Tutorials
         - Manual
         - CheatSheet
         - Release_Readme_Files
         
         
            Do not forget the invisible .gitignore file!
            
            

2. Make sure the "help" and "index" files link to the corresponding landing pages.




-----------------
Long-term: 
-----------------

Integrate Docu into the main repository folder. 

Reason: 
1. Makes it easier to enforce that
   documentation is done by the time something gets released. 
2. Documentation for a certain commit is more in sync
   (at least there are no 2 repositories that could get out of sync).
   
Goal: have an integrated work flow step, like the Condor team.