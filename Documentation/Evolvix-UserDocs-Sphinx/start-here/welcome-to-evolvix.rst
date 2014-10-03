******************************************************************************************
Hello and welcome to Evolvix
******************************************************************************************



Quick-start for the impatient
------------------------------------------------------------------------------------------

There are three things you need to start using Evolvix on your computer:
one you need to know, one you need to decide and one you need to do.


**What is a Quest?**

A Quest in Evolvix is a collection of input and output files documenting
your modeling work as you proceed on your Quest to answer the Quest-ion
that motivated you to build a model in the first place. You can think of it
as the closest Evolvix has to "programs" or "projects" you may know from
other systems, but neither of these analogies fit and modeling is always an 
adventure. 
So we decided to define a Quest as the collection of all files that get used and 
produced while working on a model to answer a question. Evolvix keeps a log of your
activities while you work on a Quest.  

**Which form of Evolvix do you want to use?**

1.  Work with the Browser based version of Evolvix?
    Read the `documentation here. <../index.html#getting-started-browser>`_ 

    -    You gain: Windows, mouse, clicks of buttons. 
    -    You lose: The power of the command line and more direct access to results.

2.  Work with the CommandLine based version of Evolvix?
    Read the documentation below. 
    
    -    You gain: the power of the command line and more direct access to results,
         access to the R script and other details; great for python scripting. 
    -    You lose: Windows, mouse, clicks of buttons. 


**Is Evolvix working as it should?**

To test your installation of Evolvix,
run the Default Quest example that is provided for both each version of Evolvix.

If you see a plot (or a PDF is produced after you installed R for the 
CommandLine version), then the installation is working.
If you can't see that, go to trouble shooting or let us know.


There is now a BrowserBased GUI version of Evolvix
------------------------------------------------------------------------------------------

`Instructions for using Evolvix with your web browser 
<../index.html#getting-started-browser>`_ 


.. Please try it out by starting the corresponding file "start-me" in the Evolvix folder.

This GUI version of Evolvix was not made for User to look at results directly.
Use the command line version if you need that capability for now.

.. interactions in its Evolvix home folder.

We are in the process of deciding how to next develop this, so please let us 
know if you have particular 
preferences.




Quick-start the Command-Line based version of Evolvix
------------------------------------------------------------------------------------------


A quick quide on basic use of Evolvix is in section 
`How to get started with Evolvix <how-to-get-started-with-evolvix.html>`_.

In a new Evolvix installation the file:: 
    
    Default_Quest.Evolvix.txt 
    
should be in the main Evolvix folder. It contains a simple demo simulation. 
To start this, go to the command line, navigate to the main Evolvix folder and type::
    
    ./Evolvix
    
To call your own Quest-file, add its name on the same line. 
This will cause Evolvix to parse the default Quest file, 
run the simulations, write the raw data to the results folder
and call the statistical programming language R (if installed) to plot the results.

From time to time updates and new tutorials may be published at

    http://evolvix.org/tutorial



The Rest of the Documentation here is for the CommandLine Version of Evolvix
------------------------------------------------------------------------------------------

Not everything has been updated to the latest changes yet 
(this is an beta version of a prototype...).

We will update the documentation in the following weeks.



How to use the online help 
------------------------------------------------------------------------------------------

Here are links to all documentation shipped with your installation.

Our goal:

    Give you everything about Evolvix you need to know, where you need to know it.
    
And that's right in the middle an Evolvix session where you 
forgot the syntax of some feature you know exists.

Evolvix is being designed to **maximize ease of reading**, 
as code is read more often than written. 
That comes with a trade-off: it is a bit harder to write such code, 
as it needs to use the precise words, so the computer can recognize it. 
It is hard to precisely memorize all 
the carefully crafted sentences that define the syntax of Evolvix.
Even we as developers sometimes forget the precise wording on options
we don't use a lot. 

However, that is not a real problem, as we all usually have a computer with a browser 
around when coding. In principle we can:  

    * easily look up documentation that is readily available and 
    * copy and paste example code from there, as 
    * adjusting example code is very easy after all.

We aim to develop this Evolvix online help system to provide all details
needed for making this work. So if this is your personal Evolvix installation,
best make sure you always have the main 
Evolvix documentation close by in your browser:

    Bookmark a link to the Table of Content of the Evolvix Documentation

Do it now! On that page there is also a search field, where
you can enter any term and start a local search of all documentation files directly.

After packaging this release of Evolvix, 
additional information may have become available on http://evolvix.org 

  * more example models
  * hot updates on quirks or known bugs of this release, while it is maintained
  * new general tricks on how one can use Evolvix
  * new releases of Evolvix




Starting the Evolvix online help from the commandline
------------------------------------------------------------------------------------------

When you are working in the main Evolvix folder at the command line and need to 
look something up, but don't have bookmarks for the Evolvix documentation, 
you can always find it here:
      
  MacOSX command-line:: 
   
          type "open help.html"
          (or only "open help" or less and hit the "tab" key to auto-complete)
          hit "enter" to start your default browser

  Windows command-line::
          
          type "start help.html"
          (or only "start help" or less and hit the "tab" key to auto-complete)
          hit "enter" to start your default browser
          
  Linux command-line::
          
          type "xdg-open help.html"
          (or only "xdg-open help" or less and hit the "tab" key to auto-complete)
          hit "enter" to start your default browser

.. For Laurence: when I type "open help.html" and hit enter, nothing happens.          

| We aim to find the best possible way for making Evolvix help as accessible as possible. 
| So if you would like to see a particular improvement, please do let us know. 

        




This software is an early prototype 
------------------------------------------------------------------------------------------

Like all very early stage software you will find that this code will have all 
sorts of rough edges and issues associated with it that we did not yet 
have the time to work out. Please bear with us; we will do what we can to make this 
more user friendly.

We have tested enough core functionality to believe that it useful at least for some use cases.

If you find any problems with this code, please report them through this form:

    http://evolvix.org/contact/bug-report

What we know about the state of our code is listed in the section "State of the Code".
This includes bugs we fixed in this release and
bugs we know about but could not yet fix, etc.

Thank you for your patience and for your help. 

