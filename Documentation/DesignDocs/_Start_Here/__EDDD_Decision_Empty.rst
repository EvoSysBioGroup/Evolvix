################################################################################
Evolvix_DesignDoc_Decision_Template____Empty____PutHere_EDD_Title_OneLineSummary
################################################################################

AuthorsList_____For_Instructions_see_EDDDa1_

In Scope        : 
    Provide_a_generic_EDD_form_for_speeding_up_allocation_of_new_DesignDocs.
    
Out of Scope    : 
    Pre_fill_with_info_for_any_specific_EDD.
        
        
| SemanticVersion : Va0Ra1Ca0 of template __EDDD_Decision_Empty DeleteLineOnCopy 
| Filename        : __EDDD_Decision_Empty.rst                    (see EDDDa1_  )
| SemanticVersion : Whole File      :  Va0Ra0Ca1                 (see EDDDa2_  )
| SemanticVersion : Content max-min :  Va0Ra0Ca1 -               (see EDDDa2_  )
| Date            : 2014-00-00                                   (see EDDDb32_ )
| StatusTags      : Experimental                                 (see EDDDa6_  )
| StabilityTags   : Testing - Recommended                        (see EDDDa6_  )
| ImportanceTags  : High                                         (see EDDDa6_  )
| Superseded by   : None                                         (see EDDDa2_  )
| Supersedes      : None                           Or_Previous_Version_Reference  
| Updated by      : NextVersion                                  (see EDDDa2_  )
| Updates         : LastVersion                                  (see EDDDa2_  )

ChangeLog 
    Latest Entries ... using ... Created, Modified, Reviewed by

Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
Modified by ModifierName on 2014-00-00 version v0r0c2 "Comment_on_what_was_modified_to_help_readers_and_reviewers"
Created  by AuthorName   on 2014-00-00 version v0r0c1 "Brief_comment_on_what_was_done_to_get_started"


.. TODO::  

    * list_all_todos_here
    * to review by ________
    * TODO: Adjust Links + commit address!


    Anlegen von folgenden neuen EDDDs:
    EDDDb33_DateFormat_YYYY-MM-DD
    EDDDb34_TimeStamp_Date_HHh-MMm-SS.SSs
    
    




Introduction and Quickstart
################################################################################

This document is meant to get you writing documentation as fast as possible
even if you have no previous experience with reStructuredText (= reST). 
It was first adapted from http://llvm.org/docs/SphinxQuickstartTemplate.html 
then and modified increasingly.

The goal is to take you from the state of "I want to write documentation" 
to actually getting started and then have everything committed 
as quickly as possible. 

If you are new to Evolvix, don't worry about the header information above.
It is either self explanatory, or you can read up on it later in links such as 
EDDDa1_ or EDDDa2_ etc. The most important rule to remember is about how to do
Semantic Versioning of this document, so it becomes easy for others to interpret 
your version numbers (see EDDDa2_). Here is the nutshell to get you started: 

     1. **Never** decrease or reuse a version number. Because Version >=1.0 
        has an important meaning, always start with Version 0, i.e.  "Va0" 
        and stay there until you have learned what Version 1 
        (= 'Va1' or v1 etc) means and your document has passed peer review by 
        Evolvix Experts.
     2. If you do a big change that you want to share, then you increase the
        Release counter ("Ra1", "Ra2", ...); this would add e.g. new functionality etc.
     3. If you commit a small change that doesn't really change anything
        substantial, then increase the Change counter "Ca1, Ca2, ...".
        If ever you run out of "a" numbers, continue with b10, b11, b12, ...
        **Never** decrease or reuse a change number, unless you increased the
        Release number and so on. You can reach Va0Rb39Cb12 that way....

You can find this document in your Evolvix Repository at 
``Documentation/DesignDocs/_Start_Here/__EDDD_Decision_Empty.rst``.
You should copy it, open the new file in your text editor, write your docs, and
then commit the new document to Evolvix for review or send it in for advice
before the formal review starts.

Focus on *content*. It is easy to fix the reStructuredText syntax
later if necessary, although reStructuredText tries to imitate common
plain-text conventions so it should be quite natural. A basic knowledge of
reStructuredText syntax is useful when writing the document, so the last
~half of this document (starting with `Example Section`_) gives examples
which should cover most of your use cases.

Let me say that again: focus on *content*. But if you really need to verify 
the output of the reStructuredText processor "Sphinx" that we use, 
see ``Documentation/HowTo_Programmer/HowTo_Run_Sphinx.txt`` for information.

Once you have finished with the content, please send the ``.rst`` file to
Evolvix-commits for review.

TODO: Adjust Links + commit address!


Guidelines
================================================================================

Try to answer the following questions in your first section:

#. Why would I want to read this document?

#. What should I know to be able to follow along with this document?

#. What will I have learned by the end of this document?

Common names for the first section are ``Introduction``, ``Overview``, or
``Background``.

If possible, make your document a "how to". Give it a name ``HowTo*.rst``
like the other "how to" documents. This format is usually the easiest
for another person to understand and also the most useful.

You generally should not be writing documentation other than a "how to"
unless there is already a "how to" about your topic. The reason for this
is that without a "how to" document to read first, it is difficult for a
person to understand a more advanced document.

Focus on content (yes, I had to say it again).

The rest of this document shows example reStructuredText markup constructs
that are meant to be read by you in your text editor after you have copied
this file into a new file for the documentation you are about to write.

Example Section
================================================================================

Your text can be *emphasized*, **bold**, or ``monospace``.

Use blank lines to separate paragraphs.

Headings (like ``Example Section`` just above) give your document its
structure. Use the same kind of adornments (e.g. ``======`` vs. ``------``)
as are used in this document. The adornment must be the same length as the
text above it. For Vim users, variations of ``yypVr=`` might be handy.

Example Subsection
--------------------------------------------------------------------------------

Make a link `like this <http://evolvix.org/>`_. There is also a more
sophisticated syntax which `can be more readable`_ for longer links since
it disrupts the flow less. You can put the ``.. _`link text`: <URL>`` block
pretty much anywhere later in the document.

.. _`can be more readable`: http://en.wikipedia.org/wiki/LLVM

Lists can be made like this:

#. A list starting with ``#.`` will be automatically numbered.

#. This is a second list element.

   #. Use indentation to create nested lists.

You can also use unordered lists.

* Stuff.

  + Deeper stuff.

* More stuff.

Example Subsubsection on making code look good
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

You can make blocks of code like this:

.. code-block:: c++

   int main() {
     return 0;
   }

For a shell session, use a ``console`` code block (some existing docs use
``bash``):

.. code-block:: console

   $ echo "Goodbye cruel world!"
   $ rm -rf /

If you need to show LLVM IR use the ``llvm`` code block.

.. code-block:: llvm

   define i32 @test1() {
   entry:
     ret i32 0
   }


TODO: We need to define an Evolvix code-block:
.. code-block:: Evolvix

Even more geeky Subsubsubsection
................................................................................

Don't nest beyond this level! It is not good practice and exhausts the headings
available in HTML.

Some other common code blocks you might need are ``c``, ``objc``, ``make``,
and ``cmake``. If you need something beyond that, you can look at the `full
list`_ of supported code blocks.

.. _`full list`: http://pygments.org/docs/lexers/

However, don't waste time fiddling with syntax highlighting when you could
be adding meaningful content. When in doubt, show preformatted text
without any syntax highlighting like this:

::

                          .
                           +:.
                       ..:: ::
                    .++:+:: ::+:.:.
                   .:+           :
            ::.::..::            .+.
          ..:+    ::              :
    ......+:.                    ..
          :++.    ..              :
            .+:::+::              :
            ..   . .+            ::
                     +.:      .::+.
                      ...+. .: .
                         .++:..
                          ...



If you need to do fancier things than what has been shown in this document,
you can mail the list or check Sphinx's `reStructuredText Primer`_.


Appendix
################################################################################

Here a few bits that may be helpful, some of them specific to the use of 
reST in Evolvix.




Use Evolvix Standard Text Headings 
################################################################################

For a unified appearance of Headings in Evolvix Documentation we recommend 
the following order for Symbols to be used for Headings with deepening
sublevel nesting  (see EDDDb32-TextHeadings.rst):

  +---Main Nesting----+  +---Rare Nesting--------+  +--Transition---+
      # = -                  : .                       _

   @ % & $ | ! * + ^ ~    ? ; ,   \ / ( ) [ ] { }      < >
  +---Deep Nesting----+  +---Extreme Nesting-----+  +--VeryExtreme--->

Copy the right one of these lines and paste them under the line
you want to see as heading (read texts below and in EDDDb32_ for more details):

################################################################################
================================================================================
--------------------------------------------------------------------------------
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
................................................................................
________________________________________________________________________________

The last one was a transition line.

You MUST use these consistently and cannot skip a level. Here are Examples:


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




Document History
================================================================================

While the ChangeLog at the top captures the latest development,
Entries should be moved down here, once they get older and less relevant. 

Yes, this partially overlaps with some information in the Source Code Repository.
However, this list is for a different audience that is not likely to have
access to the Repository at a speed that rivals this built in engine. 


ChangeLog Older 
    Latest entries at the top, as above.   Created, Modified, Reviewed by

Reviewed by ReviewerName on 2014-00-00 version v0r0c3 "Review_Summary__Reviewing_Increased_at_least_the_Change_Counter"
Modified by ModifierName on 2014-00-00 version v0r0c2 "Other_Comment"
Created  by AuthorName   on 2014-00-00 version v0r0c1 "Brief_comment_on_what_was_done"


Documentation Links for reStructuredText (reST)
================================================================================

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html


A list of all DesignDocs is here: `Index/AllAssigned_DesignDoc_Identifiers.rst`_

Official reStructuredText Documentation:

* `Quick Reference <http://docutils.sourceforge.net/docs/user/rst/quickref.html>`_ 
* `reStructuredText Homepage <http://docutils.sourceforge.net/rst.html>`_
* `reStructuredText Specification <http://docutils.sourceforge.net/docs/ref/rst/restructuredtext.html>`_

Documentation examples: 

* The Template that started this document: http://llvm.org/docs/SphinxQuickstartTemplate.html 
* A really nice Example that showcases what reST can do: http://matplotlib.org/sampledoc/
* Another style guide that may present some useful formats: http://docs.plone.org/about/styleguide.html
    


