********************************************************************************
Evolvix DesignDocs Quickstart ReStructuredText Template
********************************************************************************

TODO--- get update from EDDD empty....

AuthorsList 

Filename        : __Evolvix_DesignDocs_Quickstart_reST_Template.rst     
DesignDoc Scope : Provide an easy quickstart template for DesignDocs
        
Version         : v0r0c1 (SemanticVersion)
Date            : 2014-00-00
Stability       : Experimental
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


A list of all DesignDocs is here:

In Index/AllAssigned_DesignDoc_Identifiers.rst




Please use the standardized headings:

This is a Level-1 Heading
********************************************************************************

This is a Level-2 Heading
================================================================================

This is a Level-3 Heading
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

This is a Level-4 Heading
--------------------------------------------------------------------------------




The text below is adopted from what LLVM recommends as Quickstart Template.


Introduction and Quickstart
===========================

This document is meant to get you writing documentation as fast as possible
even if you have no previous experience with reStructuredText (= reST). 

The goal is to take you from the state of "I want to write documentation" 
to actually getting started and then have everything committed 
as quickly as possible.

TODO: Adjust Links + commit address!
You can find this document in 
``Documentation/DesignDocs/_Start_Here/__Evolvix_DesignDocs_reST_QuickstartTemplate.rst ``.
You should copy it, open the new file in your text editor, write your docs, and
then send the new document to Evolvix-commits for review.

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
==========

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
===============

Your text can be *emphasized*, **bold**, or ``monospace``.

Use blank lines to separate paragraphs.

Headings (like ``Example Section`` just above) give your document its
structure. Use the same kind of adornments (e.g. ``======`` vs. ``------``)
as are used in this document. The adornment must be the same length as the
text above it. For Vim users, variations of ``yypVr=`` might be handy.

Example Subsection
------------------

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

Example Subsubsection
^^^^^^^^^^^^^^^^^^^^^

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

Hopefully you won't need to be this deep
""""""""""""""""""""""""""""""""""""""""

If you need to do fancier things than what has been shown in this document,
you can mail the list or check Sphinx's `reStructuredText Primer`_.

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html
