****************************************************************************************** 
How to get started with Evolvix
****************************************************************************************** 

This document will cover:

* Installing Evolvix
* Running Evolvix
* Navigating Evolvix Results

Installing Evolvix  
------------------------------------------------------------------------------------------ 

Installing Evolvix is really easy! All you need to do is: 

1. Download the Evolvix.zip package.  

2. Unzip the package. This will create a directory named *Evolvix*, 
   which contains everything needed for Evolvix. 
   
Evolvix does not  access  anything outside of this folder, 
so put in there all the Quest files you want Evolvix to access.


Installing a good source code Editor   
------------------------------------------------------------------------------------------ 

If you never edited what professionals call "source code", then spare 
yourself the pain and do not use Word or some other text editor that allows formatting etc.
There are many free editors that are good enough for starting. 
Some worth trying (in addition to LightTable):

   - MacOSX:  TextWrangler from http://www.barebones.com/products/textwrangler/
   - Windows: NotePad++    from http://notepad-plus-plus.org
   - Linux:   You probably know an appropriate editor; other good ones are:
   - Try Sublime (runs anywhere): http://www.sublimetext.com/3  
   - LightTable runs anywhere and is "downloaded from the future": http://www.lighttable.com     


Installing R for plotting   
------------------------------------------------------------------------------------------ 

To have Evolvix automatically produce plots whenever a QuestRun has finished,
you need a recent R install on your computer. Download it from http://www.r-project.org/ 

If a Quest completes computation, but plotting either crashes or takes too long
(e.g. too much data), then you may want to make sure:
 
   - You have the latest version of R
   - You didn't send too much data to R for plotting, 
     eg. by demanding too much precision in TimeSeries.
   - You didn't adjust the axes for your plot to demand non-existent logs of negative values.
   
Our plotting code works with the latest R intall (3.1.1), but not with the one before (3.1.0)
whereas older ones where OK mostly. Of couse you can write your own R scripts as all the raw
time series data is accessible in the files of a QuestRun.


Running Evolvix Efficiently
------------------------------------------------------------------------------------------

The following steps explain how to run Evolvix without wasting much time on 
navigation and other irrelevant complexities:

1. Open a command line interface (CLI)
2. Change the working directory to *Evolvix Home Folder*
3. Shortcut to *Evolvix Home Folder*
4. Check for a Quest file
5. Run Evolvix

We know, it would be easier to just press a button for this. We are working on it.


1. Open a command line interface (CLI)
__________________________________________________________________________________________

The first step is to open a CLI application on your computer. 
These are called by different names depending on the operating system you are using: 
"Terminal" on OS X, "shell" on linux, and "command prompt" on Windows.  
Regardless of the name, they all do the same thing.  
A CLI allows for text-based communication between the user and the computer.

* On Mac OS X, the application *Terminal* is included in the Applications/Utilities folder.
* On Windows, the command prompt can be opened by typing "*cmd*" (without quotes) 
  into the Start Menu search box and pressing enter.  
  You can also open it from Start Menu->Accessories->Command Prompt.
* On many Linux distribution this is called "Terminal" and you can search for it. 
* On other Unix like systems, there are many shells, 
  and we will assume if you are using them that you know how to access the CLI or open your 
  favorite shell.  (If not, google it)



2. Change the working directory to *Evolvix Home Folder*
__________________________________________________________________________________________

After opening a CLI, we need to  make sure we're working within the *Evolvix Home Folder*. 
This directory was created when we installed Evolvix and contains everything needed for 
Evolvix to run inside. 
It is very important and is referred to throughout the documentation by names such as

    * Evolvix Home Folder
    * Evolvix directory
    * Evolvix home directory
    * Evolvix home
    * Evolvix folder
    * Evolvix main folder
    * Evolvix main directory

If you know how to use the command line, that is all you need to know.
For all others, here is how that works: 

To change to this directory, 
we type a 'change of directory' command into the terminal:

MacOSX, Linux and other Unix systems::
  
  cd "file path"/Evolvix


Windows::
 
  cd "file path"\Evolvix
 
 
Where `cd` is the "change of directory command" and `"file path"` 
is the file path of your *Evolvix Home Folder*. 
Depending on where you installed Evolvix, this path can be pretty long.

* *OS X Hint* A useful shortcut is to drag the *Evolvix Home Folder* directly 
  into the terminal window after typing "cd ".  
  Make sure to type the 'space' after cd. 
  In *Terminal*, this will fill in the file path for you. 
* *Windows hint* You can right-click the *Evolvix Home Folder* that 
  you unzipped and select properties.  
  The Location identifies the file path to the *Evolvix Home Folder*
* Linux: Let us know your favorite hint and we will put it here.


3. Shortcut to *Evolvix Home Folder*
__________________________________________________________________________________________

If you find yourself traveling to the *Evolvix Home Folder* a lot, you may appreciate
the following shortcuts:

MacOSX: 

The program "Go2Shell" can be installed on your Mac and then a link to it can be added to 
the tool-bar that you see in all Finder windows. Download it for free from:

    https://itunes.apple.com/us/app/go2shell/id445770608


Windows: 
 
As described by http://www.howtogeek.com/howto/windows-vista/stupid-geek-tricks-open-a-command-prompt-from-the-desktop-right-click-menu/
the following steps are quick on Windows::
 
  1. Using the Windows GUI, go to the *Evolvix Home Folder* 
     with the Evolvix binary file and have it as an open window.

  2. With the *Evolvix Home Folder* window in the foreground: 
     Press shift and bring up the context menu on your mouse.

  3. Select the entry saying "Open Command Window Here".

  4. This will open a command line window which has already changed to the right folder. 


Linux: 

Let us know your favorite hint and we will put it here.


    

4.  Check for a Quest File 
__________________________________________________________________________________________

For Evolvix to run, we need to have a Quest file in the working directory. 

A Quest file contains a description of the Model (Actions, Part) you want to 
compute and the TimeSeries you want to observe, along with the simulation Task
you want performed.

This means that we need a Quest in the *Evolvix Home Folder* that we just 
cd'd into above.
 
If you just installed Evolvix, there should be a default demo Quest file 
named:: 

    Default_Quest.Evolvix.txt

already there. 
If you want to run a different Quest file, you need to drag or copy it 
into the *Evolvix Home Folder*. 



5. Run Evolvix once or with "alias"
__________________________________________________________________________________________

The CLI is working in the *Evolvix Home Folder* and we have a Quest file: 
now we're ready to run Evolvix! To simulate the model in the default 
Quest file, we simply type:


MacOSX, Linux and other Unix systems::
 
  ./Evolvix


Windows::

  Evolvix


Typing the command above runs *Default_Quest.Evolvix.txt* within the *Evolvix Home Folder*. 
If we want to run a different Quest within the *Evolvix Home Folder*, we use the 
following command on Unix systems::

  ./Evolvix YourQuestFileName.txt


Windows::

  Evolvix  YourQuestFileName.txt

Where `YourQuestFileName.txt` is the Quest file that we added to the *Evolvix Home Folder*.

......................................................................................


If you find yourself running many Quests and get tired of typing "./Evolvix" on Unitx,
then you may want to create what is known as an "alias" on the command line.

On the MacOSX enter::
 
    alias e='./Evolvix'

This will replace the first "e" on your command line with "./Evolvix" and allows 
you to quickly change between different Quests e.g. by entering:

    e 2 [tab][enter]

where [tab] uses the command line autocomplete function to find something
as complicated as "2_My_Long_Quest_Name.txt" - if such a file indeed exists.

You can pick any alias you like for Evolvix; you can get a list of all existing 
ones by entering on MacOSX::

    alias

Similar versions exist for Windows and Linux; more details at 
http://en.wikipedia.org/wiki/Alias_(command)






6. Removing Errors
__________________________________________________________________________________________

Successful modeling is essentially an exercise in removing errors at different levels:

    - Syntax Errors
    - Modeling Errors
    - Visualization Problems
    
Visualization Problems. 

Unless you are an R expert and are happy to write your own scripts, 
there is little you can configure out of the box 
in Evolvix 0.2.0; the exceptions are simple plot axes labels etc, see this
file in the Evolvix Home Folder, which should be pretty self-explanatory::

    Quest.Plot.Configuration.R
    
It is copied along with the Quest Source Code to the Archive that holds the 
information on a QuestRun.


Modeling Errors.

These are the hardest to catch, as they require a solid understanding of 
complex dynamic biological networks if that is being modeled. 
Often small parameter combination changes can have huge effects in terms of
population sizes and computing times. 

If your simulation does not end as expected, try a smaller simulation, i.e. 
one where there are smaller Part Amounts.  

Also, watch out for parts that are unintended. For example::

    Rabbit, Rabbits
    
are two Parts that are as different to the computer as Rabbit and Fox. However,
chances are, the real difference is just a typo. Future versions of 
Evolvix will have facilities to catch such problems automatically. 
But for now it is up to the modeler to ensure that all spellings are correct.


Parser Errors.

If there are any typos or wrong syntax statements in the Quest, the parser
will spit out Error Messages. 

Do pay attention to these. Sometimes a simulation can run seemingly OK despite 
wrong input, generating results that could keep many biologists puzzled
for a long time if it weren't clear that they are essentially caused by a bug. 

Were there any parser errors? 

Check this before you puzzle about weird biology.
If you see this pattern::
    
        ========== Parse Start ==========
        ========== Parse End   ==========
 
With nothing in between as above, the parser was happy and did not report any errors.
    
An error looks like this::
    
        ``          ========== Parse Start ==========
        
        *** Oops! The Evolvix Parser had problems understanding your code near the following position: 
            Filename    :   /Users/.../Default_Quest.Evolvix.txt
            Linenumber  :   28            Position in line :   13   
            Error reason is probably    : syntax error...
                For Experts : 
                Error Type:   0   Meaning:   Unexpected token
                Problem may be near:
                [Index: 167 (Start: -377477821-Stop: -377477818) ='Info', type<16> Line: 28 LinePos:12]
        
                     ========== Parse End   ==========
        ``

The currently employed parsing technology sometimes produces a long list of errors 
that are really only caused by one or a few real errors.
We are looking into ways for how to produce better error messages. 

Above, the useful information is mostly the Linenumber / Position, and a few strings that
indicate what might cause the parser to fail. 



7. Output of a successful QuestRun
__________________________________________________________________________________________

Evolvix produces the following sample output on the command line (with a bit more whitespace)::

  ``Welcome to Evolvix!
    Version 0.2.0 will now process your Quest file.
    Processing quest file: "/Users/..../Evolvix_0.2.0_OS_X_10.9_Release/Default_Quest.Evolvix.txt"
    ========== Parse Start ==========
    ========== Parse End   ==========
    *****************
    Using processed Quest file Default_Quest.Evolvix.txt.20140719_012351.epb.
    Evolvix Worker Version 0.2.0 is starting.
    Initializing the DAE_IDAS_Dense Worker
    Starting the DAE_IDAS_Dense Worker
    Plotting data produced by the worker
    Plotting complete
    *****************
    A copy of the new PDFs and raw time series data is in Results/Most_Recent.
    The new data is archived in Results/Temporary/eData_2014-07-19__01h23m51s
    Run_and_Plot.sh script completed.  Exiting. ``

It shows the various phases of a run and can be helpful for determining, 
where something went wrong. 




Navigating Evolvix
------------------------------------------------------------------------------------------

Running a Quest will automatically produce and open the file *TS_Overview*, 
which contains the following (TS stands for TimeSeries):

* A TimeSeries with every Part together
* A TimeSeries for each Part individually

But this is just the overview of the results. The actual results are stored in the 
*Results* directory, which has three subdirectories:

* Most_Recent
* Temporary
* Saved 

1. Most_Recent
__________________________________________________________________________________________

The *Most_Recent* directory contains all of the results of the most recent Quest run. 
The *PDFs* subdirectory contains the *TS_Overview* as well as all plots of individual 
TimeSeries that were defined within the Quest. The *Quest* subdirectory contains 
a copy of the Quest file. The *Raw_Time_Series* subdirectory contains .txt files 
of each of the defined TimeSeries. These .txt files are used to create the defined 
TimeSeries plots. 



2. Temporary
__________________________________________________________________________________________

The *Temporary* directory contains a separate subdirectory for all Quest runs. 
Like *Most_Recent*, each of these subdirectories contain *PDFs*, *Quest*, 
and *Raw_Time_Series* folders. Each subdirectory has a timestamp in 
its name to indicate when the Quest ran that created this directory. 

3. Saved and deleted Quests
__________________________________________________________________________________________

Move any Quest folders that you want to keep to the folder 

    Saved_(=moved_here_by_you)
    
or some equivalent folder of your choice.

This makes it very easy to throw away many uninteresting QuestRuns, something 
you will be doing a lot when you work with Evolvix.
To do this just select all Runs to be deleted in the 
    
        Temporary 

folder and delete them by moving them to your Trash. That's it. 

Just make sure your important QuestRun Results have been moved to your "Saved" folder before.


When using a git repository, results in the *Temporary* and *Most_Recent* directory 
will not be included in any commits (see the ".gitignore" file in the Evolvix Home Folder). 

We set up the *Saved_(=moved_here_by_you)* directory so that files 
in it will be included in git commits. 

However, you must manually drag desired results from *Temporary*  
to *Saved*. Running Evolvix will never produce results in *Saved*. 

