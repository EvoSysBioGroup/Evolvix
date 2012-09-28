

How to organize library versions:
- for each lib release one folder as downloaded with lib version number
- sources link to specific library versions until they are transitioned manually
- if you keep the original download for convenience then store it outside of this repository.


Seth Keel email 23 Aug 2012 - After a long debugging session:

OK, so I finally had an epiphany.  
./configure needs to be run in the ANTLR directory on each machine.  
This is generally why external dependencies are not included in source repos.  
They have their own installation procedure to follow.  
We will need to run ./configure from CMake every time we build the project.  
This is not a big deal, but will add seconds to the build time.

Seth




Laurence: 
What worked on my mac today (27 Sept 2012):

	sudo /bin/bash ./configure
	
(else it complains about permissions or not being able to find configure...)