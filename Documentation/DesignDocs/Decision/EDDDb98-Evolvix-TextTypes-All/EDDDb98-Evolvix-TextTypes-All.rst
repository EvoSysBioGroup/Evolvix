********************************************************************************
All Text Types in Evolvix
********************************************************************************


Laurence Loewe


DesignDoc Scope :
    List and define all Text Types accessible in Evolvix and
    all languages associated with it.
    Define all related "special" Texts and important semantics.
    Detail the "Text Tower" used in Evolvix and all 
    transformations in it that are legal. 
    Define all Types related to Textual Representation.
    Use only UTF-8 and 7bitASCII for Files....
    Consistent of these types is mandatory for all Stable Evolvix Code.
    Denote borders between TextSymbol, Byte, Text and ByteString, and Sequence.
    Do NOT define TextManipulation APIs, TextSymbols etc.
    
        
Filename        : EDDDb98-Evolvix-TextTypes-All.rst     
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

Created   by Laurence Loewe   on 2014-07-31 version v0r3c0 "KO - Pasted drafts from elsewhere; after redoing texts several times and learning much about Unicode, settling on something close to this."

TODO: 

* Define "EDDD-Importance : Highest = Longterm Essential Core Infrastructure" 
* add links to what other langues do. 
* Define the typedefs for C++ and all associated languages, including Evolvix
* Define all policies related to Numerical Accuracy.



Text Types in Evolvix
********************************************************************************


Requirements:
================================================================================


Check:

    List and define all Text Types accessible in Evolvix and
    all languages associated with it.
    Define all related "special" Texts and important semantics.
    Detail the "Text Tower" used in Evolvix and all 
    transformations in it that are legal. 
    Define all Types related to Textual Representation.
    Use only UTF-8 and 7bitASCII for Files....
    Consistent of these types is mandatory for all Stable Evolvix Code.
    Denote borders between TextSymbol, Byte, Text and ByteString, and Sequence.
    Do NOT define here TextManipulation APIs, TextSymbols etc.

    Touches on the longterm semantic stability and integrity. 
    It thus essential.
    
    Guiding principles: 
    
    * Always specify all encodings allowed so you have enough for your
      worst case (to deliver compatibility).
      
    * Always specify the minimum you need to lock down ambiguity and save resources.
    
    * Avoid locking types down if you can (specify a range and leave the
      specifics to the compiler)
      
    * Use precise locked down types if you have hardware speed or other
      external requirements driving the decision. 




Annotating  Evolvix Text Types
********************************************************************************

All Texts are

 - UniCode 7.0  http://www.unicode.org/charts/PDF/U0000.pdf   or
   http://www.unicode.org/Public/7.0.0/ucd/UnicodeData.txt
 - http://en.wikipedia.org/wiki/ASCII

in addition to Evolvix specific considerations that we keep to a minimum.

They are only added, where they are likely to be useful as part of an ANTLR
error message (which may produce the Symbol Name) and for occasions,
where using a certain symbol would go against fundamental Evolvix conventions
(eg. "." is connected to ItemNames and "!" to Infos, not the other way round).




System of Abbreviation
================================================================================ 
    
    
The following enums can be / are defined as needed:

    * UTF8byte              // 1 byte, 256 values, integrating ASCII + TextByte
    * ASCII                 // 1 byte, 128 values, only ASCII, no Unicode = Text_7bit
    * EvolvixTextASCII      // 1 byte, 128 values, only ASCII, no Unicode = Text_7bit
    * EvolvixTextByteCode   // 1 byte, 128 values, no ASCII, upper 128bit; no sense alone
    * EvolvixTextByte       // same as UTF8byte = EvolvixTextASCII + EvolvixTextByteCode
    * EvolvixTextSymbol     // is identical with EvolvixTextByte for the first 128 codepoints but diverges then: TextSymbols are always valid UnicodeCodePoints
    * EvolvixTextSymbol_Semantics_UnicodeName // Technical Name          



UnicodeSymbol vs EvolvixTextSymbol vs EvolvixTextByte
================================================================================


Here are some important distinctions to make:

    UnicodeSymbol_UTF8  = UTF-8 encoded Unicode Code Point, can be >1 byte long
    UnicodeSymbol       = unsigned integer Unicode Code Point of sufficient length (8-32bit?)
    EvolvixTextSymbol   = same as Unicode Symbol, may have Evolvix specific Names
    EvolvixTextByte     = guaranteed to be 1 byte and to be UTF-8
    
The first two provide meaningful semantic units for each entry
(where Unicode or Evolvix define the meaning) and the Symbol can be
several bytes long (as specified by UTF-8). 

In contrast, each EvolvixTextByte is guaranteed to be 1 byte. It is also 
guaranteed to be part of a sequence of such bytes that make up a meaningful
Unicode text using the UTF-8 encoding. 

This enables more control over the processing of bytes/symbols in Evolvix.

Initially, we will only allow the lower 7bits of ASCII=Unicode, 
which will get the Evolvix Type   
    ":Text-7bit" and ":Text"
Any higher Unicode symbols are only allowed in strings and will be treated
as a black box for now. 

Working out the details of EvolvixTextSymbol will require a solution that
is fully compatible with Unicode and a new version of the Evolvix parser
along with String processing, internationalization of identifiers 
(without Quotes), extension of legal whitespace and other localization topics.
All this is complicated by security requirements that need to provide ways
to ensure that deliberate "typos" producing similar looking identifiers
(possibly URLs) can not be used easily to point to dangerous code.

To circumvent all this, we will stick with 7bit text for now as described above.


Current ANTLR Lexer in Evolvix ==== Only recognize UniCodeSymbols
================================================================================

To simplify constructing the ANTLR parser while we are waiting for the
next generation Evolvix parser (Earley based, can handle ambiguity 
and can produce better error messages), we will 
minimize Lexer responsibilities (simplifies writing parser rules).

The Lexer will only have to recognize the EvolvixTextByte / EvolvixTextSymbol
items defined below and NO additional larger units!


Excursion: Multi Quote Markers and Text recognition in Lexer
--------------------------------------------------------------------------------

Use case:
Make longer texts easier to recognize (e.g. Details Texts can be long...)

Problem: no more clear what starts and what stops the string.
         E.g. :   ' x ' = OK.  and '' is empty, but what is '''' 2 empty strings?

Solution: ONLY allow '' for QuoteSingleMarkerEmptyText.
            ==> EVERYTHING longer than '' must be opening that is expected
                to close with a 3x' or longer '''' sequence.
                
==> that would make it possible to recognize the Quoted texts in the Parser.


BUT it would make it impossible to 

    * Check reST syntax in texts
    * use Substitution syntax for automated replacements in texts
    * use include statements in Texts (if they are of the right type that allows that!  :TextIncludingFiles or so)
    * Use CriticMarkup!
    
==> Can't even do String recognition in the parser....

============> that settles it. 














Evolvix Text Types: Parser Rules for recognizing....
********************************************************************************



        Text                    = 20 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        Text_List               = 21 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        

        Text_PunctuationSequence            = 22 ;  //  
        Text_Characters_Upper_AtoZ_ASCII    = 23 ;  //   
        Text_Characters_Lower_atoz_ASCII    = 24 ;  //   
        Text_Digit_ASCII                    = 25 ;  //    
        
        
        Text_Identifier                     = 26 ;  //    
        Text_Identifier_List                = 27 ;  //    
        Text_Number                         = 28 ;  //   incl float; any conversion; but only 1 single number...  
        Text_Number_List                    = 29 ;  //    
        Text_UserIndex                      = 30 ;  //    
        Text_UserIndex_List                 = 31 ;  //   
         
        Text_SemanticVersion                = 32 ;  //    
        Text_URL                            = 33 ;  //    
        Text_URI                            = 34 ;  //    
        
        TimeStamp_Text                      = 40 ;  //    
        TimeStamp_NTPv4_128bit              = 41 ;  //   Raw time bits  


        Link_Global_ID_Text         = 50;   // For mapping textual representations in source code...
        Link_QuestWide_ID_Text      = 51;
        Link_Memory_ID_Text         = 52;
        Link_Symbol_ID_Text         = 53;
        Link_Local_ID_Text          = 54;
        
        Link_Global_ID              = 55;   // binary most efficient link storage...
        Link_QuestWide_ID           = 56;
        Link_Memory_ID              = 57;
        Link_Symbol_ID              = 58;
        Link_Local_ID               = 59;
                
                


     
    Text_UTF8  === Text
    Text_7bit  txt7     ===  7bit ASCII, but could be something else too...  eg  :EvolvixCode:English:Explicit
    Text_6bit  txt6     === LLVM identifier se
    Text_5bit           === base 32 char set
    Text_4bit           === Generic Type for :Hex, :DNA_Sequence_4bit, ...
    Text_2bit           === Generic Type for DNA_Sequence_4bit  == ATCG
    Text_1bit  txt1     === Generic Text representation of bit field. 

                            Text_7bit
                            Text_Quoted ...
                            ....
                            Bool
                            ....
                            URL
                            URI
                            TimeStamp_NTPv4_128bit









        
            // The enums above determine how the following actual data is to be interpreted (or ignored)
            // Total size of fragment on 64 bit machine:  8byte enum; 22byte string, 22byte bytes, 4x8byte for the 4 int64, 8byte float64, 4 byte float32, maybe later extend by 16byte float128
            

    Text_UTF8  === Text
    Text_7bit  txt7     ===  7bit ASCII, but could be something else too...  eg  :EvolvixCode:English:Explicit
    Text_6bit  txt6     === LLVM identifier se
    Text_5bit           === base 32 char set
    Text_4bit           === Generic Type for :Hex, :DNA_Sequence_4bit, ...
    Text_2bit           === Generic Type for DNA_Sequence_4bit  == ATCG
    Text_1bit  txt1     === Generic Text representation of bit field. 
        For the 1-7 bit types  :
        - The bits specify the character length;
        - There is type info that specifies what each int means in UTF8
        - No ambiguity is allowed in these texts
        - each Generic Type of xbit text has a default specific type 
            (e.g. 6bit LLVM, 4bit: Hex, 2bit: ATCG, 1bit= 01)  
        - 8bit texts is missing yet. Must sort out UTF/encoding/ etc issues.
          (use bytes in the mean time)     
        
Parser Relevant:
            
            
    TextFloatNumbers.....        
            
    Text_Digits_0to9    // contains only digits, no space, (could be Integer or other)
    Text_Characters_Lower_atoz  // only Lower case a...z
    Text_Characters_Upper_AtoZ  // only Upper case A...Z
    Text_Identifier     // Any Text qualifying as an Identifier (incl Quoted ones)
    
    
    // keep quotes separately in separate fragment because it is nothing on the content...  (Think about this...)
    Text_Quote                      is any of the following...
    Text_Quote_in_1x_SingleQuote
    Text_Quote_in_3x_SingleQuote
    Text_Quote_in_1x_DoubleQuote
    Text_Quote_in_3x_DoubleQuote
      





                
        ////////////////  Texts and Sequences                
                
        //      ByteSequence    = 701 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
        //      Text            = 702 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Text_UTF8       = 702 ;  // By default UTF-8 Maps to same ID as Text
                Text_7bit       = 703 ; 
                Text_6bit       = 704 ;
                Text_5bit       = 705 ;
                Text_4bit       = 706 ; 
                Text_3bit       = 707 ;
                Text_2bit       = 708 ;
                Text_1bit       = 709 ;
                
                ByteSequence_Pair    = 711 ;
                Text_Pair            = 712 ;        // By default UTF-8
                Text_UTF8_Pair       = 712 ;        // Maps to same ID as Text
                Text_7bit_Pair       = 713 ; 
                Text_6bit_Pair       = 714 ;
                Text_5bit_Pair       = 715 ;
                Text_4bit_Pair       = 716 ; 
                Text_3bit_Pair       = 717 ;
                Text_2bit_Pair       = 718 ;
                Text_1bit_Pair       = 719 ;
                
                ByteSequence_Triple     = 721 ;
                Text_Triple             = 722 ;        // By default UTF-8
                Text_UTF8_Triple        = 722 ;        // Maps to same ID as Text
                Text_7bit_Triple        = 723 ; 
                Text_6bit_Triple        = 724 ;
                Text_5bit_Triple        = 725 ;
                Text_4bit_Triple        = 726 ; 
                Text_3bit_Triple        = 727 ;
                Text_2bit_Triple        = 728 ;
                Text_1bit_Triple        = 729 ;
                
                ByteSequence_Quad    = 731 ;
                Text_Quad            = 732 ;        // By default UTF-8
                Text_UTF8_Quad       = 732 ;        // Maps to same ID as Text
                Text_7bit_Quad       = 733 ; 
                Text_6bit_Quad       = 734 ;
                Text_5bit_Quad       = 735 ;
                Text_4bit_Quad       = 736 ; 
                Text_3bit_Quad       = 737 ;
                Text_2bit_Quad       = 738 ;
                Text_1bit_Quad       = 739 ;
                
      //        ByteSequence_List    = 741 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
      //        Text_List            = 742 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Text_UTF8_List       = 742 ;  // By default UTF-8 Maps to same ID as Text
                Text_7bit_List       = 743 ; 
                Text_6bit_List       = 744 ;
                Text_5bit_List       = 745 ;
                Text_4bit_List       = 746 ; 
                Text_3bit_List       = 747 ;
                Text_2bit_List       = 748 ;
                Text_1bit_List       = 749 ;
                
                





Parser Rules for Recognizing Quoted Text
--------------------------------------------------------------------------------



TODO: clean up below:   quotes...  need to be in Punctuation Fragments....


----
This is a quoted heading.

Rest below is to be cleaned up....              

Excursion: How to handle Multiple opening quotes to make longer texts easier to recognize
    I thought I could recognize the following. 
    PROBLEM: However, 
    that makes it impossible to have and handle a line of """""""""""""""
    that we originally wanted to use for e.g. starting / stopping detailed text.
    ===> cant recognize these in Lexer either...
    
    
    Alternative:???????? Try out in Lexer/Parser
    
    Have Lexer recognize
    Fragments
       QuoteSingleMarkerAlone         '
       QuoteSingleMarkerEmptyText         ''   // MUST NOT use more quotes for empty strings!
            // also it doesnt make sense to use  say '''' or '''''' for empty strings!
            ==> if Emptystring is a separate symbol and cannot be triple quoted, then the 4,5,6 quoted problems go away!
       QuoteSingleTripleMarkerAlone         '''
       QuoteSingleTripleMarkerEmptyText        '''''''    === ILLEGAL (who would write this anyway!)
       
       QuoteSingleQuadruple or Quintuple or Sixtuple are illegal for opening 
       (creates conflict with empty triple quoted string MarkerAlone         '''

                (''') (')*
    
    
            TextQuotedSingle = ' ... '
            TextQuotedDouble = " ... "
            TextQuotedTripleSingle = ''' ... '''
            TextQuotedTripleDouble = """ ... """
    
    PROBLEM: THE EOF ERROR IS HORRIBLE FOR USERS, IF THEY FORGET THE FINAL QUTOES
    ==> CANT EVEN HAVE TEXT QUOTES IN HERE.... 

    Store as an enum or such, which type of Quoting was used.
    
All these could have multiple uses, but are sufficiently basic to warrant 
Lexer recognition without too much parser complication.    
While more work for the parser makes the parser slower, the added
flexibility will be worth it, especially since none of our applications 
are expected to be parse bound.

The Lexer shall not recognize Whitespace or Comments, as these may be
needed later (eg for pretty printing or layout preserving). 

We cannot recognize ExplicitName in the Lexer:
        ExplicitName = (A..Z, a..z)  (A..Z, a..z, _, 0..9)*   
As this includes too many categores. For example, we may need a 
        :Text-6bit or
        :Text-5bit  == base 32...
all of which would be technically "ExplicitName" and hence no longer differentiable
in the parser. 
The same may be true for
        DigitSequence  = (0..9)+
(e.g. when using 0101 to indicate mutation patterns...)

ExplicitEvolvix allows now and in the future only "ExplicitName" 
identifiers using
        ExplicitName = (A..Z, a..z)  (A..Z, a..z, _, 0..9)*   
to enable automated restrictions of otherwise dangerous Unicode,
but that is to be checked in the Parser too.




Escaping Symbols in Quoted Text


All Symbols can be accessed using the following mechanisms:
*    \U10  for LineFeed 
*    \U_LF for LineFeed   ???  Underscore (Tag) or Colon (Type)??? but do not do as in C: \n ....
*    \\ for \ 
*    \" for " 
*    \' for '


Digit = DIGIT

STRING
    :  '"' ( Escape_Sequence | ~('\\'|'"') )* '"'
    ;

CHAR:  '\'' ( Escape_Sequence | ~('\''|'\\') ) '\''
    ;


fragment
Digit_Hexadecimal : ('0'..'9'|'a'..'f'|'A'..'F') ;

fragment
Escape_Sequence
    :   '\\' ('a'|'b'|'t'|'n'|'f'|'r'|'\"'|'\''|'\\')  // check control codes below!
    |   Escape_Unicode_Hexadecimal
    |   Escape_Unicode_Decimal
    ;


fragment
Escape_Unicode_Hexadecimal
    :   '\\' 'u' Digit_Hexadecimal Digit_Hexadecimal Digit_Hexadecimal Digit_Hexadecimal
    ;
fragment
Escape_Unicode_Decimal
    :   '\\' 'U' DIGIT+
    ;



TODO: Clean up the section above...
--------------------------------------------------------------------------------

see above...



Evolvix Text Types in Typed Racket
********************************************************************************

Evolvix Text Types in Python 3
********************************************************************************

See docs on Strings + Unicode + Text ... + string + text api...


Evolvix Text Types in ProtocolBuffer and Antlr
********************************************************************************

System of Abbreviation
================================================================================ 
    
    
The following enums can be / are defined as needed:

    * UTF8byte              // 1 byte, 256 values, integrating ASCII + TextByte
    * ASCII                 // 1 byte, 128 values, only ASCII, no Unicode = Text_7bit
    * EvolvixTextASCII      // 1 byte, 128 values, only ASCII, no Unicode = Text_7bit
    * EvolvixTextByteCode   // 1 byte, 128 values, no ASCII, upper 128bit; no sense alone
    * EvolvixTextByte       // same as UTF8byte = EvolvixTextASCII + EvolvixTextByteCode
    * EvolvixTextSymbol     // is identical with EvolvixTextByte for the first 128 codepoints but diverges then: TextSymbols are always valid UnicodeCodePoints
    * EvolvixTextSymbol_Semantics_UnicodeName // Technical Name          




Unicode in ANTLR3
--------------------------------------------------------------------------------


TODO: Clean up once code is implemented... and decide where that Content lives
      (here or in EDDDb99_ ?)


Here is the current strategy for using Unicode in Antrl3:

1. try tell antlr the file is UTF8.   => all higher  \u00EF..\uFFFF  chars are just "unicode sequence" or 
"UnicodeSymbol"

2. test if it works.

3. Make sure the file is really UTF-8 (means some special chars at beginning)
   see: http://antlr.1301665.n2.nabble.com/UTF-8-charVocabulary-in-options-in-3-3-td7578297.html

4. If not treat it all as 8 bit and leave the sequences there all non-sliced up.


       * ANTLR Lexer  and           
        
            LexemeNameStartsWithCapital    :   'x'  ;   // or
            UnicodeChar    :   \u00EF..\uFFFF  ;        // parse as is...
        
        
        
Unicode into ANTLR
================================================================================ 

          ANTLR3 accepts Unicode input files with characters in the range \u0000..\uFFFF 
          ( see http://stackoverflow.com/questions/10968431/antlr-charvocabulary-error )
                    that is only 16 bit, not 32bit Unicode... 

          See also code: http://cci.lbl.gov/cctbx_sources/ucif/antlr3/src/antlr3filestream.c
          which might suggest we might want to change it all to 
            ANTLR3_ENC_UTF8    (instead of ANTLR_ENC_8BIT)
            
          BUT:  can we call this???
          
            // Install the UTF8 input routines
            //
            antlr3UTF8SetupStream(input);
          
                          Relevant bits of ANTLR Code:
                
                                Evolvix_Language_Definition_ANTLRLexer::InputStreamType input((ANTLR_UINT8*)Quest_File_Path.c_str(), ANTLR_ENC_8BIT);
                                Evolvix_Language_Definition_ANTLRLexer eLexer(&input);	    // CLexerNew is generated by ANTLR
                
                            where:
                
                                /// General latin-1 or other 8 bit encoding scheme such as straight ASCII
                                ///
                                #define ANTLR_ENC_8BIT     4
                                
                                /// UTF-8 encoding scheme
                                ///
                                #define ANTLR_ENC_UTF8     8
                
          


TODO: Clean up Unicode section above (once implemented and test code stands)    
    
    
    

    
    
    
    
    
 
Text Types in LLVM
********************************************************************************



 
Text Types in other systems: JavaScript
********************************************************************************




Text Types in other systems: C++
********************************************************************************


