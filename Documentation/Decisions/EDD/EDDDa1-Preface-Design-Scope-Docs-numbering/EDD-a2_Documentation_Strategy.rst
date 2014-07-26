================================================================================
Evolvix Documentation Strategy Overview
================================================================================

Laurence Loewe


Filename : EDD-a2_Documentation_Strategy.rst             
Version  : v0r2c0
Date     : 2014-07-16
Superseded by : None Supersedes: none  
Updated by: none Updates: none..... (see RFC)


Why Evolvix Decision Documents?
===============================

This page is a introduction to decision documents, why they are important and how to use them. The page is highly visible as everybody working with evolvix will need to know how decision documents work and how to effectively use them in order to help us all coordinate our work.

.... more detailed description to follow......

 

The role of posters: Facilitate coherent design

Many of the decision documents take the form of an Omnigraffle poster. Here is why:

    Posters provide much better space to bring together complex information. No limitation to 1080p screensize or a letter-size view.
    Posters can be printed on paper and thus greatly expand the "screen real estate" for design sessions.

Goal: Keep Decision Document Posters consistent with the actual code design. All other documentation should flow from here.



Numbers + IDs
===============================

Decision (2014-06-23) - Decision documents ID are pure names starting with EDD- and an increasing 4 digit integer, for example EDD-0001. These are immutable.  Once allocated, the ID can not be modified or deleted. The document must contain a status to indicate the current state of the decision document (status: draft, proposed, accepted, obsolete, superseded).


== > do page on "Sorted Numbers".



Categories of Documentation 
===============================




 
The role of tutorials: Help newcomers to get started
==============================================================

We will need something here soon to facilitate adoption.



The role of Doxygen: Help developers to look up details
==============================================================

We need this for our own sake to keep track of where we are.
The role of LaTeX: Help power users to look up details

We might not need this now, since we have the posters and Doxygen to look up what we need ourselves. However, at some point we will need a well written LaTeX manual that documents all details.

Ideally we should find an automated way to compile this, similar to what R does. ==> Task: Design a built in R-like Help system that can be called interactively and that can also be exported to PDF and to Web.

 

 
Other forms of Documentation

It is not clear that we need a lot of other documentation. Confluence in this view is mostly a space to keep decision documents that are not posters and a space to help develop ideas on their way to a more permanent place.

 

 



If you need to do fancier things than what has been shown in this document,
you can mail the list or check Sphinx's `reStructuredText Primer`_.

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html
