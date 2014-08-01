********************************************************************************
All Numeric Types in Evolvix
********************************************************************************


Laurence Loewe


DesignDoc Scope :
    List and define all Numerical Types accessible in Evolvix and
    all languages associated with it.
    Define all related "special" numbers and important semantics.
    Detail the "Numeric Tower" used in Evolvix and all 
    transformations in it that are legal. 
    Define all Types related to Numeric Accuracy.
    Consistent of these types is mandatory for all Stable Evolvix Code.
    Mathematical accuracy and numerical precision are essential core goals
    of Evolvix; thus a consistent use of Numeric Types in Evolvix 
    is essential.
    
        
Filename        : EDDDb97-Evolvix-NumericTypes-All.rst     
Version         : v0r3c0 (SemanticVersion)
Date            : 2014-07-31
Stability       : Testing    
Importance      : Highest = Longterm Essential Core Infrastructure    
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion

Comments        : 
    "DO NOT USE" correspondingly marked Code or concepts
    for Implementations that require high quality and long-term stability.

ChangeLog:

Created   by Laurence Loewe   on 2014-07-31 version v0r3c0 "After redoing numbers several times, settling on something close to this."

TODO: 

* Define "EDDD-Importance : Highest = Longterm Essential Core Infrastructure" 
* add links to what other langues do. 
* Define the typedefs for C++ and all associated languages, including Evolvix
* Define all policies related to Numerical Accuracy.



Numeric Types in Evolvix
********************************************************************************


Requirements:
================================================================================


Check:

    List and define all Numerical Types accessible in Evolvix and
    all languages associated with it.
    Define all related "special" numbers and important semantics.
    Detail the "Numeric Tower" used in Evolvix and all 
    transformations in it that are legal. 
    Define all Types related to Numeric Accuracy.
    Consistent of these types is mandatory for all Stable Evolvix Code.
    Mathematical accuracy and numerical precision are essential core goals
    of Evolvix; thus a consistent use of Numeric Types in Evolvix 
    is essential.

    Touches also the indexing integrity and the long term possibility
    to port to platforms of different bit sizes (small or large). 
    
    Guiding principles: 
    
    * Always specify accuracy so you have enough for your
      worst case (to deliver functionality).
      
    * Always specify the minimum you can get away with (to save resources).
    
    * Avoid locking types down if you can (specify a range and leave the
      specifics to the compiler)
      
    * Use precise locked down types if you have hardware speed or other
      external requirements driving the decision. 




Numeric Tower in Typed Racket
********************************************************************************

See

https://github.com/plt/racket/blob/master/pkgs/typed-racket-pkgs/typed-racket-lib/typed-racket/types/numeric-tower.rkt

References:

Vincent St-Amour, Sam Tobin-Hochstadt, Matthew Flatt, and Matthias Felleisen. 2012. Typing the numeric tower. In Proceedings of the 14th international conference on Practical Aspects of Declarative Languages (PADL'12), Claudio Russo and Neng-Fa Zhou (Eds.). Springer-Verlag, Berlin, Heidelberg, 289-303. DOI=10.1007/978-3-642-27694-1_21 http://dx.doi.org/10.1007/978-3-642-27694-1_21
See http://www.ccs.neu.edu/home/stamourv/papers/numeric-tower.pdf
See http://dl.acm.org/citation.cfm?id=2187146


Numeric Types in LLVM
********************************************************************************

http://llvm.org/docs/doxygen/html/classllvm_1_1IntegerType.html
http://llvm.org/docs/doxygen/html/group__LLVMCCoreTypeInt.html


 
Numeric Types in other systems: JavaScript
********************************************************************************




Numeric Types in other systems: C++
********************************************************************************

http://www.boost.org/doc/libs/1_55_0/libs/integer/doc/html/boost_integer/cstdint.html


For writing Numbers as Text 
================================================================================

 - UniCode 7.0  http://www.unicode.org/charts/PDF/U0000.pdf   or
   http://www.unicode.org/Public/7.0.0/ucd/UnicodeData.txt
 - http://en.wikipedia.org/wiki/ASCII


Conversion API Functions to and from Text...
================================================================================


BOOST 1.55
================================================================================

http://www.boost.org/doc/libs/1_55_0/libs/integer/ 

Boost.Integer
Beman Dawes
Daryle Walker
Gennaro Prota
John Maddock

http://www.boost.org/doc/libs/1_55_0/libs/integer/doc/html/boost_integer/cstdint.html

Boost Math

http://www.boost.org/doc/libs/1_55_0/libs/math/ 

http://www.boost.org/doc/libs/?view=category_Math

