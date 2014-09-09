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
Version         : v0r3c1 (SemanticVersion)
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



Compact naming of Numbers/Integers in Explicit Evolvix:
================================================================================


Start with: eg.
    Uint
    Sint
    Float
    
Append the number of Bits needed for storage:
         
     Uint64          
     Sint64           
     Float64   

/// Start  protobuf enums:  ExpressionFragment_ContentType_ID :

                Bool            = 2 ;        
                TriState        = 3 ;
                FourState       = 4 ;
                FiveState       = 5 ;
                Uint3           = 6 ; 
                Sint3           = 7 ; 
                Uint4           = 8 ; 
                Sint4           = 9 ; 
                Uint5           = 10 ; 
                Sint5           = 11 ; 
                Uint6           = 12 ; 
                Sint6           = 13 ; 
                Uint7           = 14 ; 
                Sint7           = 15 ; 
                Uint8           = 16 ; 
                Sint8           = 17 ; 
                Uint9           = 18 ; 
                Sint9           = 19 ; 
                Uint10          = 20 ; 
                Sint10          = 21 ; 
                Uint11          = 22 ; 
                Sint11          = 23 ; 
                Uint12          = 24 ; 
                Sint12          = 25 ; 

                Uint14          = 26 ; 
                Sint14          = 27 ; 
                Uint16          = 28 ; 
                Sint16          = 29 ; 
                
                Uint20          = 30 ; 
                Sint20          = 31 ; 
                Uint24          = 32 ; 
                Sint24          = 33 ; 
                Uint28          = 34 ; 
                Sint28          = 35 ; 
                Uint32          = 36 ; 
                Sint32          = 37 ; 

                Uint40          = 38 ; 
                Sint40          = 39 ; 

                Uint48          = 40 ; 
                Sint48          = 41 ; 

                Uint56          = 42 ; 
                Sint56          = 43 ; 

                Uint64          = 44 ; 
                Sint64          = 45 ; 

                Uint72          = 46 ; 
                Sint72          = 47 ; 

                Uint80          = 48 ; 
                Sint80          = 49 ; 

                Uint88          = 50 ; 
                Sint88          = 51 ; 

                Uint96          = 52 ; 
                Sint96          = 53 ; 

                Uint104         = 54 ; 
                Sint104         = 55 ; 

                Uint112         = 56 ; 
                Sint112         = 57 ; 

                Uint120         = 58 ; 
                Sint120         = 59 ; 

                Uint128         = 61 ; 
                Sint128         = 62; 
                
            //  16 to 32 bit           
                Uint144         = 63 ; 
                Sint144         = 64; 
                Uint160         = 65 ; 
                Sint160         = 66; 
                Uint192         = 67 ; 
                Sint192         = 62; 
                Uint224         = 69 ; 
                Sint224         = 70; 
                Uint256         = 71 ; 
                Sint256         = 72; 
                
            //  64 bit
                Uint320         = 73 ; 
                Sint320         = 74 ; 
                Uint384         = 75 ; 
                Sint384         = 76 ; 
                Uint448         = 77 ; 
                Sint448         = 78 ; 
                Uint512         = 79 ; 
                Sint512         = 80 ; 

                Uint576         = 81 ; 
                Sint576         = 82 ; 
                Uint640         = 83 ; 
                Sint640         = 84 ; 
                Uint704         = 85 ; 
                Sint704         = 86 ; 
                Uint768         = 87 ; 
                Sint768         = 88 ; 
                Uint832         = 89 ; 
                Sint832         = 90 ; 
                Uint896         = 91 ; 
                Sint896         = 92 ; 
                Uint960         = 93 ; 
                Sint960         = 94 ; 
                Uint1024        = 95 ; 
                Sint1024        = 96 ; 

        // Numbers beyond that should use the Bytes type and some conversion....

        // ContentTypeIDs from there to 100 are reserved.
        // Next are Pairs, Triples, Quads and Lists:
        // Spell numbers out as needed in the frame defined here:
        
                Bool_Pair           = 102 ;  // todo spell out series as above
                Sint1024_Pair       = 196 ;
                
                Bool_Triple         = 202 ;  // todo spell out series as above
                Sint1024_Triple     = 296 ;
                
                Bool_Quad       = 302 ;  // todo spell out series as above
                Sint1024_Quad   = 396 ;
                
                Bool_List           = 402 ;  // todo spell out series as above
                Sint1024_List       = 496 ;
                
                

                Float16        = 511 ;
                Float32        = 512 ;
                Float64        = 513 ;
                Float80        = 514 ;
                Float128       = 515 ;
                Float256       = 516 ;
                Float384       = 517 ;
                Float512       = 518 ;
                Float768       = 519 ;
                Float1024      = 520 ;
                
                Float16_Pair        = 521 ;
                Float32_Pair        = 522 ;
                Float64_Pair        = 523 ;
                Float80_Pair        = 524 ;
                Float128_Pair       = 525 ;
                Float256_Pair       = 526 ;
                Float384_Pair       = 527 ;
                Float522_Pair       = 528 ;
                Float768_Pair       = 529 ;
                Float1024_Pair      = 530 ;

                Float16_Triple        = 531 ;
                Float32_Triple        = 532 ;
                Float64_Triple        = 533 ;
                Float80_Triple        = 534 ;
                Float128_Triple       = 535 ;
                Float256_Triple       = 536 ;
                Float384_Triple       = 537 ;
                Float532_Triple       = 538 ;
                Float768_Triple       = 539 ;
                Float1024_Triple      = 540 ;
                
                Float16_Quad         = 541 ;
                Float32_Quad         = 542 ;
                Float64_Quad         = 543 ;
                Float80_Quad         = 544 ;
                Float128_Quad        = 545 ;
                Float256_Quad        = 546 ;
                Float384_Quad        = 547 ;
                Float542_Quad        = 548 ;
                Float768_Quad        = 549 ;
                Float1024_Quad       = 550 ;
                
                Float16_List        = 551 ;
                Float32_List        = 552 ;
                Float64_List        = 553 ;
                Float80_List        = 554 ;
                Float128_List       = 555 ;
                Float256_List       = 556 ;
                Float384_List       = 557 ;
                Float552_List       = 558 ;
                Float768_List       = 559 ;
                Float1024_List      = 560 ;
                

 // storage in protocol buffer...                
     repeated   varint              Uint64              = 3  [default = 0] ;              
     repeated   svarint             Sint64              = 4  [default = 0] ;    
     repeated   double              Float64             = 5  [default = 0] ;
           




                
                
                ////////    We Need to have combinations between 
                ////////    the following numbers, so we can
                ////////    specify a lower and higher limit 
                ////////    for the range that can be legal values.
                
                // All values above have the - lowest possible value as the lower limit,
                // and the type specified is the highest value. 
                
                // now we need ones that enforce a minimal size / number of stored bits....
                  
                
                // see boost / LLVM libraries have int8_16bit size or similar.
                 
                




    // Decided agains: Too long.
            Int64Usign     = 4 ;
            Int64Sign      = 6 ;


            // Actual Content is being described:
            Content_Text                    // UTF-8 as long as ProtoBuff supports it; use Unsigned_1 as lower and Unsiged_2 as upper boundary for lengths allowed.
            Content_Bytes                   // UTF-8 as long as ProtoBuff supports it; use Unsigned_1 as lower and Unsiged_2 as upper boundary for lengths allowed.
            Content_Integer64_Unsigned      // stored in Integer64_Unsigned_1    
            Content_Integer64_Unsigned_Pair // stored in Integer64_Unsigned_1 and Integer64_Unsigned_2 (Min-Max, etc is interpretation...)
            Content_Integer64_Signed        // stored in Integer64_Signed_1 
            Content_Integer64_Signed_Pair   // stored in Integer64_Signed_1 and Integer64_Signed_2 
            Content_Float64                 // stored in Float64_1
            Content_Float64_Pair            // stored in Float64_1 and Float64_2
            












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
http://www.boost.org/doc/libs/1_56_0/libs/integer/doc/html/boost_integer/cstdint.html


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

