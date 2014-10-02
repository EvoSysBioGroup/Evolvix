******************************************************************************************
Organization of Evolvix Home Folder
******************************************************************************************

This is for the CommandLine version only.


Description of Files and Folders 
------------------------------------------------------------------------------------------ 

When downloaded, the Evolvix installation package is a zipped copy  
of the standard **Evolvix Home Folder** for the selected operating system and release,
only with all Quest Results removed.
The Evolvix Home Folder Content Table below describes all the files that should be there.


List of Files that can be changed by the User 
------------------------------------------------------------------------------------------ 
All files that merit any type of modification from any user are denoted as such in the
Evolvix Home Folder Content Table below, along with the expertise needed to do so.



Evolvix Home Folder Content Relevant for Beginners 
------------------------------------------------------------------------------------------ 

+----------------------------+-------------------------------------------+---------------+ 
| File/Folder                | Description                               | Changeable    | 
| in Evolvix Home Folder     | of what it does                           | by user?      | 
+============================+===========================================+===============+ 
| Evolvix                    | Binary executable that starts processing  | No            | 
|                            | the Quest you specify at the command line.|               |
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| help.html                  | Entry page for all documentation.         | No            | 
|                            | Open on command-line using ``open`` (Mac) |               | 
|                            | or ``start`` (Win) commands.              |               | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| online-documentation-html  | All documentation is in this folder:      | No,           | 
|                            | quickstart, tutorials, manuals,           | but it is all | 
|                            | known bugs, examples, license info, ...   | searchable.   | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Default_Quest.Evolvix.txt  | This file will be called if no other Quest| Yes.          | 
|                            | is specified when calling Evolvix.        | Or rather:    | 
|                            | Recommendation: Copy code from here to    | Write         | 
|                            | jumpstart your own Quest writing.         | your own.     | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Results/                   | All results of a Quest are stored here.   | Deletable.    | 
|                            | Quests are timestamped.                   |               | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Results/                   | Results of the latest Quest run are       | Deletable.    | 
|   Most_Recent/             | stored here. Overwritten by next Quest    |               | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Results/                   | Results archive of Quest not yet deleted. | Deletable.    | 
|   Temporary/               | Each Quest has its own timestamped folder.|               | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Results/.../PDFs           | PDF plots of results from this Quest.     | Deletable.    | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Results/.../Quest          | Original Quest that was run and some      | Deletable.    | 
|                            | transformations. Allows reproducing runs  |               | 
|                            | using the corresponding "Worker".         |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Results/.../Raw_Time_Series| Raw data of results from this Quest.      | Deletable.    | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Quest.Plot.Configuration.R | Specify axes and title etc of overview    | Yes, easy.    | 
|                            | plots produced by R. Self descriptive.    | Just don't    | 
|                            | This script is executed by R. R will stop,| mess up the   | 
|                            | if there are syntax errors in here.       | R Syntax.     | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 




Evolvix Home Folder Content Relevant for Programmers
------------------------------------------------------------------------------------------ 

+----------------------------+-------------------------------------------+---------------+ 
| File/Folder                | Description                               | Changeable    | 
| in Evolvix Home Folder     | of what it does                           | by user?      | 
+============================+===========================================+===============+ 
| Scripts/                   | Any non-compiled scripts needed for       | Usually, No.  | 
|                            | Evolvix to execute normally               | Experts: Yes. | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Scripts/                   | After computing all raw data, this script | Yes for good  | 
|   Plot_Time_Series_Data.R  | is called to automatically produce plots. | R programmer  | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Scripts/                   | This script is called by the Evolvix      | Experts only  | 
|   Run_and_Plot.sh          | Coordinator to organize files on disk,    | Know Unix     | 
|                            | start Evolvix Workers and call R.         | Know Evolvix  | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 
| Workers/                   | Compiled executables that do the work.    | No.           | 
|                            | Each type of Task needs its executable.   |               | 
|                            | They expect the "QuestName.epb" file in   | But you can   | 
|                            | their folder to run. You can specify an   | easily re-run | 
|                            | ".epb" file and even change the model by  | Quests and    | 
|                            | giving the Name of the Part you want to   | even change   | 
|                            | change and its new initial value.         | parameters.   | 
|                            |                                           |               | 
|                            | Call the workers with -h for help on      |               | 
|                            | the command-line options for Workers:     |               | 
|                            |                                           |               | 
|                            |    Worker_SSA_SDM -h                      |               | 
|                            |                                           |               | 
|   Worker_DAE_IDAS_Dense    | Deterministic Simulator                   |               | 
|   Worker_SSA_SDM           | Stochastic Simulator                      |               | 
|                            |                                           |               | 
+----------------------------+-------------------------------------------+---------------+ 



Updates 
------------------------------------------------------------------------------------------ 


For more models and information on how to use Evolvix, please refer to: 

    http://evolvix.org
    
By the time you read this, updates may have been published there 
about how to use this release of Evolvix.
Example models are also being published there as they become available.
