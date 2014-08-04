################################################################################
Sortable Counting
################################################################################

Laurence Loewe

DesignDoc Scope : 
    Define a way that makes numbers be sorted correctly when 
    included in alphabetically sorted Texts.
    
Out of scope:
    How to implement this in a non-manual way (needs to be done in other EDDs).

Filename        : EDDDa3-Sortable-Counting.rst             
Version         : v0r1c0 (SemanticVersion)
Date            : 2014-08-03
Importance      : High               
Stability       : Testing
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion



ChangeLog:

Created  by Laurence Loewe  on 2014-08-03 version v0r1c0 "Initial Draft from memory."

TODO: 1. Spell out more details
TODO: 2. review by Seth and then Group

Current status: This was introduced before finding that OSX can do this automatically
the right way (apparently for the few bit sI tried). 

I still think that there is value to having this around; but that may depend
on the specific use cases.  It certainly makes the EDDDs way more unique in google...
so that is a good thing.
 


Core of Sortable Counting
################################################################################

We seek to solve the following problem when viewing
anything from files with numbers in their name in an OS to
viewing a long list of simulation results in a context, where alphabetic
sorting is required AND numeric sorting is highly desirable for consistent viewing.


While some operating systems do this correctly (Try the example below in OSX.9),
some may not.

Here is the problem:

  -  MyResult_for_1<y
  -  MyResult_for_10<y
  -  MyResult_for_100<y
  -  MyResult_for_1000<y
  -  MyResult_for_2<y
  -  MyResult_for_200<y
  -  MyResult_for_2000<y


Instead of

  -  MyResult_for_1<y
  -  MyResult_for_2<y
  -  MyResult_for_10<y
  -  MyResult_for_100<y
  -  MyResult_for_200<y
  -  MyResult_for_1000<y
  -  MyResult_for_2000<y

If there is a logical sequence in the order of the numbers, then viewing 
results in the order given on top will be much more cumbersome than for the
order at the bottom.

For situations that require a system that always works reliably, 
even if no corresponding implementation is available, 
we recommend Sortable Counting:


    1. Prefix each number to be sorted with a lower case letter, starting with "a"
    2. Switch to the next letter, when one order of magnitude has been finished:
       Example:  a1, a2, a3, ... a9, b10, b11, b12, ... b99, c100, c101, ...
    4. Thus, all string sorting algorithms that sort
       character by character, will use the letter to find the right spot
       and all more clever algorithms will nevertheless find the right spot.
       
    5. This gets rid of the older solution that relied on leading 0s:
        
            0001
            0002
            0010
            0100
            0200
            etc.
            
            

In connection with Semantic Versioning, this also has the benefit of
distinguishing more clearly the large difference that exists between

    1.1.2  and 1.11.5  (which is MUCH more) that 1.2.7 or 1.5.3
    
by making them read:

    a1.a1.a2  and a1.b11.a5  (which is MUCH more) that a1.a2.a7 or a1.a5.a3


Question:

    Maybe allow the "a" to be dropped for cases where there is no frequent need
    for numbers beyond 9.



Automated Sortable Counting
################################################################################


This problem can be solved automatically by identifying the numbers through parsing
and then using them to sort accordingly (see here for an example:
http://stackoverflow.com/questions/12363782/sort-integers-from-text-file-in-c ).

While some operating systems do this correctly (Try the example below in OSX.9),
some may not.


Questions
================================================================================

How many Contexts still exist where Sortable Counting is vital?

Is it possible to prove that sortable counting can ALWAYS be solved automatically?




