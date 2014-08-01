================================================================================
Evolvix Storage System Candidates
================================================================================

Laurence Loewe

DesignDoc Scope : 
Develop and evaluate long-term scalable robust storage solution candidates for Evolvix.


Filename        : EDDIa2-Storage-System-Candidates.rst             
Version         : v0r0c1 (SemanticVersion)
Date            : 2014-07-29
Stability       : Experimental
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion


ChangeLog:

Created  by Laurence Loewe  on 2014-07-29 version v0r0c1 "KO: Found XtreemFS"

TODO: review by Seth and then Group





Storage Requirements
================================================================================

Existing Candidate Systems
================================================================================

Evaluations of Candidates
================================================================================




XtreemFS
--------------------------------------------------------------------------------


Our easy shortcut to storage in Evolvix is of course local only, but I was wondering, whether we shouldn't consider a look at xtremFS at some point.
That could be later (as we can redirect a lot of stuff to XtremFS using their mount client) or we could also go through their BSD open source library  "libxtremfs", which allows us to integrate it into our code (and hence makes it all much faster....). XtreemFS could become another type of MemoryType in Evolvix....

Maybe this gives us what we were looking for:





I just found

	http://www.xtreemfs.org

which seems to have quite a bit of the features that we'd be interested in *and* seems to have cross platform clients *and* is transparent in terms of what gets replicated how much etc  (they stripe to increase performance, but that can be reduced to 1, which will store a file in one place, but that is still separate from its meta data; their manual is under "support" in case you wonder).

Looking at these features, I thought this was very impressive and has the potential to be a solution that might even work for both use cases we discussed today. They provide:

	- Posix semantics
	- ACLs
	- Authentication via external auth-server using X509 certificates

How does this look? 
How much effort will it take to install this? 

What are the key features that we need that this system doesn't do?  

The only one that I could find and that may seriously limit some use cases is "performance". They say that their performance is decent, but slower than a "local only" system and slower than a "dedicated cluster fs". This is the price they have to pay for the increased reliability (everybody has to pay that price somewhere...). 

For a use case "office" ("Document storage") I think performance is not a problem (assuming their Client is decently reliable...). 

For a research computing use-case, I would argue that most of the time, performance is also not that critical, as long as the job gets done in a reasonable amount of time. Also, if specific use cases need particularly high performance then (pending on what that means) one can always have particularly high-performance solutions (that then necessarily either trade reliability or the size of data they can handle).

While this project seems stable enough to take a good look, it might still not be all we need (eg. I don't know how it handles tons of small files... and where its scalability limits are, but their hash-based design inspires some confidence..., although their hot-failover while playing a video was impressive, see movie)

Gluster and commandline access is nothing for many Biologists, having their stuff on a mountable FS may work for them. For researcher looking for LOTS of data to store, this should work and administration seems reasonable (they also seem to have quota's for their folders). 

Maybe we can try this out on some older machine to see: 
	- if the Clients and general setup look anywhere near decent for office use
	- performance / features etc are OK for what I might call "high-reliability" research use (vs "high-performance" use)
	- if the admin overhead of setting this up and running this looks manageable?
	- if you run into insurmountable headaches when trying to do this (i.e. they make you give up with no reasonable hope to recover).

This find for me today was a big surprise.

Even if we do not end up using it. I think the exercise of thinking about what is it that we need that xtreemFS does *not* provide (other than high-performance) will be very extremely helpful for developing a good storage strategy.




---------


