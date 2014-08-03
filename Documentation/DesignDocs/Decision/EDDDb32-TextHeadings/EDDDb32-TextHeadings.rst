################################################################################
Evolvix Standard Text Headings 
################################################################################


Laurence Loewe
 

Filename        : EDDDb32-TextHeadings.rst     
DesignDoc Scope : 
    Define the sequence of Headings to use in reStructuredText, when
    requiring any Heading or Transition in Evolvix Documentation,
    or Evolvix Literate Programming sections or Evolvix InfoDetails.
        
Version         : v0r1c1 (SemanticVersion)
Date            : 2014-00-00
Stability       : Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion


ChangeLog:

Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
Modified by ModifierName on 2014-00-00 version v0r0c2 "Other_Comment"
Created  by AuthorName   on 2014-00-00 version v0r0c1 "Brief_comment_on_what_was_done"

TODO: 

* list_all_todos_here
* review by ________






SubHeadings in Evolvix reStructuredText
################################################################################

The following SubHeadings are to be used consistently in all 
Evolvix reStructuredText Files, unless argued explicitly 
and convincingly in a DecisionDoc that there are special cases, 
where another convention should be used.

While this reduces some of the freedoms provided by reST, it also
increases the visual consistency of Evolvix reST documentation;
While this may be less important in the finally formatted documents,
such consistency is extremely helpful when working with 
unformatted reST documents.

The following Headings provide examples and some justifications for the
choices made.

Please use the following standardized headings for consistency and for the first
5 Levels, always fill the 80 char line with the corresponding character. 
Good practice for normal documents to be read by humans is to have 3 heading 
levels. 5 may be tolerated by humans only if really needed.

All additional levels of headings below are for technical documents 
or other deeply nested structures that just happen to need that many headings 
(and might be generated automatically on some occasions). 




This is a Normal Level-1 SubHeading 
################################################################################

Visually massive to stand out among other sub-headings, but since it is 
already 1 level below the Title heading above, it translates into H2 in HTML.


This is a Normal Level-2 SubHeading
================================================================================

Visually more elegant that other solutions (eg. like *****).
Also, think of the heading above as equals === crossed with slashes //
for generating a heavier weight.


This is a Normal Level-3 SubHeading
--------------------------------------------------------------------------------

Dashes are a natural easy follower for the "double-dashes" on Level-2 === lines. 

You should usually not use more than 3 levels if you want your documentation
to remain easy to follow for most users.


This is a Rare Level-4 SubHeading
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

To remember: The "double-dashes" are turned into "double-dots", i.e. colons.
The Rare Headings visually indicates their rarity by turning dashes into dots.


This is a Rare Level-5 SubHeading
................................................................................

As with the Dashes, Dots are a natural easy follower for the "double-dots" 
on Level-4 ::: lines. 
Using such a deep nesting in a single reST file is often confusing for readers. 
Try to avoid it. At least for most manuals, there is already the structure 
above this file that must be carried in tables of content.

Also, this is the last level that can still be translated into a valid
heading for HTML translations of DecisionDocs: HTML supports only 6 levels.

________________________________________________________________________________


Reserve __ Underscores for Transitions
that separate different body elements as shown above and below this paragraph.

In reST only 1 empty line is needed  before and after the Transition character
(which could be any of the Heading generating characters).

Evolvix recommends 1 empty line before and 2 empty lines after the Underscores
for better "visual balance" (see examples above and below; try it out).

Also, for consistency and easier recognition, Evolvix recommends that 
Transitions

    * only use Underscores and not any other symbol and
    * make the Transition line 80 char long as all other headings.

________________________________________________________________________________

Let's make a small inventory:

* Assigned in Evolvix Documentation above as Main Headings:  #  =  - : .    
* Assigned in Evolvix Documentation above as Transition   :  _ 
* Reserved for Evolvix CodeTransitions (Text<--->Code)    :  `  '  "  
  Do not use these for Heading in reST associated with Evolvix,
  to avoid confusion with CodeTransitions between Text and Evolvix Code.


At this point the following symbols are still free for lower level headings,
here shown in the order recommended for use in Evolvix::

  @ % & $ | ! * + ^ ~     ? ; ,   \ / ( ) [ ] { }    < >
  +---Deep Nesting---+   +---Extreme Nesting-----+  +--VeryExtreme--->
  
This order is roughly based on size and "visual weight" and only modified to
move more asymmetric or confusing characters to lower levels.
The <> symbols are last, as one of them can also be used in reST to mark code
for execution in Python.
After that we can use double-line headings as explained below.

To summarize the recommended nesting-oder of Headings in Evolvix reST::

  +---Main Heading----+  +---Rare Heading--------+  +--Transition Heading---+
      # = -                  : .                       _

   @ % & $ | ! * + ^ ~    ? ; ,   \ / ( ) [ ] { }      < >   == --  :: .. @@ %%
  +---Deep Heading----+  +---Extreme Heading-----+  +--VeryExtreme------------>




________________________________________________________________________________


The same advice that said above to rarely go to the 5th level, 
would recommend that you almost never go beyond!


However, if you do, we recommend using the following headings in the specified
order for a more unified look of reST sources.


All additional "Levels" below are for very special cases of Deep Header nesting. 
Use only under extreme circumstances. 

To visually distinguish these Deep Headings
from their recommended counterparts above, 
do not extend them up to the 80 character mark as the ones above.

Rather stop exactly, where the Heading stops as below.
The reduced visual weight helps indicate their low level in the 
nesting hierarchy of the document.


   +---Deep Heading----+  +---Extreme Heading-----+  +--VeryExtreme------------>
   @ % & $ | ! * + ^ ~    ? ; ,   \ / ( ) [ ] { }      < >   == --  :: .. @@ %%

Please use the following standardized headings for consistency and always
fill the 80 char line with the corresponding heading character. Good practice
for normal documents read by humans is to have 3 heading levels. 5 is tolerated
by humans only if really needed.
All other headings below are for technical documents or other deeply nested
structures that just happen to need that many headings.




This is a Deep SubHeading Nested at Level-6 
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ 

This is a Deep SubHeading Nested at Level-7 
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 

This is a Deep SubHeading Nested at Level-8 
&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& 

This is a Deep SubHeading Nested at Level-9 
$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$ 

This is a Deep SubHeading Nested at Level-10 
|||||||||||||||||||||||||||||||||||||||||||| 

This is a Deep SubHeading Nested at Level-11 
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! 

This is a Deep SubHeading Nested at Level-12 
******************************************** 

This is a Deep SubHeading Nested at Level-13 
++++++++++++++++++++++++++++++++++++++++++++ 

This is a Deep SubHeading Nested at Level-14 
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ 

This is a Deep SubHeading Nested at Level-15 
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ 


This is an Extreme SubHeading Nested at Level-16 
???????????????????????????????????????????????? 

This is an Extreme SubHeading Nested at Level-17 
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; 

This is an Extreme SubHeading Nested at Level-18 
,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,, 

This is an Extreme SubHeading Nested at Level-16 
\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\ 

This is an Extreme SubHeading Nested at Level-20 
//////////////////////////////////////////////// 

This is an Extreme SubHeading Nested at Level-21 
(((((((((((((((((((((((((((((((((((((((((((((((( 

This is an Extreme SubHeading Nested at Level-22 
)))))))))))))))))))))))))))))))))))))))))))))))) 

This is an Extreme SubHeading Nested at Level-23 
[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[ 

This is an Extreme SubHeading Nested at Level-24 
]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]]] 

This is an Extreme SubHeading Nested at Level-25 
{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{ 

This is an Extreme SubHeading Nested at Level-26 
}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}} 


This is a VeryExtreme SubHeading Nested at Level-27 
<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< 

This is a VeryExtreme SubHeading Nested at Level-28 
>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 

This one is last to avoid or minimize confusion
with the reST ability to call Python code during 
reST formatting.





If you need even more Levels
................................................................................

 
Should all these 28 (!) not suffice 
(and that would be a really strange complicated case of nested headings !), 
then the whole heading sequence above
can be extended by an additional 27 levels to a total of 55 levels!

If that is not enough, then you are definitively using reST the wrong way
and should consider rethinking what you want to do and how to best achieve that.
(Probably you should be doing that, when you reach SubHeading Level-6.)

This works by creating double-line headings using the same symbols as above.
These additional headings start not only with an "underline" as most of the ones 
above ("single-line headings"), but also with an "overline" of equal length
("double-line headings" as the title heading at the top of each reST document). 

Here we recommend that **all** Evolvix reST documents and texts use
the same heading order hierarchy, which makes Heading Levels 29-55 look
"heavier" than the levels 1-28. This small optical disadvantage for 
very rare cases buys us the very large advantage of a reliable

    Rule that all Standard Evolvix reST Files and Texts will 
    share consistently formatted headers that can also be
    enforced with the help of pretty-printers.
    This would apply to any Text of the type :ReStructuredText
    inside of Evolvix InfoBlocks or any other Texts inside of the 
    Evolvix Code. It would also apply to all of the Evolvix Documentation.
    
    Two clarifications to make this definition more precise:
    
    * The Details Text of InfoBlocks shall have the SubHeading Level-1 
      from above as its first main heading (i.e. the single-line heading and
      not the double-line heading at the top of this file; this is reserved
      for whatever will be used above the "Details" level of InfoBlocks.
      (This is a compromise between "too high up" and "too low" in the nesting; 
      the code that imports these Details Texts shall reformat these headings
      accordingly to adapt them to their context.)
      
    * The Text of pure reST Files in Evolvix Code the same convention as this
      File here and all of the documentation. 
      
    * Any Content of Type :Text:ReStructuredText in Evolvix that 
    
      *  is **not** of Type :File:ReStructuredText and 
      *  is **not** of Type :InfoDetails:ReStructuredText
      
      can use any Heading Level hierarchy entry point (but it shall still
      use the same sequence of Heading Level characters defined here).
      
    * The Evolvix Literate Programming sections that shall be 
      interspersed with Evolvix code for better documenting of source code
      shall also use the Standard Headings defined here, where each file
      shall start at its top with the same Heading as in Evolvix Documentation.
      (that is after switching to reST at the very top, 
      since Evolvix Source Code does not by default start in reST mode). 
      
    * Texts that do not want to use this convention but still want
      to conform to the general (non-Evolvix) ReStructuredText standard 
      shall be of type
      :Text:ReStructuredTextWild   (or :Text:ReStructuredTextUnrestricted )
      or simply of type :Text (which can of course be any Unicode Text).





This is a VeryExtreme SubHeading Nested at Level-27 
<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< 

This is a VeryExtreme SubHeading Nested at Level-28 
>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 

@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ 
This is a VeryExtreme SubHeading Nested at Level-29 
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ 

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
This is a VeryExtreme SubHeading Nested at Level-30 
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 

Continue with additional levels according to the 
Evolvix Header Standard Sequence defined above:

   +---Deep Heading----+  +---Extreme Heading-----+  +--VeryExtreme------------>
   @ % & $ | ! * + ^ ~    ? ; ,   \ / ( ) [ ] { }      < >   == --  :: .. @@ %%



&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& 
Question 1: Worth going against uniform reST headings? 
&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& 


TODO: Question with a strongly recommended answer above:

Is the transition between higher level Headings with a 
single-line format to lower level Headings with a 
double-line format visually OK?
Do the visually heavier double-line headings result
in excessive visual noise when used at such deep nesting levels?

Are these disadvantages heavy enough to break with the advantages of
the uniform standard as defined above?

Remember that this case is probably exceedingly rare (if it occurs at all). 


&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& 
Question 2: ReST spec on headings in many files?
&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& 


TODO: Check / Test / Clarify what the reST standard says on Headings:

On the order of section styles as used in documents the reST specification
defines:

"All section title styles need not be used, nor need any specific section 
title style be used. However, a document must be consistent in its use of 
section titles: once a hierarchy of title styles is established, 
sections must use that hierarchy."

It is not clear to me at present, if that refers to a style hierarchy

    * only within one text document or
    * across all documents processed in a production run with many
      linked documents.
      
TODO: Please record the answer here once clarified (may need to try out).













Appendix: Potential conflicts on using Quotes 
################################################################################

Headings in Evolvix Documentation using reStructuredText could 
clash between ''""`` reST Headers and Evolvix Text delimiters
(who shall also allow going over the full line to allow 
for clear visual distinctions).


Definition: "Section Titles" in reST are equivalent to "Headings" in Evolvix.


The valid "section title adornment characters" are given by the 
`reStructuredText Specification 
<http://docutils.sourceforge.net/docs/ref/rst/restructuredtext.html#sections>`_ 
as:

! # $ % & ( ) * + , - . / : ; < = > ? @ [ \ ] ^ _ { | } ~  (omitting  ` '  " ) 

Some characters are more suitable than others. 
The reStructuredText manual recommends the following:

# = - : . ~ ^ _ * +   (omitting  ` '  " )          

We omitted  ` '  "   from the lists above; not because they don't make 
good such characters; this is because Evolvix plans to use

    '''' one way to end Texts that could use reST in Evolvix
    """" another way to  end Texts that could use reST in Evolvix
    ```` a way to end a Literate programming block in Evolvix Code
    
A way of avoiding this is to require that any such ' " ` repeats that 
end a reStructured Text quote in Evolvix and that are longer than 3 repeats
are modified as follows:

    ''':TextEnd'  one way to end Texts that could use reST in Evolvix
    """:TextEnd"  is another way to  end Texts that could use reST in Evolvix
    ```:TextEnd`  is a way to end a Literate programming block in Evolvix Code
    or other similar variants (eg. "text "=.""""""""" or ";"""""" etc...)

    ==>  This would mean modifying the Evolvix syntax...

    Additional Alternative: append ; or :Text at the end of the SAME line with 
    """"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""; 
    """""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""":Text  
    This will produce an error in reST, but not in Evolvix;
    Reason: reST demands nothing else be on a title line, but
    Evolvix can tolerate and infact often invites other symbols after 
    closing a quote. 

Question:       should I commit to impacting the Evolvix syntax or  
                the headings style for reStructured Text in Evolvix?
                
Decision For now:  Allow only TripleDoubleQuotes in Evolvix for Texts.
                   Decide the rest later. 
                
Recommended Decision:  Do not allow for Headings or Transitions in reST
                       that use any of the Quotes ', " or `.
                
Info collected: See above: Preselecting the levels above may work.
Who needs 28 (or 55!) Levels?? Hence, we do not really need the quotes for 
indicating deeper levels,
especially since it is not recommended to use levels much beyond 3 for 
any texts to be consumed by humans and HTML supports only 6 levels.   
    

For a unified appearance of Headings Evolvix Documentation we recommend 
the following order for Symbols to be used for Headings in decreasing 
sublevel nesting:

  +---Main Nesting----+  +---Rare Nesting--------+  +--Transition---+
      # = -                  : .                       _

   @ % & $ | ! * + ^ ~    ? ; ,   \ / ( ) [ ] { }      < >
  +---Deep Nesting----+  +---Extreme Nesting-----+  +--VeryExtreme--->
















