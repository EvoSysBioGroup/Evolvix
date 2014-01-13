****************************************************************************************** 
How to get started with Evolvix
****************************************************************************************** 

This document will cover:

* Installing Evolvix
* Running Evolvix
* Navigating Evolvix Results

Installing Evolvix  
------------------------------------------------------------------------------------------ 

Installing Evolvix is really easy! 
All we need to do is download the Evolvix.zip package.  
Unzipping the package will create a directory named *Evolvix*, 
which contains everything needed for Evolvix. 
Evolvix does not  access  anything outside of this folder, 
so we put here all the Quest files you want Evolvix to access.


Running Evolvix
------------------------------------------------------------------------------------------

To run Evolvix, we need to execute the following steps, which are explained below:

1. Open a command line interface (CLI)
2. Change the working directory to *Evolvix Home Folder*
3. Shortcut to *Evolvix Home Folder*
4. Check for a Quest file
5. Run Evolvix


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
This means that we need a Quest in the *Evolvix Home Folder* that we just cd'd into. 
If you just installed Evolvix, there should be a default Quest file 
named *Default_Quest.Evolvix.txt* already there. 
If we want to run a different Quest file, we need to drag or copy it 
into the *Evolvix Home Folder*. 



5. Run Evolvix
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

Move any Quest folders that you want to keep to the folder "Saved" or some equivalent
of your choice.

This makes it very easy to throw away many uninteresting Quests: just select
them all in the Temporary directory and delete them. Nothing else is needed
if you made sure that all important Quests have been moved to your "Saved" folder before.


When using a git repository, results within the *Temporary* directory 
will not be included in any commits. Thus, we have the *Saved* directory. 
Files within the *Saved* directory will be included in git repository commits. 
However, the user must manually drag desired results from the *Temporary* directory 
to the *Saved* directory. Running Evolvix will never produce results in *Saved*. 

