|  _`EDDDb99`                                     = brief stable EDD link target 
|  _`EDDDb99-Evolvix-TextSymbols-All`          = explicit stable EDD link target

################################################################################
All Evolvix Text Symbols 
################################################################################


Laurence Loewe

In Scope  
    List and define all EvolvixTextSymbols that can be used in any
    Text that can be parsed by any Evolvix parser as "Text" (vs other Content).
    The choice of names for EvolvixTextSymbols is heavily influenced
    by the Evolvix "Punctuation Sequences" approach to Syntax and Semantics
    (which aims for a mapping between Syntax and Semantics that is as 
    close and as intuitive as possible to make it easy to learn Evolvix). 
    Most of this EDDD is concerned with the ASCII symbols that embody the
    "Punctuation Gold" and are the "prime semantic real-estate" that can be
    allocated in any simple ASCII based system. 
    The names given here are used widely in Evolvix and are 
    highly visible in error messages. Thus the choice of these names is 
    important and subject to intense scrutiny and review.
    Once fixed, these names shall never be changed and shall reliably map
    to the Content (unsigned integer number) they denote. 
    
Out of Scope  
    Actual full explanations of PunctuationSyntax, the various symbols 
    and the concepts behind them. That is why the following 128 EDDs are 
    dedicated for discussing these things and the PuncutationSequences
    for each of the 128 ASCII symbols.
    
RevisionInfo:
| Filename       : EDDDb99-Evolvix-TextSymbols-All.rst           (see EDDDb31_ )
| Date           : 2014-08-05                                    (see EDDDb32_ )
| EditIntegrity  : KO                                            (see EDDDa4_  )
| SemanticVersion: Whole File  :     Va0Ra3Ca1                   (see EDDDa2_  )
| SemanticVersion: All Elements: max:Va0Ra3Ca0 - min:            (see EDDDa2_  )
| Superseded by  : None                                          (see EDDDa2_  )
| Supersedes     : None                                          (see EDDDa2_  )
| Updated by     : NextVersion                                   (see EDDDa2_  )
| Updates        : LastVersion                                   (see EDDDa2_  )

Maturity:       
| IntegrityTotal      : OKOOOO                                   (see EDDDa4_  )
|   ..Semantic        : OKOOOO                                   (see EDDDa4_  )
|   ..Realism         : OKOOOO                                   (see EDDDa4_  )
| Status Decision     : Prototyping                              (see EDDDa6_  )
| All Stability : Testing Recommended Stable                     (see EDDDa6_  )
| All Importance: Essential VeryLongTerm                         (see EDDDa6_  )

| Workflow NextStep     : Implement                              (see EDDDa6_  )


ChangeLog:

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by

Modified  by Laurence Loewe   on 2014-08-04 version Va0Ra3Ca0 "Moved to new EDD format + worked through more symbols"


.. TODO::  

    *   Fix the Comments on usability:
        "DO NOT USE" correspondingly marked Code or concepts
        for Implementations that require high quality and long-term stability.

    *   Review 
    *   Grade Semantic Stability of all Symbols.

    *   add links for each Symbol to its own EDDD page 
    *   auto-construct one day?
    *   Clean up  Unicode Symbols &  ANTLR sections, once code is implemented...




Introduction 
################################################################################

List and define all EvolvixTextSymbols.

TODO: Maybe move more text from Scope to Introduction...




Annotating the EvolvixTextSymbols List
################################################################################

We base Symbol Names on

 - UniCode 7.0  http://www.unicode.org/charts/PDF/U0000.pdf   or
   http://www.unicode.org/Public/7.0.0/ucd/UnicodeData.txt
 - http://en.wikipedia.org/wiki/ASCII

in addition to Evolvix specific considerations that we keep to a minimum.

They are only added, where they are likely to be useful as part of an ANTLR
error message (which may produce the Symbol Name) and for occasions,
where using a certain symbol would go against fundamental Evolvix conventions
(eg. "." is connected to ItemNames and "!" to Infos, not the other way round).


BEST Names for EvolvixTextSymbols that enable Punctuation Sequences
================================================================================

BEST Names and Synonyms are defined for these Symbols because of their 
importance. 

Aliases 
In C/C++ different items in an enumeration can all
point to the same number. In Protocol Buffers such aliases are also allowed
when turning on the "option allow_alias", which is false by default:
enum ExampleAlias { option allow_alias = true;  A = 0; B = 1;  B2 = 1; }
https://developers.google.com/protocol-buffers/docs/proto#enum

Because of the Aliases, we do not need to define different EnumTypes
(unless there is a need for defining BEST names on that too...). This simplifies
something like:

    enum Char  { }              enum Punct { } or 
    enum TextByte { }   or      enum PunctSymbol { }    
    enum EvolvixTextSymbol  { } enum Evolvix_Punctuation_Symbol { } or    
    enum EvolvixTextSymbol_Semantics_UnicodeName {} or  ...
    enum Evolvix_Punctuation_Symbol_Semantics_UnicodeName {} or  ...
    
each with separate lists, down to a single enum list like

    enum EvolvixTextByte { BriefU12 = 12; SpeakingU12 = 12; ...   }
    typedef EvolvixTextByte  Char ; // or to other types as needed.
    
with different names in it that all point to the same numbers. 
Essentially the same structure can then be used in ProtocolBuffers and 
elsewhere in Evolvix.


UnicodeSymbol vs EvolvixTextSymbol vs EvolvixTextByte
================================================================================


Here are some important distinctions to make:

    UnicodeSymbol_UTF8  = UTF-8 encoded Unicode Code Point, can be >1 byte long
    UnicodeSymbol       = unsigned integer Unicode Code Point of sufficient length (8-32bit?)
    EvolvixTextSymbol   = same as Unicode Symbol, may have Evolvix specific Names
    EvolvixTextByte     = guaranteed to be 1 byte and to be UTF-8
    
    
    
For more details, see `UnicodeSymbol vs EvolvixTextSymbol vs EvolvixTextByte`_ 
(i.e. quote this heading  in EDDDb98_)
    
    
    

Parser Details
################################################################################


Current ANTLR Lexer in Evolvix ==== Only recognize UniCodeSymbols
================================================================================

To simplify constructing the ANTLR parser while we are waiting for the
next generation Evolvix parser (Earley based, can handle ambiguity 
and can produce better error messages), we will 
minimize Lexer responsibilities (simplifies writing parser rules).

The Lexer will only have to recognize the EvolvixTextByte / EvolvixTextSymbol
items defined below and NO additional larger units!
(Main reason: once lexed together it can't be separated again, preventing
forever any processing of reST, CriticMarkup etc.).

See `Parser Rules for Recognizing Quoted Text`_ in EDDDb98_ 
for details on how to quote
or otherwise recognize different types of blocks of Text.





Unicode Symbols in ANTLR3         
================================================================================ 


TODO: Clean up once code is implemented...


Here is the current strategy for using Unicode in Antrl3:

1. try tell antlr the file is UTF8.   => all higher  \u00EF..\uFFFF  
   chars are just "unicode sequence" or 
   "UnicodeSymbol"

2. test if it works.

3. Make sure the file is really UTF-8 (means some special chars at beginning)
   see: http://antlr.1301665.n2.nabble.com/UTF-8-charVocabulary-in-options-in-3-3-td7578297.html

4. If not treat it all as 8 bit and leave the sequences there all non-sliced up.


       * ANTLR Lexer  and           
        
            LexemeNameStartsWithCapital    :   'x'  ;   // or
            UnicodeChar    :   \u00EF..\uFFFF  ;        // parse as is...
        
        
        
Moving Unicode Symbols  into ANTLR
================================================================================ 


TODO: Clean up once code is implemented...


          ANTLR3 accepts Unicode input files with characters in the range \u0000..\uFFFF 
          ( see http://stackoverflow.com/questions/10968431/antlr-charvocabulary-error )::
          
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
    
    
    






Scheme for Enumerating EvolvixTextByte Lexemes
################################################################################

Now that we have established that the ANTLR Lexer should essentially be 
switched off and just name the lexemes, we need the actual Lexeme names
we want to use in Evolvix.

As we might need them anywhere in the Parser too for checking,
we define below these lists:

    * A list that is easy to turn into ANTLR Lexer Rules
      showing the "official" Lexeme names to be used in the Grammar.
    * An enum that can be added anywhere in Evolvix and that maps
      all BEST names and synonyms for each Lexeme (= TextByte) 
      to its Byte code value.
    * The same enum (with aliases shall be added globally to 
      all relevant Protobuff messages as needed to make
      these names ubiquitously available. 
      
      
      
To make copy pasting easy, we will use the following format for the list:

1.  Only 1 enum Type  "enum EvolvixTextByte { } "
    as others are easy to generate using typedef aliases.
    ( eg: typedef EvolvixTextByte  Char ;  ) 
    Which types are generated from EvolvixTextByte is up to local code,
    but EvolvixTextByte shall remain ubiquitously available in Evolvix Namespace:
        Evolvix::EvolvixTextByte 

2.  Show the same sequence of Aliases for each TextSymbol or TextSymbol class.
    Put a comment on top that reminds of the corresponding dialects.
    
    
3.  Prepare List for easy delete/replacement steps to adopt to 
        
        * Protobuff enum syntax (uses semicolon after each item)::
        
                enum EnumAllowingAlias {
                  option allow_alias = true;
                  A = 0; // comment 
                  B = 1; // comment 
                  C = 1; // comment 
                }
        
        
        * C++ enum syntax (uses comma after each item except last)::

                enum EnumAllowingAlias {
                  A = 0, // comment 
                  B = 1, // comment 
                  C = 1  // comment 
                }
        * C   enum syntax (like C++, only comments must be different)::

                enum EnumAllowingAlias {
                  A = 0, /* comment */
                  B = 1, /* comment */
                  C = 1  /* comment */
                }
                
        * We will not deal here now with Enums in Javascript or Evolvix.
          TODO: Later... See many discussion on web, e.g.
          http://stijndewitt.wordpress.com/2014/01/26/enums-in-javascript/
                
        * ANTLR Lexer  and           
        
            LexemeNameStartsWithCapital    :   'x'  ;   // or
            UnicodeChar    :   \u00EF..\uFFFF  ;        // parse as is...
        
        
        

    
    
    
    
    
    
System of Names and Abbreviations 
################################################################################
    
    
The following enums can be / are defined as needed:

    * UTF8byte              // 1 byte, 256 values, integrating ASCII + TextByte
    * EvolvixTextASCII      // 1 byte, 128 values, only ASCII, no Unicode = Text_7bit
    * EvolvixTextByteCode   // 1 byte, 128 values, no ASCII, upper 128bit; no sense alone
    * EvolvixTextByte       // same as UTF8byte = EvolvixTextASCII + EvolvixTextByteCode
    * EvolvixTextSymbol     // is identical with EvolvixTextByte for the first 128 codepoints but diverges then: TextSymbols are always valid UnicodeCodePoints
    * EvolvixTextSymbol_Semantics_UnicodeName // Technical Name          

have items composed using the following 
System of composition (quoting what needs to be replaced, 
removing quotes, 3 Brief names):

    *   Use 1 comment block using the C++/proto/ANTLR3 comment convention //  
    *   Add C comments around that block if needed.
    *   Make all synonyms point to the same integer number  
    *   For the first 128 codepoints of UTF-8, Symbols = Bytes. After that they diverge.


The AsciiAbbreviation is augmented by a prefix for simplifying its construction:

Prefixes for Abbreviations of 7 bit ASCII Symbols 
To construct the BriefNameAbbreviationCore pAsciiAbbr in   
    Brief_pAsciiAbbr_U#   ,
where and pAsciiAbbr is a Symbol Specific abbreviation and 
p is one of the following prefixes   (Expand to fit Unicode Categories too later
e.g. Identifier, Accent, Whitespace and Control Expanded Math, ..... Number 1,2,3,...
     See the long unicode documentation....):

 Brief   SymbolType          Example:
    c  = Control             use as cRS
    w  = Whitespace          use as wSP
    p  = Punctuation         use as pDOT
    bo = BracketOpen         use as boRO , SQ , CU for ROund SQuare CUrly
    bc = BracketClose        use as bc
    d  = Digit               use as d8
    ls = LetterSmall         use as ls_x_U##
    lc = LetterCapital       use as lc_X_U##
    u  = UnicodeByteUTF8     use as u128, u129, ... u255   to enable UTF-8; yes, this u  = UnicodeByteUTF8 
    u  = Byte                use as u128, u129, ... u255   to enable UTF-8; yes, this u  = Byte, as it is identical to UnicodeByteUTF8
    
((((Eventually expand the system above to include:
 Brief    SymbolType                 Example:
    uc  = UnicodeControl             use as ucRS
    uw  = UnicodeWhitespace          use as uwSP
    up  = UnicodePunctuation         use as upDOT
    ubo = UnicodeBracketOpen         use as uboRO , SQ , CU for ROund SQuare CUrly
    ubc = UnicodeBracketClose        use as ubc
    ud  = UnicodeDigit               use as ud8
    uls = UnicodeLetterSmall         use as uls_x_U##   (if it exists)
    ulc = UnicodeLetterCapital       use as ulc_X_U##   (if it exists)
    ul  = UnicodeLetter              use as ul_X_U##    (not small not capital)
To enable the following new ExpressionBasic Types
    UnicodeDigitSequence   (numbers in many languages) 
    UnicodeIdentifier      (identifiers in many languages) 
    UnicodePunctuation     (more math operators etc) 
    UnicodeBracket         (more math type brackets) 
    UnicodeWhitespace      (better control over whitespace) 
    UnicodeControlSymbol   (expand control symbols)
    
))))End Expansion 

    

Template with quotes delineating semantic subunits 
for preparing copy pastable enums
(comments are leading and indented and without empty line,
to make the key code stand out) 
( The comment about DO NOT USE refers to semantic use, not mere transmission):

    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
    //  Semantics       : General_Description_of_Semantics
    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
    //                    different meanings, generally associated with 
    //                    
    //                    General_Description_of_Semantics
    //                    
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments  : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
    //
    //  TokenUnicodeChar: '\u00EF..\uFFFF' ; // parse as is    ...
'BriefEvolvixName'_'AsciiAbbreviation'                              = 123 ; 
'BriefEvolvixName'_'AsciiAbbreviation'_U'UnicodeDecimalCodePoint'   = 123 ;
                   'AsciiAbbreviation'_U'UnicodeDecimalCodePoint'   = 123 ;
Text_'ExplicitName'_'AddB3'           = 123 ;
TextSymbol_'SymbolType'_'SpeakingName'_Brief_'AddB3'     = 123 ;
TextSymbol_'SymbolType'_'TechnicalEvolvixName'_Unicode_'UNICODE_NAME_IN_CAPS'_Brief_'AddB3' = 123 ;

// "Symbol" == valid UTF-8 (is NOT  "Bytes" = 8 bit) = same up to 127; Reflect that in names.
// Above 127, the following aliasing trick can harmonize enum names:
// TextSymbol_Byte128, _Byte129 ... synonyms point to ... 128, 129 ...

 



Template without the quotes for more direct copying
================================================================================ 
    
Generic content to indicate that nothing as been filled out is below.
It provides all the fields for evaluating the stability of a given interpretation
of an ASCII symbol.
While more details may be recorded in the corresponding EDDD, this structure
here provides an overview of everything that brings it together in one
gigantic lookup table on the status of ASCII semantics in Evolvix.

All this is enabled by the following structure:

    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
    //                    
    //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
    //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
    //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
    //                    
    //  Semantics       : General_Description_of_Semantics
    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
    //                    different meanings, generally associated with 
    //                    
    //                    General_Description_of_Semantics
    //                    
    //
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments  : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
    //
BriefEvolvixName _AsciiAbbreviation       = 000 ; 
BriefEvolvixName _AsciiAbbreviation _U000 = 000 ;
                  AsciiAbbreviation _U000 = 000 ;
Text_ ExplicitName _AddB3             = 000 ;
TextSymbol_ SymbolType _ SpeakingName _Brief _AddB3      = 000 ;   
TextSymbol_ SymbolType _ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;

Being super regular about segments (even adding _Brief to the Speaking names)
has its advantages: It is consistent.
p is one of the following prefixes   (Expand to fit Unicode Categories too later
e.g. Identifier, Accent, Whitespace and Control Expanded Math, ..... Number 1,2,3,...
     See the long unicode documentation....):

 Brief   SymbolType          Example:
    c  = Control             use as cRS
    w  = Whitespace          use as wSP
    p  = Punctuation         use as pDOT
    bo = BracketOpen         use as boRO , SQ , CU for ROund SQuare CUrly
    bc = BracketClose        use as bc
    d  = Digit               use as d8
    ls = LetterSmall         use as ls_x_U##
    lc = LetterCapital       use as lc_X_U##
    u  = UnicodeByteUTF8     use as u128, u129, ... u255   to enable UTF-8 
    u  = Byte                use as u128, u129, ... u255   to enable UTF-8 


Examples for Abbreviations
================================================================================ 


    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  NUL             = Null      =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : Control_NotAvailable_NoData_NoCode   
    //                    
    //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
    //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
    //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
    //                    
    //  Semantics       : Denotes "Nothing" (not even "zero"), no code, no data.
    //                    Idea: Generate this, whenever the parser would have
    //                    seen something, but didn't. Problem: This may produce
    //                    many C strings that terminate early... =>
    //                    find different way to communicate Epsiolon...
    //                    Also: Lexers do not need this ability.
    //                    
    //  Maturity        : Edit OK | Semantic OKO | Realism OK   
    //  Status Decision : Testing Undecided         // not InProduction Decided
    //  Status Idea     : IsComplicated IsTricky    // not RealSuccess IsLimited
    //  All Stability   : Experimental         // not Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : DefinePreciseSemantics
    //
    //  Comments  : Careful with C-strings that are terminated by NULL in C: \0
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  TextSymbol_Control_NotAvailable_NoData_NoCode  : '\u0000'; // comment  
    //
Null_cNUL       = 0 ; 
Null_cNUL_U0    = 0 ;
     cNUL_U0    = 0 ;
Text_NotAvailable_cNUL_U0       = 0  ;
TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0      = 0  ;   
TextSymbol_Control_NotAvailable_NoData_NoCode_Unicode_NULL_Brief_cNUL_U0 = 0  ;
 

See below for more... (now we have a full table, not just a few scraps).


Evolvix Punctuation Symbols List
################################################################################


Here are the Evolvix Punctuation Symbols recognized by the Lexer/Parser.
These are ready for copy/pasting/adapting into multiple contexts.


        
        DELETE: once done: 
                Structure of the original list below::
                
                Dec                     Symbol          Description context
                1	001	01	00000001	SOH	&#001;	 	Start of Heading
        


 
ASCII 0-31: Control Symbols
================================================================================



 

    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  NUL             = Null      =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : Control_NotAvailable_NoData_NoCode   
    //                    
    //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
    //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
    //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
    //                    
    //  Semantics       : Denotes "Nothing" (not even "zero"), no code, no data.
    //                    Idea: Generate this, whenever the parser would have
    //                    seen something, but didn't. Problem: This may produce
    //                    many C strings that terminate early... =>
    //                    find different way to communicate Epsiolon...
    //                    Also: Lexers do not need this ability.
    //                    
    //  Maturity        : Edit OK | Semantic OKO | Realism OK   
    //  Status Decision : Testing Undecided         // not InProduction Decided
    //  Status Idea     : IsComplicated IsTricky    // not RealSuccess IsLimited
    //  All Stability   : Experimental         // not Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : DefinePreciseSemantics
    //
    //  Comments  : Careful with C-strings that are terminated by NULL in C: \0
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  TextSymbol_Control_NotAvailable_NoData_NoCode  : '\u0000'; // comment  
    //
Null_cNUL       = 0 ; 
Null_cNUL_U0    = 0 ;
     cNUL_U0    = 0 ;
Text_NotAvailable_cNUL_U0       = 0  ;
TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0      = 0  ;   
TextSymbol_Control_NotAvailable_NoData_NoCode_Unicode_NULL_Brief_cNUL_U0 = 0  ;
 


    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  SOH             = Start of Heading  =  Hex: \u0001  = Dec: \U1
    //  Main Purpose    : Control_Start_TransmissionOf_Heading   
    //                    
    //  LinkTargets     : _`StartHead_cSOH` _`StartHead_cSOH_U1` _`cSOH_U1`       
    //                  : _`Text_StartOfHeading_cSOH_U1` _`TextSymbol_Control_Start_TransmissionOf_Heading_Brief_cSOH_U1`       
    //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
    //                    
    //  Semantics       : Automatically(?) starts a Transmission or  
    //                    ends previous Text or Heading if in a Transmission.
    //                    
    //                    
    //  Maturity        : Edit OK | Semantic OKO | Realism OK   
    //  Status Decision : Testing Undecided         // not InProduction Decided
    //  Status Idea     : IsComplicated IsTricky    // not RealSuccess IsLimited
    //  All Stability   : Experimental         // not Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : DefinePreciseSemantics
    //
    //  Comments  : From Telegraph era; may get reinterpreted in Evolvix.
    //              
    //              
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  TextSymbol_Control_Start_TransmissionOf_Heading  : '\u0001'; // comment  
    //
StartHead_cSOH    = 1 ; 
StartHead_cSOH_U1 = 1 ;
          cSOH_U1 = 1 ;
Text_StartOfHeading_cSOH_U1             = 1 ;
TextSymbol_Control_Start_TransmissionOf_Heading_Brief_cSOH_U1      = 1 ;   
TextSymbol_Control_Start_TransmissionOf_Heading_Unicode_START_OF_HEADING_Brief_cSOH_U1  = 1 ;   




////////////   Continue here -------------------------------------------------------- 


////////////   Paste older first into Newer second 
////////////   revert indent when done.
////////////   Add content from Unstructured file... 



    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  xyz             = Start of Text  =  Hex: \u0002  = Dec: \U2
    //  Main Purpose    : Control_Start_TransmissionOf_Text   
    //                    
    //  LinkTargets     : _`StartText_cSTX` _`StartText_cSTX_U2` _`cSTX_U2`       
    //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
    //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
    //                    
    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
    //                    different meanings, generally associated with 
    //                          Starting Text 
    //                    As that it may automatically end a previous Heading 
    //                    or start a Transmission if none was started yet
    //
    //
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments        : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
    //
StartText_cSTX              = 2 ; 
StartText_cSTX_U2           = 2 ;
          cSTX_U2           = 2 ;
Text_StartText_cSTX_U2      = 2 ;
TextSymbol_Control_Start_TransmissionOf_Text_cSTX_U2      = 2 ;   
TextSymbol_Control_Start_TransmissionOf_Text_Unicode_START_OF_TEXT_Brief_cSTX_U2 = 2 ;



//  Automatically also ends Text and Heading (but not Transmission)
B1: EndText_cETX 
B2: EndText_cETX_U3
B3:         cETX_U3
E:  PunctSymbol_EndText_cETX_U3
S:  Evolvix_Punctuation_Symbol_End_of_Text_cETX_U3
T:  Evolvix_Punctuation_Symbol_End_of_Text_Unicode_END_OF_TEXT_Brief_cETX_U3


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  End of Transmission automatically also ends Heading and Text
//  Is also used as EOF = End of File in Unix.  (=== different from EndOfTransmissionBlock = ETB or FS = FileSeparator)
//  Could also be the End of Transmissions of a WorkUnit...
B1: EndTransmit_cEOT 
B2: EndTransmit_cEOT_U4
B3:             cEOT_U4
E:  PunctSymbol_EndOfTransmission_cEOT_U4
S:  Evolvix_Punctuation_Symbol_EndOfTransmission_cEOT_U4
T:  Evolvix_Punctuation_Symbol_EndOfTransmission_Unicode_END_OF_TRANSMISSION_Brief_cEOT_U4


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  Used at the end of a Message or Question to elicit a response from the receiving end to 
//  see if everything is OK and the previous transmission was received.   Expected Replies:  ACK   or NAK
B1: Enquire_cENQ 
B2: Enquire_cENQ_U5
B3:         cENQ_U5
E:  PunctSymbol_Enquire_cENQ_U5
S:  Evolvix_Punctuation_Symbol_Ask_ForAnswerToPreceedingQuestion_or_IfTransmissionOfDataWasOK_cENQ_U5
T:  Evolvix_Punctuation_Symbol_Ask_ForAnswerToPreceedingQuestion_or_IfTransmissionOfDataWasOK_or_Enquire_Unicode_ENQUIRY_Brief_cENQ_U5


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  ASCII Acknowledgment = Positive Acknowledgment. It pairs with Negative Acknowledgment to give
//     Yes - No    or  Data is OK  - KO    or    Agree - Disagree   ....(could be Keywords)
//  As one of two answers to a previous Enquire_ENQ_U5 Question. Do Not Use For True-False encoding
B1: Yes_cACK 
B2: Yes_cACK_U6
B3:     cACK_U6
E:  PunctSymbol_Yes_OK_Agree_cACK_U6
S:  Evolvix_Punctuation_Symbol_Yes_OK_Agree_Positive_Acknowledgment_cACK_U6
T:  Evolvix_Punctuation_Symbol_Yes_OK_Agree_Positive_Acknowledgment_Unicode_ACKNOWLEDGE_Brief_cACK_U6

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Alert User (Acoustic or other configured Signal for getting a users attention) in  C: \a
B1: Alert_cBEL 
B2: Alert_cBEL_U7
B3:       cBEL_U7
E:  PunctSymbol_AlertUser_cBEL_U7
S:  Evolvix_Punctuation_Symbol_GetUserAttention_BySendingConfiguredAlert_DefaultBell_cBEL_U7
T:  Evolvix_Punctuation_Symbol_GetUserAttention_BySendingConfiguredAlert_DefaultBell_Unicode_BELL_Brief_cBEL_U7

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            




        //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
        //  xyz             = Backspace  =  Hex: \u0008  = Dec: \U8
        //  Main Purpose    : Punctuation_Symbol_DeletePreviousSymbol   
        //                    
        //  LinkTargets     : _`DelPrev_cBS` _`DelPrev_cBS_U8` _`cBS_U8`       
        //                  : _`PunctSymbol_DeletePreviousSymbol_cBS_U8` _`Evolvix_Punctuation_Symbol_DeletePreviousSymbol_cBS_U8`       
        //  All Details     : `EDDDc108`_   `EDDDc108-Backspace`_        
        //                    
        //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
        //                    different meanings, generally associated with 
        //                    
        //                    General_Description_of_Semantics
        //                    
                            //  Experimental:  DelNext, DelPrev
                            //  BackSpace Reinterpretation in Evolvix as equivalent to "CANCEL CHARACTER" U148 (CCH)
                            //  Since BackSpace for combined symbols is not really in use today any more, 
                            //  Do NOT support the deprecated function of "move back to super-impose accents".
                            //  (If ever we really need a true "BackSpace" to interpret some old Char Encodings, then a special
                            //   importer for that encoding shall be used to convert it to UniCode, where it causes no more trouble. )
                            //
                            //  Instead reinterpret BS in Evolvix as "BackwardsDelete" = DeletePreviousSymbol_And_ShiftRestOfLine_ToLeftBy1Char
                            //  This could counter balance with      "ForwardsDelete"  = DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char
                            //  which we could get by reinterpreting "Del" = U127 which is mapped to the same function as BS on VT100 terminals, 
                            //  but the "Del" key on PCs is a ForwardsDelete. 
                            //  Recommended Decision:    Make BS Narrower to DelPrevious === CancelCharacter (U148) (Narrow) (we will not support superimposition...)
                            //  Experimental Decision:   Reinterpret  DEL DelNext in Evolvix (go with PC DelKey vs VT100 terminals...).
                            //     See http://en.wikipedia.org/wiki/Delete_key and  http://en.wikipedia.org/wiki/C0_and_C1_control_codes
                            //  BS in  C: \b 

                                                    Bad Interpretation Deletable
                                                    B2: DelNext_BS_U8
                                                    //  DeleteNextSymbol is what "BackSpace" does today in  C: \b (in contrast to DEL = "DeletePreviousSymbol") 
                                                    //  Do NOT support the deprecated function of "move back to super-impose accents".
                                                    //  Evolvix Semantics of BS is equivalent to Unicode semantics of "CANCEL CHARACTER" U148 (CCH)
                                                    //  Make Keyword:  "DeleteNext" etc
                                                    Synonyms:
                                                    Syn : CCH_U148
        //
        //
        //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
        //  Status Decision : InProduction Testing Undecided Decided
        //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
        //  All Stability   : Testing Recommended Stable  
        //  All Importance  : Essential VeryLongTerm   
        //  Workflow Next   : Implement
        //
        //  Comments        : Any_Comments
        //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
        //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
        //
        //  Evolvix_Punctuation_Symbol_DeletePreviousSymbol_cBS_U8  : '\u0008'; // comment  
        //
    DelPrev_cBS    = 8 ; 
    DelPrev_cBS_U8 = 8 ;
            cBS_U8 = 8 ;
    PunctSymbol_DeletePreviousSymbol_cBS_U8             = 8 ;
    Evolvix_Punctuation_Symbol_DeletePreviousSymbol_cBS_U8      = 8 ;   
    Evolvix_Punctuation_Symbol_DeletePreviousSymbol_And_ShiftRestOfLine_ToLeftBy1Char_Unicode_BACKSPACE_Brief_cBS_U8 = 8 ;
    





//  Horizontal Tab (Move Implied)  in   C: \t  
//  TODO: Decide on default interpretation in output  (= 4 Spaces?)
//        Maybe go to the next column
//        Indent Code vs Shift-Tab = out-dent
B1: TabHoriz_cHT 
B2: TabHoriz_cHT_U9
B3:          cHT_U9
E:  PunctSymbol_TabHoriz_cHT_U9
S:  Evolvix_Punctuation_Symbol_Horizontal_Tab_cHT_U9
T:  Evolvix_Punctuation_Symbol_Horizontal_Tab_Unicode_CHARACTER_TABULATION_Brief_cHT_U9

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : Whitespace creating distance.
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _w AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _w AsciiAbbreviation _U000 = 000 ;
                              w AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Whitespace_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Whitespace_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            





//  New Line = Line Feed in   C: \n   always implies "CR" as well to be consistent between Unix and Windows
B1: NewLine_cLF 
B2: NewLine_cLF_U10
B3:         cLF_U10
E:  PunctSymbol_NewLine_cLF_U10
S:  Evolvix_Punctuation_Symbol_NewLine_cLF_U10
T:  Evolvix_Punctuation_Symbol_NewLine_LineFeed_Unicode_LINE_FEED_LF_Brief_cLF_U10

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : Whitespace creating distance.
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _w AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _w AsciiAbbreviation _U000 = 000 ;
                              w AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Whitespace_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Whitespace_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Vertical Tab (Evolvix: Move implied; Position in Line after VT is at Start) in   C: \v  
//  http://stackoverflow.com/questions/3380538/what-is-a-vertical-tab
//  TODO: Decide how to interpret default VT  (= 3 empty lines?)
//        Maybe go to the next row (same cell?) 
B1: TabVert_cVT 
B2: TabVert_cVT_U11
B3:         cVT_U11
E:  PunctSymbol_TabVert_cVT_U11
S:  Evolvix_Punctuation_Symbol_Vertical_Tab_cVT_U11
T:  Evolvix_Punctuation_Symbol_Vertical_Tab_Unicode_LINE_TABULATION_Brief_cVT_U11

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : Whitespace creating distance.
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _w AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _w AsciiAbbreviation _U000 = 000 ;
                              w AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Whitespace_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Whitespace_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  New Form (could be online or anything, not necessarily next page)  Form Feed in   C: \f  
B1: NewForm_cFF 
B2: NewForm_cFF_U12
B3:         cFF_U12
E:  PunctSymbol_NewForm_cFF_U12
S:  Evolvix_Punctuation_Symbol_NewForm_cFF_U12
T:  Evolvix_Punctuation_Symbol_NewForm_FormFeed_Unicode_FORM_FEED_FF_Brief_cFF_U12


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : Whitespace creating distance.
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _w AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _w AsciiAbbreviation _U000 = 000 ;
                              w AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Whitespace_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Whitespace_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  Goto Start of the *Same* Line  =  Carriage Return *without* NewLine in   C: \r   
//  allows interesting progress-bar semantics. 
B1: GotoStartOfLine_cCR
B2: GotoStartOfLine_cCR_U13
B3:                 cCR_U13
E:  PunctSymbol_GotoStartOfLine_cCR_U13
S:  Evolvix_Punctuation_Symbol_Goto_the_Start_of_the_Same_Line_cCR_U13
T:  Evolvix_Punctuation_Symbol_GotoStartOfSameLine_Unicode_CARRIAGE_RETURN_CR_Brief_cCR_U13


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : Whitespace creating distance.
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _w AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _w AsciiAbbreviation _U000 = 000 ;
                              w AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Whitespace_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Whitespace_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



///////////// Reinterpreting Shift-in and Shift-out in Evolvix   (2014-07-28 LL)
//  Since nobody uses black/red ribbon typewriters anymore, the shift-in/out doesn't make sense any more
//  However, This could be re-interpreted as a context specific push-down automaton that may do
//     - shifting indent in/out (see LL original interpretation even if wrong)
//     - highlighting level in= shift into= down and out = standout= up   == if we want different colors for highlighting...
//     - HeadingLevel: out = outside = up (outline.= heading..), in = inside = normal text  (default start = normal text)
//                     So heading 3 levels above normal = SO SO SO SOH TextHeading SI SI SI STX... ETX
//     - Datastructures (See Files, Records, Fields, ...), can benefit from nesting
//     - XML maybe using DataLinkBoxes... they do nesting too....
//     - etc...
//  This is too exciting to just pass this by; nobody else uses these symbols, and we certainly shouldn't use them 
//  to do a poor unicode substitute. So lets do something creative with them...

//  Shift Out  (away with the blackribbon, so the following text is red)  =  X-On
//  Shift_Out_X_On reinterpreted in Evolvix as "Default Emphasis On" for following Text (see in Evolvix: XYZ!!) 
//  See http://en.wikipedia.org/wiki/Shift_Out_and_Shift_In_characters
//  Rethink SO SI in light of Nested Outlines etc... We only need bullet points and headings to create outlines
B1: EmOn_cSO
B2: EmOn_cSO_U14
B3:      cSO_U14
E:  PunctSymbol_EmphasisOn_cSO_U14
S:  Evolvix_Punctuation_Symbol_Default_Emphasis_On_cSO_U14
T:  Evolvix_Punctuation_Symbol_Default_Highlighting_Start_X_on_ShiftOut_Unicode_SHIFT_OUT_Brief_cSO_U14

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  Shift In  (put back in the blackribbon, away with the red, so the following text is black)  =  X-Off
//  Shift_In_X_Off reinterpreted in Evolvix as "Default Emphasis Off" for following Text (see in Evolvix: XYZ!!)
//  Rethink SO SI in light of Nested Outlines etc... We only need bullet points and headings to create outlines
B1: EmOff_cSI 
B2: EmOff_cSI_U15
B3:       cSI_U15
E:  PunctSymbol_EmphasisOff_cSI_U15
S:  Evolvix_Punctuation_Symbol_Default_Emphasis_Off_cSI_U15
T:  Evolvix_Punctuation_Symbol_Default_Highlighting_End_X_off_ShiftIn_Unicode_SHIFT_OUT_Brief_cSI_U15


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  Experimental Semantics for transmitting raw data in Evolvix:
//  see http://en.wikipedia.org/wiki/Data_Link_Escape#DLE
//  Cause the following 8bit-bytes to be interpreted as raw data, not as control codes or graphic characters etc
//  To Return to normal usage in Evolvix we MUST specify how many bytes will follow.
//  This MUST be done as follows using TWO DLE characters that encapsulate an integer in ascii digits (Max size limited by Quest)
//     DLE239DLErawByteSequence...for239moreBytes ..... at the end of the precise number of bytes repeat:DLE239DLE
//  The encapsulation provided above allows a controllable length specification (See Boxes in Grammars...)
B1: DataLinkEscape_cDLE 
B2: DataLinkEscape_cDLE_U16
B3:                cDLE_U16
E:  PunctSymbol_DataLinkEscape_DLE_U16
S:  Evolvix_Punctuation_Symbol_DataLinkEscape_RawDataBoxSizeMarker_cDLE_U16
T:  Evolvix_Punctuation_Symbol_DataLinkEscape_RawDataBoxSizeMarker_Unicode_DATA_LINK_ESCAPE_Brief_cDLE_U16


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            




//  Recommended: Following the most common interpretation of DC1 as XON
//  DC1 XON  = Resume Transmission = Continue after SoftInterrupt = Continue
B1: Continue_cDC1
B2: Continue_cDC1_XON_U17
B3:          cDC1_XON_U17
E:  PunctSymbol_Continue_After_Pause_cDC1_XON_U17
S:  Evolvix_Punctuation_Symbol_Continue_After_Pause_or_Resume_Transmission_cDC1_XON_U17
T:  Evolvix_Punctuation_Symbol_Continue_After_Pause_or_Resume_Transmission_Unicode_DEVICE_CONTROL_ONE_Brief_cDC1_XON_U17


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Experimental in Evolvix:
//  DC2 Reset and Start from Beginning = Start
B1: Start_cDC2
B2: Start_cDC2_ON_U18
B3:       cDC2_ON_U18
E:  PunctSymbol_Start_FromBeginning_cDC2_ON_U18
S:  Evolvix_Punctuation_Symbol_Reset_and_Start_FromBeginning_cDC2_ON_U18
T:  Evolvix_Punctuation_Symbol_Reset_and_Start_FromBeginning_DEVICE_CONTROL_TWO_Brief_cDC2_ON_U18


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Recommended: Following the most common interpretation of DC3 as XOFF
//  DC3 XOFF = Pause Transmission = SoftInterrupt = Interrupt with a view to continue = Pause
B1: Pause_cDC3
B2: Pause_cDC3_XOFF_U19
B3:       cDC3_XOFF_U19
E:  PunctSymbol_Pause_And_PlanToContinue_DC3_XOFF_U19
S:  Evolvix_Punctuation_Symbol_Pause_Transmission_or_Work_And_PlanToContinue_cDC3_XOFF_U19
T:  Evolvix_Punctuation_Symbol_Pause_Transmission_or_Work_And_PlanToContinue_Unicode_DEVICE_CONTROL_THREE_Brief_cDC3_XOFF_U19


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Experimental in Evolvix:
//  DC4 HardInterrupt = Interrupt Terminally and Report Intermediate Results = Stop
B1: Stop_cDC4
B2: Stop_cDC4_ON_U20
B3:      cDC4_ON_U20
E:  PunctSymbol_HardInterrupt_cDC4_ON_U20
S:  Evolvix_Punctuation_Symbol_Interrupt_Terminally_and_Report_Intermediate_Results_cDC4_ON_U20
T:  Evolvix_Punctuation_Symbol_Interrupt_Terminally_and_Report_Intermediate_Results_DEVICE_CONTROL_FOUR_Brief_cDC4_ON_U20


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  ASCII Negative Acknowledgment pairs with Positive Acknowledgment to give
//     Yes - No    or  Data is OK  - KO    or    Agree - Disagree   ....(could be Keywords)
//  As one of two answers to a previous Enquire_ENQ_U5 Question. Do Not Use For True-False encoding
B1: No_cNAK 
B2: No_cNAK_U21
B3:    cNAK_U21
E:  PunctSymbol_No_KO_Disagree_cNAK_U21
S:  Evolvix_Punctuation_Symbol_No_KO_Disagree_Negative_Acknowledgment_cNAK_U21
T:  Evolvix_Punctuation_Symbol_No_KO_Disagree_Negative_Acknowledgment_Unicode_NEGATIVE_ACKNOWLEDGE_Brief_cNAK_U21


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  SynchronousIdle  Experimental Evolvix Semantics:  I'm Ready to accept New WorkUnits
//  see also: http://en.wikipedia.org/wiki/Synchronous_idle
B1: Idle_cSYN 
B2: Idle_cSYN_U22
B3:      cSYN_U22
E:  PunctSymbol_SynchronousIdle_cSYN_U22
S:  Evolvix_Punctuation_Symbol_SynchronousIdle_And_ReadyTo_Accept_NewWorkUnits_cSYN_U22
T:  Evolvix_Punctuation_Symbol_SynchronousIdle_And_ReadyTo_Accept_NewWorkUnits_Unicode_SYNCHRONOUS_IDLE_Brief_cSYN_U22


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Experimental in Evolvix: End_Transmission_Block   if the end of transmission has no semantic meaning
//  Could be used to indicate that the end of an Expression_Message is not its real end and that the next will have more...
//  see http://en.wikipedia.org/wiki/End_Transmission_Block_character
B1: EndTransmitBlock_cETB 
B2: EndTransmitBlock_cETB_U23
B3:                  cETB_U23
E:  PunctSymbol_End_Transmission_Block_cETB_U23
S:  Evolvix_Punctuation_Symbol_End_Transmission_Block_cETB_U23
T:  Evolvix_Punctuation_Symbol_End_Transmission_Block_Unicode_END_OF_TRANSMISSION_BLOCK_Brief_cETB_U23


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            




//  CAN is used to indicate that the data (or scheduled operation) with which it is associated are in error or are to be disregarded.
B1: Cancel_cCAN 
B2: Cancel_cCAN_U24
B3:        cCAN_U24
E:  PunctSymbol_Cancel_cCAN_U24
S:  Evolvix_Punctuation_Symbol_Cancel_Scheduled_Operation_Data_Is_Wrong_cCAN_U24
T:  Evolvix_Punctuation_Symbol_Cancel_Scheduled_Operation_Data_Is_Wrong_Unicode_CANCEL_Brief_cCAN_U24


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  End of Medium = No more space to store output/a recieved file/ result ...
//  Evolvix Semantics: Put this at the end of a file, if not everything could be written.
//  Medium is unspecified in Evolvix and defined by context:  it could be 
//  EIR file, the Protobuf part of a file, ... the buffer receiving a transmission, ... etc
//  See http://en.wikipedia.org/wiki/End_of_Medium#EM   
B1: ErrNoSpace_cEM
B2: ErrNoSpace_cEM_U25
B3:            cEM_U25
E:  PunctSymbol_Error_No_Space_for_Writing_cEM_U25
S:  Evolvix_Punctuation_Symbol_Error_No_Space_for_Writing_cEM_U25
T:  Evolvix_Punctuation_Symbol_Error_No_Space_for_Writing_Unicode_END_OF_MEDIUM_Brief_cEM_U25


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            




//  DO NOT USE Yet
//  Lots of different uses : see:  http://en.wikipedia.org/wiki/Substitute_character
//  ??? Can we use Substitute for the Evolvix abbreviation substitution semantics??? \__Abb. Replace by Abbreviation __\
//  Maybe this can be inserted into the source code to mark where the Parser did some substitutions?? So it is easier to find?
//  Proposed Experimental Semantics: Insert This BEFORE each Automated Substitution to mark in Evolvix that this is a substitution
B1: Substitute_cSUB 
B2: Substitute_cSUB_U26
B3:            cSUB_U26
E:  PunctSymbol_SubstituteStartsHere_cSUB_U26
S:  Evolvix_Punctuation_Symbol_Substituted_Text_Starts_Here_cSUB_U26
T:  Evolvix_Punctuation_Symbol_Substituted_Text_Starts_Here_Unicode_SUBSTITUTE_Brief_cSUB_U26


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            




//  DoNot Use Yet
//  Escape from Current Context == could mean many things. We ned a good handle on where this is to be used
//  before committing to any specific Semantics.
//   This is easily accessible on most keyboards , so make good use of it in any UI
//   SEE:   http://en.wikipedia.org/wiki/Esc_key
//  BUT see http://en.wikipedia.org/wiki/Escape_character
B1: Escape_cESC 
B2: Escape_cESC_U27
B3:        cESC_U27
E:  PunctSymbol_Escape_cESC_U27
S:  Evolvix_Punctuation_Symbol_Escape_Current_Context_cESC_U27
T:  Evolvix_Punctuation_Symbol_Escape_Current_Context_Or_Operation_Unicode_ESCAPE_Brief_cESC_U27


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//////////////////////// 4 Dimensional Data structuring System: 
//  Dim 1 = Units = Fields, Dim 2 = Rows, Dim 3 = Table2Ds, Dim 4 and up in Files, each with a layout that specifies position in higher dim space....
//  Advantage: easy layouting, as units are easier to separate than in the CSV or TabSV files.
//  However, that will not solve all problems, as HDF5 and Protobuf exist for a reason....
//
//  Do Not Use Yet
//  Can be used as delimiters to mark fields of data structures. If used for hierarchical levels, US is the lowest level (dividing plain-text data items), while RS, GS, and FS are of increasing level to divide groups made up of items of the level beneath it.
//  http://en.wikipedia.org/wiki/Unit_separator#Field_separators
//  These are really nice for many uses; however, it is not clear how to make these work beyond 4 levels 
//  and what their clear semantics should be: Should we try to find general uses for these or 
//  Should we try to reserve these for a datastructure with up to 4 dimensions and make that super efficient...?
//     Given that Excel has Rows, Columns, Workbooks (or Tables) and Files, this could do still more than Excel...?
//  TODO find a nice Syntax and Semantics for this.... to get to a neat tools for organizing tons of data. 
//  Maybe we can even use some of that for our plotting solutions...?
//  Maybe we can have different Formats based on this that are specified in different "Field-Separator-Coding-Conventions"?
//  .... to be seen....
//  

//  File Separator  == File?  many File == any # of dimensions?  
//  Format = collection of Groups? => one of them could details the coding conventions, 
//  lay out and place in higher dimensional space, as needed. TBD in detail.
//  Use: easy serialization of ASCII data or source code over the wire....
B1: FileSep_cFS 
B2: FileSep_cFS_U28
B3:         cFS_U28
E:  PunctSymbol_FileSeparator_cFS_U28
S:  Evolvix_Punctuation_Symbol_FileSeparator_cFS_U28
T:  Evolvix_Punctuation_Symbol_FileSeparator_Unicode_INFORMATION_SEPARATOR_FOUR_Brief_cFS_U28

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            



//  Group Separator  == Table2D?  many tables == 3D?
B1: GroupSep_cGS 
B2: GroupSep_cGS_U29
B3:          cGS_U29
E:  PunctSymbol_GroupSeparator_cGS_U29
S:  Evolvix_Punctuation_Symbol_GroupSeparator_or_Table2D_cGS_U29
T:  Evolvix_Punctuation_Symbol_GroupSeparator_or_Table2D_Unicode_INFORMATION_SEPARATOR_THREE_Brief_cGS_U29


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  Record Separator  == Row?  many rows == 2D?
B1: RecordSep_cRS 
B2: RecordSep_cRS_U30
B3:           cRS_U30
E:  PunctSymbol_RecordSeparator_cRS_U30
S:  Evolvix_Punctuation_Symbol_RecordSeparator_or_Row_cRS_U30
T:  Evolvix_Punctuation_Symbol_RecordSeparator_or_Row_Unicode_INFORMATION_SEPARATOR_TWO_Brief_cRS_U30


                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


//  Unit Separator  == Field?  many fields == 1D?
B1: UnitSep_cUS 
B2: UnitSep_cUS_U31
B3:      US_cU31
E:  PunctSymbol_UnitSeparator_cUS_U31
S:  Evolvix_Punctuation_Symbol_UnitSeparator_or_Field_cUS_U31
T:  Evolvix_Punctuation_Symbol_UnitSeparator_or_Field_Unicode_INFORMATION_SEPARATOR_ONE_Brief_cUS_U31

 
                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments        : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _c AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _c AsciiAbbreviation _U000 = 000 ;
                              c AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Control_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Control_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            


ASCII 32-47: First Punctuation Section
================================================================================


Prefixes for Abbreviations of 7 bit ASCII Symbols 
To construct the BriefNameAbbreviationCore 
(PAA in    BriefName_PAA_U#  , where P is the Prefix and AA the AsciiAbbrev.)

 Brief   SymbolType          Example:
    c  = Control             use as cRS
    w  = Whitespace          use as wSP
    p  = Punctuation         use as pDOT
    bo = BracketOpen         use as boRO , SQ , CU for ROund SQuare CUrly
    bc = BracketClose        use as bc
    d  = Digit               use as d8
    ls = LetterSmall         use as ls_x_U##
    lc = LetterCapital       use as lc_X_U##
    u  = UnicodeByteUTF8     use as u128, u129, ... u255   to enable UTF-8 
    u  = Byte                use as u128, u129, ... u255   to enable UTF-8 




//  Space has various interpretations; mostly it breaks PunctuationSequences,
//  But then not always, and other symbols can break punctuation sequences too.
//  ==> Decision: Space is Space and there will be no semantics in its names.
//                same for other non-control characters with obvious meaning:
//                A...Z, a...z, 0...9, 

//               =  Space
//  Main Purpose =  Break Punctuation Sequences, Formatting   
B1: Space_pSP 
B2: Space_pSP_U32
B3:       pSP_U32
E:  PunctSymbol_Space_pSP_U32
S:  Evolvix_Punctuation_Symbol_Space_pSP_U32
T:  Evolvix_Punctuation_Symbol_Space_Unicode_SPACE_Brief_pSP_U32

                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //                    
                //  LinkTargets     : _`ReplaceB1_Null_cNUL` _`ReplaceB2_Null_cNUL_U0` _`ReplaceB3_cNUL_U0`       
                //                  : _`ReplaceExplicit_Text_NotAvailable_cNUL_U0` _`ReplaceSpeaking_TextSymbol_Control_NotAvailable_NoData_NoCode_Brief_cNUL_U0`       
                //  All Details     : `EDDDc100`_   `EDDDc100-NameOfCharacter`_        
                //                    
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //  Semantics       : Whitespace creating distance.                  
                //                    General_Description_of_Semantics
                //                    
                //
                //
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _w AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _w AsciiAbbreviation _U000 = 000 ;
                              w AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_Whitespace_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_Whitespace_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;


//  !             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   

33	041	21	00100001	!	&#33;	 	Exclamation mark
    PunctSymbol_ExclamationMark_InfoOrComment_U33           !
B1: ExclaMark_pEXM 
B2: ExclaMark_pEXM_U33
B3:           pEXM_U33
E:  PunctSymbol_ExclamationMark_Info_pEXM_U33
S:  Evolvix_Punctuation_Symbol_ExclamationMark_Info_pEXM_U33
T:  Evolvix_Punctuation_Symbol_ExclamationMark_Info_Unicode_EXCLAMATION_MARK_Brief_pEXM_U33
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  "             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   

34	042	22	00100010	"	&#34;	&quot;	Double quotes (or speech marks)
    PunctSymbol_QuoteDouble_TextStartEndMark_U34           "
B1: QuoteD_pDQU 
B2: Null_NUL_U34
B3:      NUL_U0
E:  PunctSymbol_QuoteDouble_Text_ Append_B3
S:  Evolvix_Punctuation_Symbol_QuoteDouble_TextStartOrEnd_ Append_B3
T:  Evolvix_Punctuation_Symbol_QuoteDouble_TextStartOrEnd_Unicode_ QUOTATION MARK _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  #             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
35	043	23	00100011	#	&#35;	 	Number
    PunctSymbol_Hash_LinkReference_U35           #
B1: Hash_pHSH 
B2: Null_NUL_U35
B3:      NUL_U0
E:  PunctSymbol_Hash_Link_ Append_B3
S:  Evolvix_Punctuation_Symbol_Hash_Link_ Append_B3
T:  Evolvix_Punctuation_Symbol_Hash_LinkReference_Unicode_ NUMBER SIGN _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  $             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
36	044	24	00100100	$	&#36;	 	Dollar
    PunctSymbol_Dollar_TryCostLimit_U36           $
B1: Dollar_pDOL 
B2: Null_NUL_U36
B3:      NUL_U0
E:  PunctSymbol_Dollar_Execution_ Append_B3
S:  Evolvix_Punctuation_Symbol_Dollar_ExecutionTryCostLimit_ Append_B3
T:  Evolvix_Punctuation_Symbol_Dollar_ExecutionTryCostLimit_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  %             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
37	045	25	00100101	%	&#37;	 	Procenttecken
    PunctSymbol_Percent_VirtualMachineMetaInfo_U37   %
B1: Percent_pPRC
B2: Null_NUL_U37
B3:      NUL_U0
E:  PunctSymbol_Percent_TechDetails_ Append_B3
S:  Evolvix_Punctuation_Symbol_Percent_VM_TechnicalDetails_ Append_B3
T:  Evolvix_Punctuation_Symbol_Percent_VM_TechnicalDetails_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  &             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
38	046	26	00100110	&	&#38;	&amp;	Ampersand
    PunctSymbol_AND_Modifier_U38                          &  
B1: And_pAND 
B2: Null_NUL_U38
B3:      NUL_U0
E:  PunctSymbol_AND_Modifier_ Append_B3
S:  Evolvix_Punctuation_Symbol_AND_Modifier_ Append_B3
T:  Evolvix_Punctuation_Symbol_AND_Modifier_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  '             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
39	047	27	00100111	'	&#39;	 	Single quote
    PunctSymbol_QuoteSingle_TextStartEndMark_U39         '
B1: QuoteS_pSQU 
B2: Null_NUL_U39
B3:      NUL_U0
E:  PunctSymbol_QuoteSingle_Text_ Append_B3
S:  Evolvix_Punctuation_Symbol_QuoteSingle_TextStartOrEnd_ Append_B3
T:  Evolvix_Punctuation_Symbol_QuoteSingle_TextStartOrEnd_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                




//  (             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
40	050	28	00101000	(	&#40;	 	Open parenthesis (or open bracket)
    PunctSymbol_BracketRoundOpen_CodeBlockBeginScopeOpen_U40
B1: BrOpenRound_boRO 
B2: Null_NUL_U40
B3:      NUL_U0
E:  PunctSymbol_BracketRoundOpen_ Append_B3
S:  Evolvix_Punctuation_Symbol_BracketRoundOpen_ Append_B3
T:  Evolvix_Punctuation_Symbol_BracketRoundOpen_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

            
                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _bc AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _bc AsciiAbbreviation _U000 = 000 ;
                              bc AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_BracketClose_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_BracketClose_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            
            



//  )             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
41	051	29	00101001	)	&#41;	 	Close parenthesis (or close bracket)
    PunctSymbol_BracketRoundClose_CodeBlockEndScopeOpen_U40
B1: BrClosedRound_bcRO 
B2: Null_NUL_U41
B3:      NUL_U0
E:  PunctSymbol_BracketRoundClose_ Append_B3
S:  Evolvix_Punctuation_Symbol_BracketRoundClose_ Append_B3
T:  Evolvix_Punctuation_Symbol_BracketRoundClose_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

            
                //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                //                    different meanings, generally associated with 
                //                    
                //                    General_Description_of_Semantics
                //                    
                //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                //  Status Decision : InProduction Testing Undecided Decided
                //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                //  All Stability   : Testing Recommended Stable  
                //  All Importance  : Essential VeryLongTerm   
                //  Workflow Next   : Implement
                //
                //  Comments  : Any_Comments
                //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                //
                //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                //
            BriefEvolvixName _bc AsciiAbbreviation       = 000 ; 
            BriefEvolvixName _bc AsciiAbbreviation _U000 = 000 ;
                              bc AsciiAbbreviation _U000 = 000 ;
            Text_ ExplicitName _AddB3             = 000 ;
            TextSymbol_BracketClose_ SpeakingName _Brief _AddB3      = 000 ;   
            TextSymbol_BracketClose_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
            





//  *             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
42	052	2A	00101010	*	&#42;	 	Asterisk
    PunctSymbol_Star_Multiply_Product_Repeat_0orMore_Wildcard_AnyOrder_U42
B1: Star_pMUL
B2: Null_NUL_U42
B3:      NUL_U0
E:  PunctSymbol_Star_Multiply_ Append_B3
S:  Evolvix_Punctuation_Symbol_Star_Multiply_ Append_B3
T:  Evolvix_Punctuation_Symbol_Star_Multiply_Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  +             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
43	053	2B	00101011	+	&#43;	 	Plus
    PunctSymbol_Plus_Addition_Sum_Positive_1orMore_AlternateOptions_Stimulating_ZoomIn_U43
B1: Plus_pPLU
B2: Null_NUL_U43
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  ,             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
44	054	2C	00101100	,	&#44;	 	Comma
    PunctSymbol_Comma_ListElementSeparator_U44
B1: Comma_pCOM 
B2: Null_NUL_U44
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  -             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
45	055	2D	00101101	-	&#45;	 	Hyphen
    PunctSymbol_Hyphen_Minus_Sum_Negative_Inhibiting_ZoomOut_U45
B1: Minus_pMIN
B1: Dash_pMIN   ???
B2: Null_NUL_U45
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

 
    //  .               = Full Stop  =  Hex: \u002E  = Dec: \U46
    //  Main Purpose    : DotNameOfItem_PointingToContent:    
    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
    //                    different meanings, generally associated with 
    //                        .Name or .Item or .Feature
    //                    
    //                    Identify by Name the Content of Features 
    //                    (Variables, Functions, Items, Constructs, ...) 
    //                    
    //                    General meaning: "Name of Something".
    //                    
    //                    A leading dot after whitespace indicates
    //                    that what follows is to be interpreted as an
    //                    Identifier that gives the Name of an Item.
    //                    The operation associated with the dot: 
    //                    Return the Content of the Item named by the Identifier.
    //                    
    //  Maturity        : Edit OK | Semantic OKO | Realism OK   
    //  Status Decision : Testing Undecided         // not InProduction Decided
    //  Status Idea     : IsComplicated IsTricky    // not RealSuccess IsLimited
    //  All Stability   : Experimental         // not Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : 
    //
    //  Comments  : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  TextSymbol_Punctuation_FullStop_or_DotNameOfItem_PointingToContent   :   '.'  ;  
    //
Item_pDOT       = 46 ; 
Item_pDOT_U46   = 46 ; 
     pDOT_U46   = 46 ; 
Text_Dot_or_NameOfItem_pDOT_U46   = 46 ; 
TextSymbol_Punctuation_FullStop_or_DotNameOfItem_PointingToContent_Brief_pDOT_U46   = 46 ; 
TextSymbol_Punctuation_FullStop_or_DotNameOfItem_PointingToContent_Unicode_FULL_STOP_Brief_pDOT_U46    = 46 ; 


        





//  /             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
47	057	2F	00101111	/	&#47;	 	Slash or divide
    PunctSymbol_Slash_Divide_Product_PathElementSeparator_U47
B1: Divide_pDIV 
B2: Null_NUL_U47
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

ASCII 48-57: Digits 
================================================================================


//  0             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
    PunctSymbol_Digit0to9_PositiveInteger_UserIndex__U48to57
48	060	30	00110000	0	&#48;	 	Zero
B1: Zero_d0 
B2: Null_NUL_U48
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3








    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
    //  Semantics       : General_Description_of_Semantics
    //
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments  : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
    //
BriefEvolvixName _d AsciiAbbreviation       = 000 ; 
BriefEvolvixName _d AsciiAbbreviation _U000 = 000 ;
                  d AsciiAbbreviation _U000 = 000 ;
Text_ ExplicitName _AddB3             = 000 ;
TextSymbol_Digit_ SpeakingName _Brief _AddB3      = 000 ;   
TextSymbol_Digit_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;








//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
49	061	31	00110001	1	&#49;	 	One
50	062	32	00110010	2	&#50;	 	Two
51	063	33	00110011	3	&#51;	 	Three
52	064	34	00110100	4	&#52;	 	Four
53	065	35	00110101	5	&#53;	 	Five
54	066	36	00110110	6	&#54;	 	Six
55	067	37	00110111	7	&#55;	 	Seven
56	070	38	00111000	8	&#56;	 	Eight
57	071	39	00111001	9	&#57;	 	Nine
 
 
 
 
 
ASCII 58-64: Early Middle Punctuation Section
================================================================================

//  :             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
58	072	3A	00111010	:	&#58;	 	Colon
    PunctSymbol_Colon_TypeName_U58
    PunctSymbol_Colon_TypeOfThisNameAppliesAlso_U58
B1: Colon_pCOL 
B2: Null_NUL_U58
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  ;             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
59	073	3B	00111011	;	&#59;	 	Semicolon
    PunctSymbol_Semicolon_SeparatorSentenceSection_U59   //;1; Heading ;1; ;2; ...
B1: Semicolon_pSEM 
B2: Null_NUL_U59
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  <             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
60	074	3C	00111100	<	&#60;	&lt;	Less than (or open angled bracket)
    PunctSymbol_LessThan_RelationComparison_U60
B1: LessThan_pLT 
B2: Null_NUL_U60
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  =            =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
61	075	3D	00111101	=	&#61;	 	Equals
    PunctSymbol_Equals_RelationComparisonEquals_U61
B1: Equals_pEQ
B2: Null_NUL_U61
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  >             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
62	076	3E	00111110	>	&#62;	&gt;	Greater than (or close angled bracket)
    PunctSymbol_GreaterThan_RelationComparison_U62
B1: GreaterThan_pGT 
B2: Null_NUL_U62
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  ?             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
63	077	3F	00111111	?	&#63;	 	Question mark
    PunctSymbol_QuestionMark_TestSemanticStateLogic_U63
B1: QuestMark_pQSM
B2: Null_NUL_U63
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  @             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
64	100	40	01000000	@	&#64;	 	At symbol
    PunctSymbol_AtSymbol_ContextInGraphOrSpaceOrTime_U64
B1: At_pAT
B2: Null_NUL_U64
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

ASCII 65-90: Letters: Upper Case
================================================================================


//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   

    PunctSymbol_UpperCase_A_to_Z_KeywordIfLeading_Identifier__U65to90





    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
    //  Semantics       : General_Description_of_Semantics
    //
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments  : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
    //
BriefEvolvixName _lc AsciiAbbreviation       = 000 ; 
BriefEvolvixName _lc AsciiAbbreviation _U000 = 000 ;
                  lc AsciiAbbreviation _U000 = 000 ;
Text_ ExplicitName _AddB3             = 000 ;
TextSymbol_LetterCapital_ SpeakingName _Brief _AddB3      = 000 ;   
TextSymbol_LetterCapital_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;




65	101	41	01000001	A	&#65;	 	Uppercase A
B1: ulA_ulA        maybe do just "ulA"  and lla
B2: Null_NUL_U65
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

66	102	42	01000010	B	&#66;	 	Uppercase B
67	103	43	01000011	C	&#67;	 	Uppercase C
68	104	44	01000100	D	&#68;	 	Uppercase D
69	105	45	01000101	E	&#69;	 	Uppercase E
70	106	46	01000110	F	&#70;	 	Uppercase F
71	107	47	01000111	G	&#71;	 	Uppercase G
72	110	48	01001000	H	&#72;	 	Uppercase H
73	111	49	01001001	I	&#73;	 	Uppercase I
74	112	4A	01001010	J	&#74;	 	Uppercase J
75	113	4B	01001011	K	&#75;	 	Uppercase K
76	114	4C	01001100	L	&#76;	 	Uppercase L
77	115	4D	01001101	M	&#77;	 	Uppercase M
78	116	4E	01001110	N	&#78;	 	Uppercase N
79	117	4F	01001111	O	&#79;	 	Uppercase O
80	120	50	01010000	P	&#80;	 	Uppercase P
81	121	51	01010001	Q	&#81;	 	Uppercase Q
82	122	52	01010010	R	&#82;	 	Uppercase R
83	123	53	01010011	S	&#83;	 	Uppercase S
84	124	54	01010100	T	&#84;	 	Uppercase T
85	125	55	01010101	U	&#85;	 	Uppercase U
86	126	56	01010110	V	&#86;	 	Uppercase V
87	127	57	01010111	W	&#87;	 	Uppercase W
88	130	58	01011000	X	&#88;	 	Uppercase X
89	131	59	01011001	Y	&#89;	 	Uppercase Y
90	132	5A	01011010	Z	&#90;	 	Uppercase Z

ASCII 91-96: Late Middle Punctuation Section
================================================================================
 



///    Subset_Start   Subset_End  Scope is open as in ()

|  Such that


.X selects all data in the .X Subset[ where i,ju, are chosen |such that conditionY is true for each Element in the Subset specified Subset_End]

.X is a Set and Selects a Subset of Elements from in itself [ .. |... ]

Subset  SuchThat

//  [             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
91	133	5B	01011011	[	&#91;	 	Opening bracket
    PunctSymbol_BracketSquareOpen_CodeBlockBeginScopeOpen_U91
B1: BrOpenSquare_boSQ 
B2: Null_NUL_U91
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _bo AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _bo AsciiAbbreviation _U000 = 000 ;
                                  bo AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_BracketOpen_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_BracketOpen_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;


//  \             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
92	134	5C	01011100	\	&#92;	 	Backslash
    PunctSymbol_Backslash_SelectLanguageDialectEncoding_U92
B1: BackSlash_pBSL 
B2: Null_NUL_U92
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  ]             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
93	135	5D	01011101	]	&#93;	 	Closing bracket
    PunctSymbol_BracketSquareClose_CodeBlockEnd_U93
B1: BrCloseSquare_bcSQ
B2: Null_NUL_U93
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _bc AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _bc AsciiAbbreviation _U000 = 000 ;
                                  bc AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_BracketClose_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_BracketClose_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;



//  ^             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
94	136	5E	01011110	^	&#94;	 	Caret - circumflex
    PunctSymbol_Caret_Exponent_Power_U94
B1: Caret_pEXP 
B2: Null_NUL_U94
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ _Caret_ToThePowerOf_SuperSubScriptStarter_Superscript_  _ Append_B3  
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3
                                _Underscore_Tag_Continuation_Subscript_
                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    _Caret_ToPowerOf_SuperSubScriptStarter_Superscript_
                    //                    a^b = a to the power of b
                    //                    
                    //                    a^^b = a superscript b
                    //                    a^_b = a subscript   b
                    //                    a^^b_c = a simultaneous superscript b, subscript c)
                    //                    a^(b^_c) = a toPowerOf b subscript c
                    //                    a^b^c  ( a toPowerOf b ) to Power of c   (else use brackets
                    //                    
                    //                    == a way to keep underscores in names and save exponent...
                    //                    
                    //                    
                    //                    
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  _             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
95	137	5F	01011111	_	&#95;	 	Underscore
    PunctSymbol_Underscore_Tags_U95
B1: Underscore_pUND 
B2: Null_NUL_U95
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol    _Underscore_Tag_Continuation_Subscript_ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

//  `             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
96	140	60	01100000	`	&#96;	 	Grave accent
    PunctSymbol_AccentGrave_ReportBeginEnd_U96
B1: QuoteB_pBQU
B2: Null_NUL_U96
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


 ASCII 97-122: Letters: Lower Case
================================================================================

    
//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   

PunctSymbol_UpperCase_a_to_z_KeywordIfLeading_Identifier__U97to122




    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
    //  Semantics       : General_Description_of_Semantics
    //
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments  : Any_Comments
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //
    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
    //
BriefEvolvixName _ls AsciiAbbreviation       = 000 ; 
BriefEvolvixName _ls AsciiAbbreviation _U000 = 000 ;
                  ls AsciiAbbreviation _U000 = 000 ;
Text_ ExplicitName _AddB3             = 000 ;
TextSymbol_LetterSmall_ SpeakingName _Brief _AddB3      = 000 ;   
TextSymbol_LetterSmall_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;


97	141	61	01100001	a	&#97;	 	Lowercase a
B1: Null_lla
B2: Null_NUL_U97
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

98	142	62	01100010	b	&#98;	 	Lowercase b
99	143	63	01100011	c	&#99;	 	Lowercase c
100	144	64	01100100	d	&#100;	 	Lowercase d
101	145	65	01100101	e	&#101;	 	Lowercase e
102	146	66	01100110	f	&#102;	 	Lowercase f
103	147	67	01100111	g	&#103;	 	Lowercase g
104	150	68	01101000	h	&#104;	 	Lowercase h
105	151	69	01101001	i	&#105;	 	Lowercase i
106	152	6A	01101010	j	&#106;	 	Lowercase j
107	153	6B	01101011	k	&#107;	 	Lowercase k
108	154	6C	01101100	l	&#108;	 	Lowercase l
109	155	6D	01101101	m	&#109;	 	Lowercase m
110	156	6E	01101110	n	&#110;	 	Lowercase n
111	157	6F	01101111	o	&#111;	 	Lowercase o
112	160	70	01110000	p	&#112;	 	Lowercase p
113	161	71	01110001	q	&#113;	 	Lowercase q
114	162	72	01110010	r	&#114;	 	Lowercase r
115	163	73	01110011	s	&#115;	 	Lowercase s
116	164	74	01110100	t	&#116;	 	Lowercase t
117	165	75	01110101	u	&#117;	 	Lowercase u
118	166	76	01110110	v	&#118;	 	Lowercase v
119	167	77	01110111	w	&#119;	 	Lowercase w
120	170	78	01111000	x	&#120;	 	Lowercase x
121	171	79	01111001	y	&#121;	 	Lowercase y
122	172	7A	01111010	z	&#122;	 	Lowercase z


ASCII 123-127: Final Punctuation Section
================================================================================


//  {             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
123	173	7B	01111011	{	&#123;	 	Opening brace
    PunctSymbol_BracketCurlyOpen_CodeBlockBeginScopeClosed_U123
B1: BrOpenCurly_boCU
B2: Null_NUL_U123
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3



                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _bo AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _bo AsciiAbbreviation _U000 = 000 ;
                                  bo AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_BracketOpen_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_BracketOpen_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                



//  |             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
124	174	7C	01111100	|	&#124;	 	Vertical bar
    PunctSymbol_VerticalBar_SelectAllElementsSuchThatConditionHolds_U124
B1: SuchAs_pOR 
B2: Null_NUL_U124
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                


//  }             =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
125	175	7D	01111101	}	&#125;	 	Closing brace
    PunctSymbol_BracketCurlyOpen_CodeBlockBeginScopeClosed_U125
B1: BrCloseCurly_bcCU 
B2: Null_NUL_U125
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _bc AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _bc AsciiAbbreviation _U000 = 000 ;
                                  bc AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_BracketClose_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_BracketClose_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;



//  ~            =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
126	176	7E	01111110	~	&#126;	 	Equivalency sign - tilde
    PunctSymbol_Tilde_UncertaintyApproximationProbabilityProofKnowledge_U126
B1: Approx_pTIL
B2: Null_NUL_U126
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

                
                    //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
                    //  xyz             = NameOfCharacter  =  Hex: \u0000  = Dec: \U0
                    //  Main Purpose    : SemanticsOfCharacter_GeneralConceptArea   
                    //  Semantics       : As Part of a Punctuation Sequence this Symbol can take
                    //                    different meanings, generally associated with 
                    //                    
                    //                    General_Description_of_Semantics
                    //                    
                    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
                    //  Status Decision : InProduction Testing Undecided Decided
                    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
                    //  All Stability   : Testing Recommended Stable  
                    //  All Importance  : Essential VeryLongTerm   
                    //  Workflow Next   : Implement
                    //
                    //  Comments  : Any_Comments
                    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
                    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
                    //
                    //  _____ANTLR3_TokenName_StartsWithCapital_Speaking_ForErrMsg  : '\u0000'; // comment  
                    //
                BriefEvolvixName _p AsciiAbbreviation       = 000 ; 
                BriefEvolvixName _p AsciiAbbreviation _U000 = 000 ;
                                  p AsciiAbbreviation _U000 = 000 ;
                Text_ ExplicitName _AddB3             = 000 ;
                TextSymbol_Punctuation_ SpeakingName _Brief _AddB3      = 000 ;   
                TextSymbol_Punctuation_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief _AddB3 = 000 ;
                
                
                

        //  **** DO NOT USE SEMANTICS (STILL UNSTABLE) *** USE TRANSMISSION ONLY ***
        //  xyz             = Delete  =  Hex: \u007F  = Dec: \U127
        //  Main Purpose    : DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char   
        //  Semantics       : Experimental Decision:   Reinterpret  DEL DelNext in Evolvix (go with PC DelKey vs VT100 terminals...). 
        //                    See http://en.wikipedia.org/wiki/Delete_key and  http://en.wikipedia.org/wiki/C0_and_C1_control_codes
        //                    General_Description_of_Semantics
        //                    
        //                    Experimental Semantics: See  DelPrev_BS_U8  for details.
        //                    
        //                    
        //                    
        //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
        //  Status Decision : InProduction Testing Undecided Decided
        //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
        //  All Stability   : Testing Recommended Stable  
        //  All Importance  : Essential VeryLongTerm   
        //  Workflow Next   : Implement
        //
        //  Comments        : Any_Comments
        //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
        //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
        //
        //  Evolvix_Punctuation_Symbol_DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char_cDEL_U127  : '\u007F'; // comment  
        //
    DelNext_cDEL      = 127 ; 
    DelNext_cDEL_U127 = 127 ;
            cDEL_U127 = 127 ;
    PunctSymbol_DeleteNextSymbol_cDEL_U127             = 127 ;
    Evolvix_Punctuation_Symbol_DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char_cDEL_U127      = 127 ;   
    Evolvix_Punctuation_Symbol_DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char_Unicode_DELETE_Brief_cDEL_U127 = 127 ;
            


 
//               =  NameOfCharacter
//  Main Purpose =  SemanticsOfCharacter_GeneralConceptArea   
UTF-8 parsing?? How?? in ANTLR??   maybe only allowed in Strings??  """ """? or such?



// "Symbol" == valid UTF-8 (is NOT  "Bytes" = 8 bit) = same up to 127; Reflect that in names.
// Above 127, the following aliasing trick can harmonize enum names:
// TextSymbol_Byte128, _Byte129 ... synonyms point to ... 128, 129 ...



    //  TokenUnicodeChar: '\u00EF..\uFFFF' ; // parse as is    ...








///////////////////////////
//  Share among       all Unicode that are illegal as singly byte:
    //  \U128           = NameOfCharacter  =  Hex: \u----  = Dec: \U128
    //  Main Purpose    : Map the upper 128 bits of a byte to a valid Unicode UTF-8 Fragment.   
    //  Semantics       : No semantics other than "I am a Unicode Fragment"; 
    //                    Requires UTF8 sequence to say what difference this fragment makes. 
    //
    //  Maturity        : Edit OKO | Semantic OKO | Realism OKO   
    //  Status Decision : InProduction Testing Undecided Decided
    //  Status Idea     : RealSuccess IsLimited IsComplicated IsTricky
    //  All Stability   : Testing Recommended Stable  
    //  All Importance  : Essential VeryLongTerm   
    //  Workflow Next   : Implement
    //
    //  Comments        : This merely transmits TextBytes. 
    //                    Interpretation must happen in context.
    //                    Layout below first follows the classical standard above; then adapts.
    //  Layout of | Token Brief_AsciiAbbr  Brief_AsciiAbbr_U#  AsciiAbbr_U#  
    //  BEST Names|       Explicit         Speaking_ForErrMsg  Technical
    //  TextSymbol_Byte_Fragment_Unicode_UTF8_Byte_U128  : '\u----';   // this is not Unicode!
    //  TextSymbol_Unicode_Any                           : ' \u00EF..\uFFFF';   
    //  TODO            // If ANTLR gets 8bit chars or not: find a way to allow any bit pattern.  
UTF8_Byte_U128          = 128 ; 
UTF8_Byte_U128          = 128 ;
     Byte_U128          = 128 ;
Text_UTF8_Byte_U128                                 = 128 ; 
TextSymbol_Byte_Fragment_Unicode_UTF8_Byte_U128     = 128 ;  
TextSymbol_Byte_Fragment_Unicode_UTF8_Byte_U128     = 128 ; 
TextSymbol_Byte_U128                                = 128 ;     

                                      Byte_U129     = 129 ;
                                 UTF8_Byte_U129     = 129 ; 
                            Text_UTF8_Byte_U129     = 129 ; 
TextSymbol_Byte_Fragment_Unicode_UTF8_Byte_U129     = 129 ; 
TextSymbol_Byte_U129                                = 129 ;     

                                      Byte_U130     = 130 ;
                                 UTF8_Byte_U130     = 130 ; 
                            Text_UTF8_Byte_U130     = 130 ; 
TextSymbol_Byte_Fragment_Unicode_UTF8_Byte_U130     = 130 ; 
TextSymbol_Byte_U130                                = 130 ;     



........   TODO:    Expand to 256 as Byte numebr.... 

// Symbol == valid UTF-8 (vs Bytes = 8 bit = invalid UTF8 ) = same up to 127; 
// Reflect that in names.
// Above 127, the following aliasing trick can harmonize enum names:
// TextSymbol_Byte128, _Byte129 ... synonyms point to ... 128, 129 ...




Open questions on ASCII and UniCode Semantics
################################################################################

Why Develop Keywords and Semantics for Control Characters?
================================================================================ 

We are likely to need these concepts anyway. 
Before we re-invent the wheel go to the wheel shop...

Below we discuss what grew over decades into the ASCII 
and UniCode standard and how it might be
Interpreted in Evolvix.


See also in:
http://en.wikipedia.org/wiki/C0_and_C1_control_codes




Open questions on Control Symbols Semantics in Evolvix
================================================================================ 

- as key words
- within Text (escaped)
- in transmission protocols.
- in Terminal Control Keys (Interactive!) e.g. Ctrl-C = EndOfText.... but also intertupt... think about how to define this... (convention makes no sense: CTRL-Q = XON!!)
-

Interesting concepts / Questions for interactive work with Evolvix:

        //  Move up/down using TabVert TabHoriz????
        //  Is there a way to encode the Pageup PageDown DocumnetBegin DocumentEnd  
        //  PlayStart PlayStop (Video...) 
        //  Cursor up,left down, right...
        //  more or less loud   (some threshold for indicating something interesting??)
        //  more or less bright (some color contrast/threshold setting in visualizations...)
        
        // and can we check if control keys are pressed?
        Tab?
        Shift?
        Ctrl?
        Alt?
        Cmd?
        Esc?  = escape from current context to previous context and keep going to reach Home
        => ESC == the home button on the key board...

Device Control Bad assignment because against XOFF/XON= 
            1 Start
            2 Pause
            3 Continue
            4 Stop
Better Alternative:
    DC1 XON  = Resume Transmission = Continue after SoftInterrupt Continue
    DC2 Reset and Start from Beginning = Start
    DC3 XOFF = Pause Transmission = SoftInterrupt = Interrupt with a view to continue = Pause
    DC4 HardInterrupt = Interrupt Terminally and Report Intermediate Results = Stop


Open questions on Punctuation Symbols Semantics in Evolvix
================================================================================ 


Null_cNUL_U0_
StartHead_cSOH_U1_

List of all Symbols in ASCII that have Open Questions
================================================================================ 

TODO: compile from above...

Almost all Control Symbols... etc...



Punctuation Symbol Keywords for Unicode Control Characters --- TODO in Future
################################################################################

TODO: Develop this later.

Consider make the following Key words, so 
report ( text1 + text2 + SOH + Text3 + Text4 + ETX + ....) 
generates the sequence with the corresponding controls. 
Careful with NULL in C strings...             

The semantics of some of the ASCII or UNICODE controls is quite interesting:

See this list at beginning of UniCode Defs:
 - UniCode 7.0  http://www.unicode.org/charts/PDF/U0000.pdf   or
   http://www.unicode.org/Public/7.0.0/ucd/UnicodeData.txt
 - http://en.wikipedia.org/wiki/ASCII


0000;<control>;Cc;0;BN;;;;;N;NULL;;;;
0001;<control>;Cc;0;BN;;;;;N;START OF HEADING;;;;
0002;<control>;Cc;0;BN;;;;;N;START OF TEXT;;;;
0003;<control>;Cc;0;BN;;;;;N;END OF TEXT;;;;
0004;<control>;Cc;0;BN;;;;;N;END OF TRANSMISSION;;;;
0005;<control>;Cc;0;BN;;;;;N;ENQUIRY;;;;
0006;<control>;Cc;0;BN;;;;;N;ACKNOWLEDGE;;;;
0007;<control>;Cc;0;BN;;;;;N;BELL;;;;
0008;<control>;Cc;0;BN;;;;;N;BACKSPACE;;;;
0009;<control>;Cc;0;S;;;;;N;CHARACTER TABULATION;;;;
000A;<control>;Cc;0;B;;;;;N;LINE FEED (LF);;;;
000B;<control>;Cc;0;S;;;;;N;LINE TABULATION;;;;
000C;<control>;Cc;0;WS;;;;;N;FORM FEED (FF);;;;
000D;<control>;Cc;0;B;;;;;N;CARRIAGE RETURN (CR);;;;
000E;<control>;Cc;0;BN;;;;;N;SHIFT OUT;;;;
000F;<control>;Cc;0;BN;;;;;N;SHIFT IN;;;;
0010;<control>;Cc;0;BN;;;;;N;DATA LINK ESCAPE;;;;
0011;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL ONE;;;;
0012;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL TWO;;;;
0013;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL THREE;;;;
0014;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL FOUR;;;;
0015;<control>;Cc;0;BN;;;;;N;NEGATIVE ACKNOWLEDGE;;;;
0016;<control>;Cc;0;BN;;;;;N;SYNCHRONOUS IDLE;;;;
0017;<control>;Cc;0;BN;;;;;N;END OF TRANSMISSION BLOCK;;;;
0018;<control>;Cc;0;BN;;;;;N;CANCEL;;;;
0019;<control>;Cc;0;BN;;;;;N;END OF MEDIUM;;;;
001A;<control>;Cc;0;BN;;;;;N;SUBSTITUTE;;;;
001B;<control>;Cc;0;BN;;;;;N;ESCAPE;;;;
001C;<control>;Cc;0;B;;;;;N;INFORMATION SEPARATOR FOUR;;;;
001D;<control>;Cc;0;B;;;;;N;INFORMATION SEPARATOR THREE;;;;
001E;<control>;Cc;0;B;;;;;N;INFORMATION SEPARATOR TWO;;;;
001F;<control>;Cc;0;S;;;;;N;INFORMATION SEPARATOR ONE;;;;
0020;SPACE;Zs;0;WS;;;;;N;;;;;
0021;EXCLAMATION MARK;Po;0;ON;;;;;N;;;;;
0022;QUOTATION MARK;Po;0;ON;;;;;N;;;;;
0023;NUMBER SIGN;Po;0;ET;;;;;N;;;;;
0024;DOLLAR SIGN;Sc;0;ET;;;;;N;;;;;
0025;PERCENT SIGN;Po;0;ET;;;;;N;;;;;
0026;AMPERSAND;Po;0;ON;;;;;N;;;;;
0027;APOSTROPHE;Po;0;ON;;;;;N;APOSTROPHE-QUOTE;;;;
0028;LEFT PARENTHESIS;Ps;0;ON;;;;;Y;OPENING PARENTHESIS;;;;
0029;RIGHT PARENTHESIS;Pe;0;ON;;;;;Y;CLOSING PARENTHESIS;;;;
002A;ASTERISK;Po;0;ON;;;;;N;;;;;
002B;PLUS SIGN;Sm;0;ES;;;;;N;;;;;
002C;COMMA;Po;0;CS;;;;;N;;;;;
002D;HYPHEN-MINUS;Pd;0;ES;;;;;N;;;;;
002E;FULL STOP;Po;0;CS;;;;;N;PERIOD;;;;
002F;SOLIDUS;Po;0;CS;;;;;N;SLASH;;;;
0030;DIGIT ZERO;Nd;0;EN;;0;0;0;N;;;;;
0031;DIGIT ONE;Nd;0;EN;;1;1;1;N;;;;;
0032;DIGIT TWO;Nd;0;EN;;2;2;2;N;;;;;
0033;DIGIT THREE;Nd;0;EN;;3;3;3;N;;;;;
0034;DIGIT FOUR;Nd;0;EN;;4;4;4;N;;;;;
0035;DIGIT FIVE;Nd;0;EN;;5;5;5;N;;;;;
0036;DIGIT SIX;Nd;0;EN;;6;6;6;N;;;;;
0037;DIGIT SEVEN;Nd;0;EN;;7;7;7;N;;;;;
0038;DIGIT EIGHT;Nd;0;EN;;8;8;8;N;;;;;
0039;DIGIT NINE;Nd;0;EN;;9;9;9;N;;;;;
003A;COLON;Po;0;CS;;;;;N;;;;;
003B;SEMICOLON;Po;0;ON;;;;;N;;;;;
003C;LESS-THAN SIGN;Sm;0;ON;;;;;Y;;;;;
003D;EQUALS SIGN;Sm;0;ON;;;;;N;;;;;
003E;GREATER-THAN SIGN;Sm;0;ON;;;;;Y;;;;;
003F;QUESTION MARK;Po;0;ON;;;;;N;;;;;
0040;COMMERCIAL AT;Po;0;ON;;;;;N;;;;;

005B;LEFT SQUARE BRACKET;Ps;0;ON;;;;;Y;OPENING SQUARE BRACKET;;;;
005C;REVERSE SOLIDUS;Po;0;ON;;;;;N;BACKSLASH;;;;
005D;RIGHT SQUARE BRACKET;Pe;0;ON;;;;;Y;CLOSING SQUARE BRACKET;;;;
005E;CIRCUMFLEX ACCENT;Sk;0;ON;;;;;N;SPACING CIRCUMFLEX;;;;
005F;LOW LINE;Pc;0;ON;;;;;N;SPACING UNDERSCORE;;;;
0060;GRAVE ACCENT;Sk;0;ON;;;;;N;SPACING GRAVE;;;;

007B;LEFT CURLY BRACKET;Ps;0;ON;;;;;Y;OPENING CURLY BRACKET;;;;
007C;VERTICAL LINE;Sm;0;ON;;;;;N;VERTICAL BAR;;;;
007D;RIGHT CURLY BRACKET;Pe;0;ON;;;;;Y;CLOSING CURLY BRACKET;;;;
007E;TILDE;Sm;0;ON;;;;;N;;;;;
007F;<control>;Cc;0;BN;;;;;N;DELETE;;;;
0080;<control>;Cc;0;BN;;;;;N;;;;;
0081;<control>;Cc;0;BN;;;;;N;;;;;
0082;<control>;Cc;0;BN;;;;;N;BREAK PERMITTED HERE;;;;
0083;<control>;Cc;0;BN;;;;;N;NO BREAK HERE;;;;
0084;<control>;Cc;0;BN;;;;;N;;;;;
0085;<control>;Cc;0;B;;;;;N;NEXT LINE (NEL);;;;
0086;<control>;Cc;0;BN;;;;;N;START OF SELECTED AREA;;;;
0087;<control>;Cc;0;BN;;;;;N;END OF SELECTED AREA;;;;
0088;<control>;Cc;0;BN;;;;;N;CHARACTER TABULATION SET;;;;
0089;<control>;Cc;0;BN;;;;;N;CHARACTER TABULATION WITH JUSTIFICATION;;;;
008A;<control>;Cc;0;BN;;;;;N;LINE TABULATION SET;;;;
008B;<control>;Cc;0;BN;;;;;N;PARTIAL LINE FORWARD;;;;
008C;<control>;Cc;0;BN;;;;;N;PARTIAL LINE BACKWARD;;;;
008D;<control>;Cc;0;BN;;;;;N;REVERSE LINE FEED;;;;
008E;<control>;Cc;0;BN;;;;;N;SINGLE SHIFT TWO;;;;
008F;<control>;Cc;0;BN;;;;;N;SINGLE SHIFT THREE;;;;
0090;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL STRING;;;;
0091;<control>;Cc;0;BN;;;;;N;PRIVATE USE ONE;;;;
0092;<control>;Cc;0;BN;;;;;N;PRIVATE USE TWO;;;;
0093;<control>;Cc;0;BN;;;;;N;SET TRANSMIT STATE;;;;
0094;<control>;Cc;0;BN;;;;;N;CANCEL CHARACTER;;;;
0095;<control>;Cc;0;BN;;;;;N;MESSAGE WAITING;;;;
0096;<control>;Cc;0;BN;;;;;N;START OF GUARDED AREA;;;;
0097;<control>;Cc;0;BN;;;;;N;END OF GUARDED AREA;;;;
0098;<control>;Cc;0;BN;;;;;N;START OF STRING;;;;
0099;<control>;Cc;0;BN;;;;;N;;;;;
009A;<control>;Cc;0;BN;;;;;N;SINGLE CHARACTER INTRODUCER;;;;
009B;<control>;Cc;0;BN;;;;;N;CONTROL SEQUENCE INTRODUCER;;;;
009C;<control>;Cc;0;BN;;;;;N;STRING TERMINATOR;;;;
009D;<control>;Cc;0;BN;;;;;N;OPERATING SYSTEM COMMAND;;;;
009E;<control>;Cc;0;BN;;;;;N;PRIVACY MESSAGE;;;;
009F;<control>;Cc;0;BN;;;;;N;APPLICATION PROGRAM COMMAND;;;;
00A0;NO-BREAK SPACE;Zs;0;CS;<noBreak> 0020;;;;N;NON-BREAKING SPACE;;;;
00A1;INVERTED EXCLAMATION MARK;Po;0;ON;;;;;N;;;;;
00A2;CENT SIGN;Sc;0;ET;;;;;N;;;;;
00A3;POUND SIGN;Sc;0;ET;;;;;N;;;;;
00A4;CURRENCY SIGN;Sc;0;ET;;;;;N;;;;;
00A5;YEN SIGN;Sc;0;ET;;;;;N;;;;;
00A6;BROKEN BAR;So;0;ON;;;;;N;BROKEN VERTICAL BAR;;;;
00A7;SECTION SIGN;Po;0;ON;;;;;N;;;;;
00A8;DIAERESIS;Sk;0;ON;<compat> 0020 0308;;;;N;SPACING DIAERESIS;;;;
00A9;COPYRIGHT SIGN;So;0;ON;;;;;N;;;;;
00AA;FEMININE ORDINAL INDICATOR;Lo;0;L;<super> 0061;;;;N;;;;;
00AB;LEFT-POINTING DOUBLE ANGLE QUOTATION MARK;Pi;0;ON;;;;;Y;LEFT POINTING GUILLEMET;;;;
00AC;NOT SIGN;Sm;0;ON;;;;;N;;;;;
00AD;SOFT HYPHEN;Cf;0;BN;;;;;N;;;;;
00AE;REGISTERED SIGN;So;0;ON;;;;;N;REGISTERED TRADE MARK SIGN;;;;
00AF;MACRON;Sk;0;ON;<compat> 0020 0304;;;;N;SPACING MACRON;;;;
00B0;DEGREE SIGN;So;0;ET;;;;;N;;;;;
00B1;PLUS-MINUS SIGN;Sm;0;ET;;;;;N;PLUS-OR-MINUS SIGN;;;;
00B2;SUPERSCRIPT TWO;No;0;EN;<super> 0032;;2;2;N;SUPERSCRIPT DIGIT TWO;;;;
00B3;SUPERSCRIPT THREE;No;0;EN;<super> 0033;;3;3;N;SUPERSCRIPT DIGIT THREE;;;;
00B4;ACUTE ACCENT;Sk;0;ON;<compat> 0020 0301;;;;N;SPACING ACUTE;;;;
00B5;MICRO SIGN;Ll;0;L;<compat> 03BC;;;;N;;;039C;;039C
00B6;PILCROW SIGN;Po;0;ON;;;;;N;PARAGRAPH SIGN;;;;
00B7;MIDDLE DOT;Po;0;ON;;;;;N;;;;;
00B8;CEDILLA;Sk;0;ON;<compat> 0020 0327;;;;N;SPACING CEDILLA;;;;
00B9;SUPERSCRIPT ONE;No;0;EN;<super> 0031;;1;1;N;SUPERSCRIPT DIGIT ONE;;;;
00BC;VULGAR FRACTION ONE QUARTER;No;0;ON;<fraction> 0031 2044 0034;;;1/4;N;FRACTION ONE QUARTER;;;;
00BD;VULGAR FRACTION ONE HALF;No;0;ON;<fraction> 0031 2044 0032;;;1/2;N;FRACTION ONE HALF;;;;
00BE;VULGAR FRACTION THREE QUARTERS;No;0;ON;<fraction> 0033 2044 0034;;;3/4;N;FRACTION THREE QUARTERS;;;;
00BF;INVERTED QUESTION MARK;Po;0;ON;;;;;N;;;;;






Appendix
################################################################################


Document History
================================================================================

ChangeLog of Older Entries

..  Put latest ChangeEntries on top and use   Created, Modified, Reviewed by

Modified  by Laurence Loewe   on 2014-07-31 version v0r2c5 "Renamed file (c4) and moved out stuff to TextTypes EDDDb98"
Modified  by Laurence Loewe   on 2014-07-29 version v0r2c3 "Unicode lexeme progress..."
Modified  by Laurence Loewe   on 2014-07-28 version v0r2c2 "Working on Names"
Modified  by Laurence Loewe   on 2014-07-27 version v0r2c1 "Working on Names"
Created   by Laurence Loewe   on 2014-07-16 version v0r2c0 "Started Brief Overview"


________________________________________________________________________________


Delete all below when finalizing for review.


Most Documents will have some appendix with more involved Details that
should be kept out of the way. 

Here we use this to store formatting details for fast copy and pasting,
some of them specific to the use of reST in Evolvix.


Use Evolvix Standard Text Headings 
################################################################################

For a unified appearance of Headings in Evolvix Documentation we recommend 
the following order for Symbols to be used for Headings with deepening
sublevel nesting  (see EDDDb32-TextHeadings.rst):

  +---Main Nesting----+  +---Rare Nesting--------+  +--Transition---+
      # = -                  : .                       _


Choose the Nesting of your Heading and copy the corresponding of these lines
for quickly generating the corresponding heading:

################################################################################
================================================================================
--------------------------------------------------------------------------------
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
................................................................................
________________________________________________________________________________

The last one was a transition line.

You MUST use these consistently and cannot skip a level. For Examples see
``Documentation/DesignDocs/_Start_Here/Evolvix_DesignDocs_Quickstart.rst``
and for more background see EDDDb32_, especially if you need more headers.


How to document the Maturity of a Section in an EDD
================================================================================

If a more compact representation is desired, you can use 1-few lines like:

| Maturity: Edit KO | Status HasPotential | Stability Local Experimental | Importance MaybeHigh  

or (other similar lines; feel free to add yours here and commit them as long as you don't take other's peoples lines away)

| Maturity: Edit OKO | Status Testing | Stability Interface Recommended | Importance LongTerm VeryHigh  
| YourLine  could be here....

________________________________________________________________________________

All MaturityLines above select from the COMPLETE list of options given below 
(same as in header of File, only layout is different; keep complete!):


| Maturity: Integrity  : Total KO | Edit KO | Semantic KO | Proof KO | Math KO 
|           Realism KO | Functional KO | Numeric KO | Data KO | Measure KO
| Status Idea Decision : Incoming                  
|   Incoming HasPotential IsDeveloping PrototypeWorks Prototyping Testing
|   InProduction RealSuccess Decided Closed Reopened Undecided Unusable 
|   PrototypeFailed IsLimited IsComplicated Abandoned NotNeeded IsTricky    
|   IsDangerous IsUnreliable IsDeceptive IsWrong IsTrivial IsTooCostly Failed
| Stability  Code Concept Interface : Undefined Local Experimental Testing 
|   Recommended Stable    HasErrors UnderReview Frozen Archive Deprecated
| Importance Code Concept Interface : Undefined Exists Null Instant ShortTerm 
|   MediumTerm LongTerm Essential VeryHigh 30bit..9bit IncomingNew SeaOfIdeas 
| Workflow            : Undefined (all Tags apply, see EDDDa6_ EDDDa4_ for OKO )


// MaybeHigh is not a true Importance; it is a dummy value to indicate that
// this still needs to be set, but that is it probably important...




Documentation Links for reStructuredText (reST)
================================================================================

A list of all DesignDocs is here: `Index/AllAssigned_DesignDoc_Identifiers.rst`_

Official reStructuredText Documentation:

*  See ``Documentation/DesignDocs/_Start_Here/Evolvix_DesignDocs_Quickstart.rst``
   for how to get started writing documentation for Evolvix.
* `Quick Reference <http://docutils.sourceforge.net/docs/user/rst/quickref.html>`_ 
* `reStructuredText Homepage <http://docutils.sourceforge.net/rst.html>`_
* `reStructuredText Specification <http://docutils.sourceforge.net/docs/ref/rst/restructuredtext.html>`_

.. _`reStructuredText Primer`: http://sphinx.pocoo.org/rest.html

Documentation examples: 

* The Template that started this document: http://llvm.org/docs/SphinxQuickstartTemplate.html 
* A really nice Example that showcases what reST can do: http://matplotlib.org/sampledoc/
* Another style guide that may present some useful formats: http://docs.plone.org/about/styleguide.html
    






