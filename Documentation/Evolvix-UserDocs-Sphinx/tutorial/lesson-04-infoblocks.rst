****************************************************************************************** 
Lesson 4: Documentation within a Quest 
****************************************************************************************** 

Biological systems usually consist of many Parts and even more Actions.
The third lesson (lac operon) demonstrated how seemingly simple systems
can quickly lead to pretty lengthy Quests. To help keep things
manageable, Evolvix has **InfoBlocks**: built-in packets of documentation
that can be placed pretty much anywhere in a Quest. InfoBlocks allow us
to “scribble notes” in our Quest wherever we desire.

In this fourth lesson, we will cover:

- Documenting the reason for a Quest
- The components of an InfoBlock
- How to use InfoBlocks
- InfoTypes
- Applying a markup language to InfoBlocks
- How to use comments in Evolvix

1. Documenting the Reason for a Quest
------------------------------------------------------------------------------------------

When creating any model, it is very important to keep the reason for its
creation in mind. Creating mathematical models always involves making
assumptions; constantly considering the reason for the model will help
ensure that these assumptions do not eliminate the model's ability to
fulfill its purpose. It is good modeling practice to always keep this
goal in mind. Evolvix encourages this practice of always considering the goal of the
model through its inclusion of InfoBlocks. 

The simplest possible InfoBlock consists of two components:

- **InfoType**: What kind of information this InfoBlock is describing
- **SummaryText**: A one-line summary of this information

If we wanted to create an InfoBlock to document the purpose of creating
a Quest, we could code the following:

.. parsed-literal::
	{ Purpose: "To learn about Hares and Lynx" }


In this example, the InfoType is Purpose and the SummaryText is "To
learn about Hares and Lynx". You might have noticed that this is
strikingly similar to the Question we include at the beginning of each
Quest. In fact, the word Question at the beginning of a Quest is
actually the **InfoType** of an InfoBlock and the text of the Question is
actually the **SummaryText**.

The Quest and Question from the first lesson were:

.. parsed-literal::
	Evolvix Quest { 
		Question: "How many hares and lynx will there be in five years?" 
	}

We just discussed that the two required components for any InfoBlock are
the InfoType and the SummaryText. When we began the first Quest, we
included these two components. The InfoType was Question, since our
Question is our motivation in creating our Quest. Our SummaryText was
"How many hares and lynx will there be in five years?" because that is a
one-line (the only line, really) summary of our Question. 

InfoBlocks are extremely flexible and can be placed pretty much anywhere
within a Quest. Their presence facilitates communication between
researchers and helps the author themselves keep track of the many
complicated pieces of their Quests. Evolvix was designed with these
phenomena in mind: keep your code and notes in the same place! 

2. Components of an InfoBlock
------------------------------------------------------------------------------------------

We have already discussed the most simple InfoBlock which consists
solely of an InfoType and SummaryText. This is (might be) sufficient
information for documenting a summary of the purpose of a Quest, but we
will probably want to include much more content in other InfoBlocks in
our Quest.

Let's look at a more fleshed out InfoBlock which cites the source of
Evidence for the Initial Amount of Lynx (the InfoBlock is in **bold**):

.. parsed-literal::
	Initial Amount of Lynx = 8500
		**{ Evidence Lynx_Info 65.43.21: "Based on the following paper"
			Created by Excited_Biologist on 2013-08-07 version 1.0.0
			" " "
			Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada.
			Journal of Animal Ecology 11: 215–244.
			" " "
			Created by Excited_Biologist on 2013-08-07 version 1.0.0
			{  Comment: "Lynx data according to Jones listed at 8,519 for 1850" }
		}**	

There is way more information here! Let's discuss each of these components in more detail.

**InfoType**

The InfoType describes the type of information contained within the
InfoBlock. All InfoBlocks must have an InfoType. In the main
Quest-documenting InfoBlocks that we have created so far, the InfoType
has been Question. There are numerous other InfoTypes that are viable in
Evolvix. In the detailed InfoBlock shown above, the InfoType is Comment
because this InfoBlock comments on how great InfoBlocks are. The full
list of viable InfoTypes is found later in this lesson, but let's
quickly discuss the following four:

- Purpose
- Hypothesis
- Question
- Motivation

**UserName and UserIndex**

We can expand the nomenclature of our InfoBlocks beyond just the
InfoType. Each InfoBlock can also have a UserName and a UserIndex. A
UserName is a string that can serve as an identifying name. Just as
we name our Actions and TimeSeries, we can name our InfoBlocks. A
UserIndex is a series of numbers that can also serve as an
identifier for an InfoBlock. This series of numbers can be as long as we
want, we just need to make sure that there are dots between each number.
Let's see the UserName and UserIndex in action (in **bold**): 

.. parsed-literal::
	Initial Amount of Lynx = 8500
		{ Evidence **Lynx_Info 65.43.21**: "Based on the following paper"
		... *//the rest of the InfoBlock*
	
In this sample InfoBlock, the UserName is Lynx_Info and the UserIndex is 65.43.21. 

**SummaryText**

The SummaryText is a one-line summary of the information contained
within the InfoBlock.  In our Quest-defining InfoBlocks in the first
three lessons, this was the text of our Question.  In the detailed
InfoBlock shown above, this is the line "InfoBlocks are so cool!". The
SummaryText always follows the InfoType and is always in single quotes.
Failure to follow this syntax will result in an error.

**AuthorLine**

The AuthorLine includes information about the modification of the InfoBlock. There are four components of an AuthorLine:

- The type of modification
- The name/ID of the person who modified the InfoBlock
- The date the modification took place
- The version

InfoBlocks can be created, modified, or edited. The type of modification
indicates which of these acts took place. In the case of our sample
AuthorLine, the InfoBlock was created: 

.. parsed-literal::

	**Created** by Excited_Biologist on 2013-08-07 version 1.0.0

We would replace the word 'Created' with 'Edited' or 'Modified' if that
was the appropriate choice.

When multiple people are collaborating on a Quest, it is important to
indicate who did what. Hence, the AuthorLine has a space for the name/ID
of the person who modified the InfoBlock. In the case of our sample
AuthorLine, the ID of this individual is Excited_Biologist: 

.. parsed-literal::
	Created by **Excited_Biologist** on 2013-08-07 version 1.0.0


The name/ID can only include letters/numbers and the underscore
character.

It is good modeling practice (and life practice) to include a date on
everything; Quests and InfoBlocks included. By including the date in the
AuthorLine, readers will know the exact date a specific modification
took place. This InfoBlock was created on August 7, 2013: 

.. parsed-literal::
	Created by Excited_Biologist **on 2013-08-07** version 1.0.0


It is important to include the word 'on' prior to the listing of the
date. There are two options for the listing of the actual date:

- A numerical date (ex: 2013-08-07)
- A string date (ex: "Grandma's birthday")

If the numerical date is chosen, the date must be listed in YYYY-MM-DD
format. If the string date is chosen, the string must be contained in
single quotes.

The final component of the AuthorLine is the version. The numbering of
the version is completely up to the user. The version is highlighted in
the sample AuthorLine below: 

.. parsed-literal::
	Created by Excited_Biologist on 2013-08-07 **version 1.0.0**


We've covered all the components of AuthorLines, but there is one more
important feature: the four components of the AuthorLine can be listed
in any order! This means that all of the follow are valid AuthorLines:

- Created by Excited_Biologist on 2013–08–07 version 0.0.1
- on "Grandma's Birthday" version 0.0.1 Created by Excited_Biologist
- version 0.0.1 Created by Excited_Biologist on 2013-08-07

We can break down the pieces of text of AuthorLines into the four components:

- The type of modification: "Created by"
- The name/ID of the Author: "Excited_Biologist"
- The date of the modification "on 2013-08-07"
- The version: "version 0.0.1"

More than one AuthorLine can be present in the InfoBlock, as seen in the
sample. Let's look at the sample detailed InfoBlock one more time. This
InfoBlock has the names individual components commented out, meaning
they come after the double-slashes (//) (more on this later in the
lesson):

.. parsed-literal:: 
	{ Evidence Lynx_Info 65.43.21: "Based on the following paper" **//InfoType and SummaryText**
		Created by Excited_Biologist on 2013-08-07 version 1.0.0 **//first AuthorLine**
		" " " **//beginning of the DetailsText**
		Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada.
		Journal of Animal Ecology 11: 215–244.
		" " " **//end of the DetailsText**
		Created by Excited_Biologist on 2013-08-07 version 1.0.0  **//second AuthorLine**
	}

**DetailsText**

*DetailsText* is the "meat" of an InfoBlock. It is summarized by the
SummaryText. DetailsText can be as long as we want. The DetailsText is
encapsulated by triple quotes, as shown in the detailed InfoBlock above:

.. parsed-literal::
		" " "
		Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada.
		Journal of Animal Ecology 11: 215–244.
		" " "

While not absolutely required, we will probably want to include
DetailsText in most, if not all of our InfoBlocks. A single line is not
usually enough to include all of the relevant information.

If the InfoType was Evidence, we might want to include a description of
that evidence and a citation for the paper that we found the evidence
in. If the InfoType was Hypothesis, we might use DetailsText to
elaborate on the Hypothesis and discuss some of the thought process that
led to its development.

We can put anything we want inside of the DetailsText, as long as it
does not contain triple quotes.

**InfoArea**

InfoBlocks can be *nested*. Nesting is a computer programming term that
in layman's terms might be described as layering. The *InfoArea* is a
space at the end of the InfoBlock within we can place additional
InfoBlocks. Let's look at the sample InfoBlock again, with the nested
InfoBlock within the InfoArea in **bold**: 

.. parsed-literal::
	Initial Amount of Lynx = 8500
		{ Evidence Lynx_Info 65.43.21: "Based on the following paper"
		Created by Excited_Biologist on 2013-08-07 version 1.0.0
		" " "
		Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada.
		Journal of Animal Ecology 11: 215–244.
		" " "
		Created by Excited_Biologist on 2013-08-07 version 1.0.0
	**{  Comment: "Lynx data according to Jones listed at 8,519 for 1850" }**
	}


The original InfoBlock was a listing of the Evidence that led to setting
the Initial Amount of Lynx at 8500. The nested InfoBlock was a Comment
on that Evidence that further explained how to extract the specific
piece of data from the Evidence. It is important to note that this
information could have just been included in the DetailsText; we
included it in its own InfoBlock to illustrate the concept of nesting.

3. How to Use InfoBlocks
------------------------------------------------------------------------------------------

The philosophy of InfoBlocks came from Donald Knuth's article "Literate
Programming". Knuth's goal is to have programmers design their programs
as "works of literature", meaning they should be constructed in a manner
that is "logical to people" rather than the traditional step-by-step
manner seen in most programs. A big aspect of this "Literate
Programming" philosophy is to include documentation within the program
itself, to help readers understand what is going on.

Evolvix follows this "Literate Programming" ideology. As we've discussed
in previous lessons, the various pieces of a Quest can be listed in any
order. More relevant to this lesson, however, is that InfoBlocks can be
placed absolutely anywhere! This means that every Part, Action,
TimeSeries, Rate, and Simulation can each have their own InfoBlock.
Every piece of the Evolvix Quest can have its own documentation to go
with it, making it easier to read and understand.

We've already discussed the Quest-documenting InfoBlock. But InfoBlocks
can be placed in any Item in the entire Quest! We follow the same
procedures for creating any InfoBlock:

1. Declare InfoBlock by stating an InfoType
2. Write the SummaryText
3. Add AuthorLines and DetailsText (optional)

Now we will remake the Quest from lesson one, this time with InfoBlocks for each item. The InfoBlocks are in **bold**:

.. parsed-literal:: 
	Evolvix Quest **{ 
		Question: "How many hares and lynx will there be in five years?"
		Created by Excited_Biologist on 08-15-13 version 1.0.0
	}**
	Initial Amount of Hares = 27000
		**{ Evidence: "Based on the following paper"
		" " "
		MacLulich DA (1957) The place of change in population processes. Journal of Wildlife
		Management 21: 293-299.
			" " "
		}**
	Initial Amount of Lynx = 8500
		**{ Evidence Lynx_Info 65.43.21: "Based on the following paper"
		Created by Excited_Biologist on 2013-08-07 version 1.0.0
		" " "
		Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada.
		Journal of Animal Ecology 11: 215–244.
		" " "
		Created by Excited_Biologist on 2013-08-07 version 1.0.0
		}**
	Action HaresBreeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares 
		**{ Todo 1.1.1: "Find a source to verify this rate"
		Created by Excited_Biologist on 08-15-13 version 1.0.0
		}**
	}
	Action LynxEating { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx 
		**{ Todo 1.1.2: "Find a source to verify this rate"
		Created by Excited_Biologist on 08-15-13 version 1.0.0
		}**
	}
	Action LynxBreeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx 
		**{ Todo 1.1.3: "Find a source to verify this rate"
		Created by Excited_Biologist on 08-15-13 version 1.0.0
		}**
	}
	Action LynxDying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx 
		**{ Todo 1.1.4: "Find a source to verify this rate"
		Created by Excited_Biologist on 08-15-13 version 1.0.0
		}**
	}
	Simulate deterministically until time = 5
		**{ Comment: "To answer our question about the state of the system in 5 years"** }
		
This set of InfoBlocks illustrates two important properties of
InfoBlocks:

- InfoBlocks can be placed anywhere in a Quest 
- Only the InfoType and SummaryText are absolute requirements for an InfoBlock

Now that we have a good understanding of how to use InfoBlocks, let's
elaborate on the InfoTypes.

4. InfoTypes
------------------------------------------------------------------------------------------

Every InfoBlock needs an InfoType. The InfoType describes the type of
information that is contained within the InfoBlock. InfoBlocks serve as
documentation for an Evolvix item (such as a Quest, Action, TimeSeries,
Part, etc). A full listing of all of the viable InfoTypes is below,
along with a description of when it would be appropriate to use that
InfoType. The first four InfoTypes are in bold because they can be used
for the main Quest-documenting InfoBlock.

============	==============================
**InfoType**	**What the InfoBlock documents** 
------------	------------------------------ 
*Question*		The information we seek to obtain from the item  
*Hypothesis*	A conjecture the item could verify/contradict 
*Motivation*	Why the item is present  
*Purpose* 		Why the item is present 
Definition 		A detailed description of the item 
Evidence		Data from literature about the item's existence/paramteres  
Unknown			A description of the information about the item that is not known  
Manual			Reference to a particular section of a manual  
Tutorial		Reference to a particular section of a tutorial 
Introduction	Background information useful for understanding this item
Help		 	Issues that may result due to this item 
FAQ 			Common questions related to this item 
Comment			A comment about this item; doesn't fit in other InfoTypes  
Todo 			Indicates future work that needs to be done on this item  
ChangeLog 		A detailed listing of the changes made to this item 
Error 			Issues that may result due to this item 
Warning 		Issues that may result due to this item 
Info 			Information about this item; doesn't fit in other InfoTypes   
Information 	Same as Info
InfoBlock 		Same as Info 
============	==============================

5. Applying Markup Languages to InfoBlocks
------------------------------------------------------------------------------------------

Markup languages allow the user to annotate documents within the text
using features like *italics* and **bold**. The highly-visual nature of
these features is useful because it allows for greater clarification.

A commonly used lightweight markup language is reStructuredText (reST), which was
actually used to create these tutorials. Lightweight markup languages are
designed to be very easy to use. If we type our DetailsText in
reStructuredText, opening our Quest file in a program that can read
reStructuredText will conserve all of the formatting.

Let's create an InfoBlock using some reStructuredText syntax:

::

	{ **Evidence** Lynx_Info 65.43.21: "Based on the following paper"
	Created by *Excited_Biologist* on 2013-08-07 version 1.0.0
	" " "
	Elton C, Nicholson M (1942) *The ten-year cycle in the numbers of the lynx in Canada*.
	Journal of Animal Ecology 11: 215–244.
	" " "
	Created by *Excited_Biologist* on 2013-08-07 version 1.0.0
	{  **Comment**: "Lynx data according to Jones listed at 8,519 for 1850" }
	}	
	
The asterisks in this InfoBlock are markup syntax. Surrounding a word in single asterisks
will *italicize* it, while surrounding a word in double asterisks will **bold** it. Let's
look at this same InfoBlock opened with a program that can read reStructuredText:

.. parsed-literal::
	{ **Evidence** Lynx_Info 65.43.21: "Based on the following paper"
	Created by *Excited_Biologist* on 2013-08-07 version 1.0.0
	" " "
	Elton C, Nicholson M (1942) *The ten-year cycle in the numbers of the lynx in Canada*.
	Journal of Animal Ecology 11: 215–244.
	" " "
	Created by *Excited_Biologist* on 2013-08-07 version 1.0.0
	{  **Comment**: "Lynx data according to Jones listed at 8,519 for 1850" }
	}

6. How to Use Comments in Evolvix
------------------------------------------------------------------------------------------

Commenting is a programming language construct that allows for
"annotations" within a program. Comments are "invisible" by applications
using the program; their purpose is solely to aid human users. While
this concept is very similar to that of the InfoBlock, there are a few
key differences.

Unlike InfoBlocks, comments have no required structure other than the
syntax that designates that designates something is a Comment. To use a
Comment, the user only needs to put a double slash before the text they
wish to Comment. By "Commenting" a line, we make it "invisible" to the
parser. Let's Comment out a line from our Hare-Lynx Quest from the first
lesson. The commented line is in bold:

.. parsed-literal::
	Evolvix Quest { Question: How many hares and lynx will there be in five years? }
	Initial Count of Hares = 27000
	Initial Count of Lynx = 8500
	Action HaresBreeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }
	**//Action HaresKilled { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }**
	Action LynxBreeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx }
	Action LynxDying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx }
	Simulate deterministically until time = 5
	
By commenting out the line for the Action HaresKilled, we are making
that Action "invisible" to the worker. If we ran this Quest; there would
only be three Actions, HaresKilled would not be incorporated.

Comments are useful because they give the user the ability to make quick
changes to the Quest. In the example above, we commented out
HaresKilled, which would enable us to obtain results if this process
wasn't present. If we were interested in the effects of removing a
different Action, we could go into the Quest file, "un-comment"
HaresKilled, and comment a different Action. This process would take
seconds. This ability to make changes is useful because it allows us to
"functionally delete" portions of the Quest without actually deleting
them; this prevents us from having to copy/paste or rewrite.

So far we've covered how to comment out a single line, but what if we
wanted to comment out something that took up multiple lines? We could
always comment out each of those lines, but that is a little tedious.
Evolvix has a second system of commenting; block commenting. Anything
contained within the scope of a block comment will not be read by the
worker. Let's block comment out three of the Actions of the simple first
Quest (they are **bold**):

.. parsed-literal::
	Evolvix Quest { Question: How many hares and lynx will there be in five years? }
	Initial Count of Hares = 27000
	Initial Count of Lynx = 8500
	**/!! Action HaresBreeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }
	Action HaresKilled { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }
	Action LynxBreeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx } !!/**
	Action LynxDying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx }
	Simulate deterministically until time = 5

Anything placed within the block comments (between /!! and !!/) is
commented out: it is "invisible" to the worker. In the sample code
above, we have block commented three Actions: HaresBreeding,
HaresKilled, and LynxBreeding. If we ran this Quest, only the Action
LynxDying would run. The Amount of Hares would remain constant while the
Amount of Lynx would slowly decrease.

Block comments can also be nested. This nesting can be as many degrees
as we want. Let's block comment HaresKilled and LynxBreeding, then block
comment all four Actions (the nested block comment is in **bold**):

.. parsed-literal::
	Evolvix Quest { Question: How many hares and lynx will there be in five years? }
	Initial Count of Hares = 27000
	Initial Count of Lynx = 8500
	/!! Action HaresBreeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }
	**/!! Action HaresKilled { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }
	Action LynxBreeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx } !!/**
	Action LynxDying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx } !!/
	Simulate deterministically until time = 5

Running this Quest would produce a flatline for both the Amount of Hares
and the Amount of Lynx, since there are technically no Actions in this
Quest. Nesting block comments may seem trivial, but it has its uses. We
described that we commented out HaresKilled and LynxBreeding first, then
commented out the entire list of Actions. If we removed the block
comments for the entire set of Actions, HaresKilled and LynxBreeding
would still remain commented out. This feature can prove useful in
Quests that consist of many Actions. Running different versions of the
Quest would require various iterations of commenting out certain
Actions. It would be annoying to have to comment out each Action
individually, so we can nest block comments when working with groups of
Actions we want to remove. 

Summary
------------------------------------------------------------------------------------------

InfoBlocks allow us to include documentation pretty much anywhere within
our Quest. When we begin an Evolvix Quest, we are defining the main
Quest-documenting InfoBlock. The simplest InfoBlock consists of an
InfoType and SummaryText, as we've seen in the first three lessons when
we began our Evolvix Quest. InfoBlocks can get much more detailed with
the inclusions of AuthorLines and DetailsText. The DetailsText section
is particularly useful because anything can be placed inside, as long as
it doesn't contain triple quotes ("""). This feature allows us to use
markup language syntax within the DetailsText.

Evolvix also two systems of commenting: line and block. Placing // will
"comment out" the remaining text on the line; rendering it invisible to
the parser. Block comments allow us to comment out large portions of
code; block comments can also be nested. 