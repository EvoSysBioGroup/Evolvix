grammar Evolvix_Language_Definition_ANTLR ;

// TODO:
	
	// 1. Get Line positions etc out of ANTLR; It already works for Lexer Tokens; but we need this for (i) key words, and (ii) parser rules...
	  	// http://stackoverflow.com/questions/8344264/how-to-get-line-number-in-antlr3-tree-parser-init-action		
  		// CommonTree ahead = (CommonTree)input.LT(1);   int line = ahead.getToken().getLine();
  		// int line  = getTreeNodeStream().getTreeAdaptor().getToken( $ b_UserName_UIUN.start ).getLine() ;
				
				//		std::cout  << "    UserName LineNumber = "  << $ old_IDENTIFIER.line  << "   Position = "  <<  $ old_IDENTIFIER->get_charPositionInLine()  << std::endl   ; 
				//   	Both of the following work in C++:  getCharPositionInLine  get_charPositionInLine

// How to get the full content of a parsing rule: works using the @after clause... (but theire can be weird interactions: crashs if this is called by a rule and the rule containing the rule...
// b_ReplaceStatement 	
 	 //  	@ after{  	std::cout  << "   b_ReplaceStatement @after = " << $ text <<  std::endl ; }  // Makes the code crash in the b_Identifier_or_String_or_ReplaceStatement @ after $ text...
 	 //	    @ after{  	std::string a = $ text   ; }  // same as the cout statement above...
//  	:	( K_REPLACE ws* K_BY ws* 


// TODO: 2013-07-16 I deactivated all "Replace by ..." statements. ; There are some unclear issues with parsing these. 
//       Back to the drawing board as to whether "Replace by ..." really is the right way of implementing it, before fighting the battle to do it.... 
//       That will be a separate Jira ticket...

// TODO: 2013-07-17 : Replace the UserName_UIUN and _UNUI etc by using labels as explained in
		 					// { $ d_InfoBlock::DetailsText 		= $ Label_DetailsText.text;    }  
		 					// works without problem, see http://stackoverflow.com/questions/16389578/init-declarator-is-a-non-unique-reference-antlr

 
// TODO: Produce an error message whenever users choose an identifier that is actually a keyword.... (else the parser will complain and it looks like as if out of nowhere...)
 
 
 
 
 
//////////////////////////////////////////////////////////////////////////////////////////
//    
//    
//    
//    Token Info - Passive ANTLRv3r5p2 Listening API    of    antlr3commontoken.hpp        
//    ========================================================================================== 
//    
//    Can be called on any token a rule might provide access to like this, for example:
//    
//        $OneOfMyRules_with_StartAndStopToken.start->get_line()
//        $OneOfMyRules_with_StartAndStopToken.stop->get_line()
//    
//    The following common token API functions can be called for either of them 
//    (Lion thinks as of 2017-11-09; still need to test this, maybe they only work for start;
//    also, the active token-stream manipulation calls are not given here):
//    
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->get_line() ;  
//                            //  Pointer to Fn that gets line number where the token resides
//                            
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->get_charPositionInLine() ;  
//                            //  Pointer to Fn that gets pos number ( offset in line where token exists)
//    
//    StringType      result = $OneOfMyRules_with_StartAndStopToken.start->toString() ; 
//                            // more user friendly type of token variant of getText() below
//                            // Pointer to Fn getting a text representation of this token that 
//                            // can be printed with embedded control codes such as \n is replaced 
//                            // with the printable sequence "\\n". This also yields a string 
//                            // structure that can be used more easily than the pointer to 
//                            // the input stream in certain situations.
//                            //
//                            // Raw API: careful:  
//                            // $OneOfMyRules_with_StartAndStopToken.start->getText() has only a pointer to
//                            // non-escaped text of token (not the friendly pANTLR3_STRING from above! ) 
//    
//    
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->getType() ;  
//                            //  Pointer to Fn that gets the type of the token.
//    
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->get_channel() ;  
//                            //  Pointer to Fn that gets the channel into which the token was placed 
//                            //  allowing parsers to tune in and out of such channels for diverse purposes.
//                            //  channel 99 is by definition "Hidden" and makes its content be ignored. 
//    
//    //  ANTLR_MARKER        //  is an element of the current token input stream 
//                            //  and points to some token index in the range of 0...n-1 
//    
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_tokenIndex() ;  
//                            //  Pointer to Fn that gets the index 0...n-1 of the token in the token input stream.
//                            
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_startIndex() ;  
//                            //  Pointer to Fn that gets the start index of the token as an   
//                            //  index position in the token input stream.
//                            //  TODO: check if this is identical with    get_tokenIndex
//                            
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_stopIndex() ;  
//                            //  Pointer to Fn that gets the stop index for this token as an   
//                            //  index position in the token input stream.
//                            //  TODO: check if this is identical or +1 of get_startIndex () for 1 character tokens. ???
//                            
//                            
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_lineStart() ;  
//                            //  Pointer to Fn that gets the line start for this token as an   
//                            //  index position in the token input stream.
//                            //  TODO: check if this is identical or +1 of get_startIndex () for 1 character tokens. ???
//                            
//                                
//                                
//                                
//                            
//    
//    Risky Token Stream manipulation ANTLRv3r5p2 API Function Calls (sometimes used by ANTLR3). 
//    ========================================================================================== 
//    
//    //      Pointer to a function that 'might' be able to set the text associated
//    //      with a token. Imaginary tokens such as an ANTLR3_CLASSIC_TOKEN may actually
//    //      do this, however many tokens such as ANTLR3_COMMON_TOKEN do not actaully have
//    //      strings associated with them but just point into the current input stream. These
//    //      tokens will implement this function with a function that errors out (probably
//    //      drastically.
//    void    set_tokText( const StringType& text );
//    void	setText(ANTLR_UINT8* text);
//    void	setText(const char* text);
//    
//    //      Pointer to Fn that sets the type of this token
//    void	set_type(ANTLR_UINT32 ttype);
//    
//    //      Pointer to Fn that sets the 'line' number where this token reside
//    void set_line(ANTLR_UINT32 line);
//    
//    //      Pointer to Fn that sets the offset in the line where this token exists
//    void	set_charPositionInLine(ANTLR_INT32 pos);
//    
//    //      Pointer to Fn that sets the channel that this token should belong to
//    void set_channel(ANTLR_UINT32 channel);
//    
//    //      Pointer to Fn that can set the token index of this token in the token input stream.
//    void	set_tokenIndex(ANTLR_MARKER tokenIndex);
//    
//    //      Pointer to Fn that sets the start index in the input stream for this token.
//    void	set_startIndex(ANTLR_MARKER index);
//    
//    //      Pointer to Fn that sets the stop index in the input stream for this token.
//    void	set_stopIndex(ANTLR_MARKER index);
//    
//    //      (Lion-Assumed 2017-11 TODO: Test ):      
//    //      Pointer to Fn that sets the stop index in the input stream for this token.
//    void	set_lineStart( const StreamDataType* lineStart );
//    
//    
//    	
 
 
 
 
 
 
options
{
    language = Cpp  ;	// pp Cpp C	// 2017-07 Lion: Switch to C from Cpp for testing in ANTLRworks 1.4.3, but DONT forget to switch back to CPP before compiling with python developer automation -test (antr commandline does it differently)
    
    backtrack=true;  	// helps resolve ambiguities, especially during protoyping
    memoize=true;		// makes backtrack more efficient at the cost of memory
    
}

tokens
{



// Prefixes:
//   KC_... Keyword Category ...
//   KS_... Keyword Section  ...
//   KI_... Keyword Implicit
//   S_ ... Symbol ...


//    PLUS    			= '+' ;
 //	  MINUS   			= '-' ;
//    MULT    			= '*' ;
//    DIV 				= '/' ;
//    DOT 				= '.'; 

 //   S_Bracket_Round_Open 	= '(' ;
 //   S_Bracket_Round_Close = ')' ;
    
//    SQUARE_BRACKET_OPEN = '[' ;
//    SQUARE_BRACKET_CLOSE = ']' ;
    
//    ROUND_BRACKET_OPEN 	= '(' ;
//    ROUND_BRACKET_CLOSE 	= ')' ;
    
//    GREATER_THAN 		= '>' ;
//    LESS_THAN 		= '<' ;

  //  S_Equal 		= '=' ; 
    
    
    /*
    // Keywords for Categories (KC_...)
	KC_Quest			='Quest' ;
	KC_Model			='Model' ;
	KC_Query			='Query' ;
	KC_Task				='Task' ;
	KC_Part				='Part' ;
	KC_Action			='Action' ;
	KC_Rate				='Rate' ;
	KC_TimeSeries		='TimeSeries' ;
	KC_Simulation		='Simulation';
	
	// Keywords for Sections (KS_...)
	KS_Is		='Is';
	KS_Has		='Has';
	KS_Does		='Does';
	
	KF_Transform	= 'Transform' ;   // TODO check: Currently for Action.Does only; Can I allow this token for eg. Part.Does too? I think yes, but I'm not sure.
	
    // Keywords for Implicit Statements (KI_...)
	KI_Simulate				='Simulate' ;
	KI_Initial				='Initial' ;
	
	Keyword_Amount			='Amount' ;
	Keyword_Flux			='Flux' ;
	
	
	// Other Keywords used throughout Evolvix
 	K_Replace		='Replace' ;
 	K_replace		='replace' ;
 	K_by			='by' ;
 	K_By			='By' ;
 	

 	K_the			='the' ;
 	
 	K_Created		= 'Created' ; 
 	K_created		= 'created' ; 
 	K_Modified		= 'Modified' ; 
 	K_modified		= 'modified' ; 
 	K_Reviewed		= 'Reviewed' ; 
 	K_reviewed		= 'reviewed' ; 
 	K_Version		= 'Version' ; 
 	K_version		= 'version' ; 


 	K_Debug			= 'Debug' ; 
 	K_Parser		= 'Parser' ; 
 	K_Transformer	= 'Transformer' ; 
 	K_Analyzer		= 'Analyzer' ; 
 	K_Verbosity		= 'Verbosity' ; 
 	K_verbosity		= 'verbosity' ; 


 	K_max			= 'max' ; 
 	K_Max			= 'Max' ; 
 	K_Maximum		= 'Maximum' ; 
 	K_maximum		= 'maximum' ; 



 	K_Report		= 'Report' ; 
 	K_report		= 'report' ; 
 	K_To			= 'To' ; 
 	K_to			= 'to' ; 
 	K_Console		= 'Console' ; 
 	K_File			= 'File' ; 
 	K_Local			= 'Local' ; 
 	K_Remote		= 'Remote' ; 
 	K_ErrorLog		= 'ErrorLog' ; 
 	


	KC_Quest			='Quest' ;
 	K_Debug			= 'Debug' ; 
 	K_on			='on' ;
 	K_On			='On' ;
 	K_off			='off' ;
 	K_Off			='Off' ;

 	
 	*/	
 	

}
 
@parser::includes
{

//////
//////
//     Do not put any variable declarations here; that leads to compiler/linker errors!
//////
//////


#include "Evolvix_Headers/Parser.hpp"
#include "Evolvix_Headers/Parser/Evolvix_Language_Definition_ANTLRLexer.hpp"

#define IdentifierLength_DEFINED 10000
#define ANTLR_text_size_minimum_DEFINED 0  // bytecount of actual string + null-byte  as given by  identifier.text->size

#include "Evolvix_Headers/Internal_Rep.hpp"

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = EIR::Protobuf;



namespace EIR_2014	 = Evolvix::Evolvix_Internal_Representation ;
// namespace EIR_2014	= Evolvix::Evolvix_Internal_Representation  ;  // Eventually replace with EIR!


#include <cstdlib>  // atol for debug verbosity   and for exit...
// #include <stdlib.h>     // abort, NULL  exit, EXIT_FAILURE  

}

// Using the following for defining some variables did not seem to work... the generated code looked strange...
// @lexer::namespace{ User }
// @parser::namespace{ User }



@lexer::header {
// Evolvix-lexer file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012,2013,2014,2015,2016,2017

#include <iostream>
#include <string>


#include <Evolvix_Headers/Logger.hpp>
//////////////////////////////////////////////////
//
//  How to do Logging in Evolvix Workers
//
//  Add this on top of any header of Evolvix code using the Logger:
//      #include <Evolvix_Headers/Logger.hpp>
//  Use Logger as:             
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
//             The macro does not evaluate the insertion operators unless
//             the message will actually be recorded, so you do not have to
//             worry about unrecorded messages slowing down the code.




// Do not put any variable declarations above; that leads to compiler/linker errors!
}

@parser::header {
// Evolvix-parser file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012,2013,2014,2015,2016,2017

#include <iostream>
#include <string>


#include <Evolvix_Headers/Logger.hpp>
//////////////////////////////////////////////////
//
//  How to do Logging in Evolvix Workers
//
//  Add this on top of any header of Evolvix code using the Logger:
//      #include <Evolvix_Headers/Logger.hpp>
//  Use Logger as:             
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
//             The macro does not evaluate the insertion operators unless
//             the message will actually be recorded, so you do not have to
//             worry about unrecorded messages slowing down the code.




// Do not put any variable declarations above; that leads to compiler/linker errors!
}

@lexer::traits 
{
	class Evolvix_Language_Definition_ANTLRLexer; 
	class Evolvix_Language_Definition_ANTLRParser; 

	template<class ImplTraits>
	class UserTraits : public antlr3::CustomTraitsBase<ImplTraits>
	{
	public:
	    //for using the token stream which deleted the tokens, once it is reduced to a rule
		//but it leaves the start and stop tokens. So they can be accessed as usual
		static const bool TOKENS_ACCESSED_FROM_OWNING_RULE = true;
	};

	typedef antlr3::Traits< Evolvix_Language_Definition_ANTLRLexer, Evolvix_Language_Definition_ANTLRParser, UserTraits > Evolvix_Language_Definition_ANTLRLexerTraits;
	typedef Evolvix_Language_Definition_ANTLRLexerTraits Evolvix_Language_Definition_ANTLRParserTraits;

	/* If you don't want the override it is like this.
	   class TLexer;
	   class TParser;
	   typedef antlr3::Traits< TLexer, TParser > TLexerTraits;
	   typedef TLexerTraits TParserTraits;
	 */
}


@context {
    private:
        EPB::Quest* myQuest;
        EIR::Interface_Input*  Quest_Input;
        EIR::Interface_Output* Quest_Output;
        
    public:
    
    	// Functions:
    
        int Set_Quest(EPB::Quest* quest);
        
        
        
    	// -----------------------------------
	/// Global variables  (2017-08-17 Lion)
    	// -----------------------------------
	/// 	Module-wide Parser Variables with Names that are more long-term:
    	
    	///	Docu of naming conventions:
    	/// 	eParseVar_	= 1st level Prefix for module-wide  (was '_Global') Evolvix Parser 
    	///			  Variables that are visible across all rules of the ANTLR parser
    	//
    	///     eCalc_		= 2nd level Prefix for everything related to the Evolvix 
    	///			  ArithmeticExpression parser implementing MaximalUnAmbiguity = 
    	///			  MaxiUna Expressions.
    	///     WhiteSpace_	= 2nd level Prefix for any Whitespace symbols (to help steer future syntax)
    	//
    	///     in_ThisFile_	= 3rd level is a Scope Prefix: as parsed in only 1 file or 
    	///			  'in_AllFiles_' of this quest (if existent), or only 'LatestParse'
    	///     in_AllFiles_	= 3rd level: in all files that exist for this quest
    	/// 	LatestParse_	= 3rd level: only applies to the latest parse of the given rule
    	/// 	Transformed_	= 3rd level: only applies to Transformed variants of the 
    	///			  latest parse of the given rule
    	//
	///     Count_of, _is_, FullText, FragText , CountViolations_of CountOccurrence_of,  CountFragments_of   
    	///			  4th level Prefix: LowestLevel Type Info: 
    	///			  is this a count of something or "_is_" (= Bool) or FragText (Fragments) 
    	///			  or FullText (of denoted unit) applied to some scope
    	//
    	///	Topic		= 5th Level is Conceptual Payload of this Name (Topic in freeform)
    	// -----------------------------------



        
 // eCalc		 2017-08-17 	Lion
        // Global or Module-global variables 
        //		were previously marked by "eGlobal_" for handing info back to 
        //		eCalc Evolvix Math ArithmeticExpressions as a whole for further 
        //		processing elsewhere. 
        // Approach: 	make one uniquely entered parser rule for expressions that will populate 
        // 		the global string for the most recent Calc Expression parsed.
        // 		So the latter is always easily accessible. 
        // 		It works like the Verbosity settings used for some time. 
        // 		This is possible, because the ANTLR Parser is NOT parallel.  
        std::string	eParseVar_eCalc_LatestParse_FullText_FromEvolvix;   	// LatestParse_FullText_FromEvolvix: The payload expr text as parsed by this ANTLR parser for Evolvix. Below are some useful status variables for marking clear transition states
        std::string	eParseVar_eCalc_Transformed_FullText_ForMuParser;   	// Transformed_FullText_ForMuParser: Construct payload expr text as you go, is ready for MuParser  (e.g. constructed by THIS ANTLR Parser)
        std::string	eParseVar_eCalc_Transformed_FullText_ForVfGenXML;   	// Transformed_FullText_ForVfGenXML: Construct as you go Translation for VfGen (Vector field generator with xml syntax that maps to LaTeX)  
        std::string	eParseVar_eCalc_Transformed_FullText_ForLLVMintR;   	// Transformed_FullText_ForLLVMintR: Construct as you go Translation for VfGen (Vector field generator with xml syntax that maps to LaTeX)  
        bool		eParseVar_eCalc_LatestParse_is_WaitingForStart  ;	// LatestParse_is_WaitingForStart  : 	True if  WorkingOnProgress = False and WrappedByMove2EIR = True
        bool		eParseVar_eCalc_LatestParse_is_WorkingOnProgress; 	// LatestParse_is_WorkingOnProgress:  	True while WaitingForStart = False and DoneAddingSymbols = False
        bool		eParseVar_eCalc_LatestParse_is_DoneAddingSymbols;  	// LatestParse_is_DoneAddingSymbols:    True while WaitingForStart = False and DoneAddingSymbols = False
        bool		eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR;	// LatestParse_is_WrappedByMove2EIR:    False since WaitingForStart, True after FnCall places Parse into EIR
        long		eParseVar_eCalc_LatestParse_Count_of_ExprErrors ;	// LatestParse_Count_of_ExprErrors : >0 only if any problems exist. Details go into next report string 
        std::string	eParseVar_eCalc_LatestParse_FullText_ErrorReport; 	// LatestParse_FullText_ErrorReport: Accumulate all problem related info here.
        

	// eCalc_ArithmeticExpression - Existence management for ErrorReporting and increasing Backwards Compatibility
	long		eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK  ; // as judged by the ANTLR implementation for now
	long		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK   ; //  ANTLR implementation could not complete the Parse
	
	// eCalc Equation parsing management (cannot track bytes, ==> rather track parsed segments or rules in all expressions) ==> also useful for test case checking...
	long		eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop  ; 	// To provide overview of calc expression complexity by counting top expressions only
	long		eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpressions_ParseTry ; 	// These ArithmeticExpressions_ParseTry counters are cumulative, i.e. they include all successful attempts too. 
	long		eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts  ; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions

	long		eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop  ; 	// To provide overview of calc expression complexity by counting top expressions only
	long		eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpressions_ParseTry ; 	// These ArithmeticExpressions_ParseTry counters are cumulative, i.e. they include all successful attempts too. 
	long		eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts  ; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions

	// eCalc Semantics of Nothing: tracking the missing expressions	
	long		eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK    ; // To help with counting various types of implicit calc expressions related syntax use-cases 
	long		eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation  ; // To help prepare for long-term Evolvix syntax with respect to implicit calc expressions.
	long		eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule   ; // To help with counting various types of implicit calc expressions related errors 
	
	


// Whitespace management (TODO: same for Comments + BEST Names management later below)
	long		eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol  ; // eventually WS may grow to include all invisibles (e.g. other control characters)
	long		eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK    ; // To help with counting various types of whitespace related syntax use-cases 
	long		eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation  ; // To help prepare for long-term Evolvix syntax with respect to whitespace.
	long		eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule   ; // To help with counting various types of whitespace related errors 
	
	// to help tell user where spaces are missing:
	long		eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
	long		eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;

																																								
																																									/*
																																					long	eCalc_ArithmeticExpression_MustHaveOne_Rule_Violation_Counter_AllFilesGlobal ; 	// To help with counting missing calc statements
																																									long	eCalc_ArithmeticExpression_OptionalWasOmitted_is_OK_Counter_AllFilesGlobal ; 		// To help with counting omitted  implicit calc statements 
																																								
																																						
																																					
																																							*/



	/// 	Mid-term names to transition ---- for Module-wide Parser Variables :
        
	

	// The following debug verbosities can change while a parser works on individual files
        long	Debug_Verbosity_Max; 				// max for all executables like parser, transformers, analyzers.  = 1e9 in long int to provide for much flexibility 
        long	Debug_Verbosity_Min; 				// min for all executables like parser, transformers, analyzers.  = 10 or more to reserve digits for special cases
        
        long	Debug_Parser_Verbosity_Current; 	// current verbosity is a state variable for the current Evolvix-wide parser that may change while parsing individual files. // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
        long	Debug_Parser_Verbosity_Max; 		// max for parser verbosity; must stay in general limits above.   = 1e9 in long int to provide for much flexibility 
        long	Debug_Parser_Verbosity_Min; 		// min for parser verbosity; must stay in general limits above 	  = 10 or more to reserve digits for special cases
        long	Debug_Parser_Verbosity_Default; 	// Usually best use 999 as default parser verbosity; // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
        
                 

        // replace in code: 
        
        long	Debug_Parser_Verbosity; 			// verbosity is a current global parser state that is above individual files.
        
        
	        // TODO: the following Debug switches need redesign...
	        // they should maybe all get their own enum of error classification
	        long	Debug_Transformer_Verbosity_Max; 	// max for transformer verbosity; does not allow higher verbosities for any transformer. 
	        long	Debug_Analyzer_Verbosity_Max; 		// max for analyzer verbosity; resets current verbosity. 
	        
	        long	Debug_Transformer_X_Verbosity_Max;  // set specific debug states as needed in individual transformers...	
	        long	Debug_Analyzer_X_Verbosity_Max;  	// ... or analyzers; may not require these variabels here, if Debug states are set directly in the Internal_Rep
	        
        
        // TODO: the following system of switches need to be ordered...
        enum {
        	DebugParser__Lexer_Errors_enum 				= 100 , 
        	DebugParser__Parser_Errors_enum 			= 500 , 
        	DebugParser__DebugStatement_Reporting_enum 		= 900 , 
        	
        	DebugParser__Category_Initialization_enum 		= 1000 , 
        	DebugParser__Category_Initialization_PrintAfter_enum 	= 1800 , 
        	DebugParser__Section_Initialization_enum  		= 2000 ,  
        	DebugParser__Section_Summary_enum		  	= 2500 ,  
        	
        	DebugParser__Field_Initialization_enum  		= 3000 ,  // all f_ rules and i_ rules (implicit...)
        	DebugParser__Field_Summary_enum  			= 3500 ,   
        	DebugParser__EvolvixCalcExpression_Summary_enum  	= 3700 ,   
        	DebugParser__EvolvixCalcExpression_Details_enum  	= 3750 ,   
        	DebugParser__DetailData_Initialization_enum  		= 4000 ,  
        	DebugParser__BasicData_Initialization_enum  		= 5000 ,  
        	
        	DebugParser__BasicData_Level_2_enum  	        	= 6000 ,  
        	DebugParser__BasicData_Level_3_enum  	        	= 7000 ,  
        	DebugParser__BasicData_Level_4_enum  	        	= 8000 ,  


        	DebugParser__Lexer_Initialization_enum  		= 9000 ,  
        	DebugParser__WhitespaceAndComments_Tracking_enum  	= 100000 ,  
        	
        	DebugParser__Highest_enum  = 1000000   			// end

        } ;
        
        
        

        
        
		/// 	Short-term Names for Module-wide Parser Variables :
        
		std::string			    GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive        ;    
		std::string			    GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer        ;    
		std::string			    GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer       ;    


				        
				        // 2017-08-08 Global string for handing back Math Arithmetic expressions as a whole for further processing elsewhere. 
				        // Approach: make  one uniquely entered parser rule for expressions that will populate the global string for the last implicit Calc Expression parsed.
				        // So it is always easily accessible, like the verbosity settings. This is possible, because the parser is NOT parallel.  
				        std::string	Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt;   // Latest_CalcExpr_AsParsedInEvx_Txt: The payload expr text as rceived from Evolvix. Others are Status variables for FSM keeping states safe: 
				        std::string	Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt;   // Latest_CalcExpr_AsBuilt4MuParser_Txt: The payload expr text, as constructed by THIS ANTLR Parser for MuParser  
				        std::string	Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt;   // Latest_CalcExpr_AsBuilt4vfGen_Txt: Construct as you go Translation for vfGen (vector-field Generator... xml syntax...)  
				        bool		Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted; 	// NotYetStarted: True if InProgress = False and Used = True
				        bool		Evolvix_CalcExpression_CurrentlyParsing__InProgress; 		// InProgress  True while NotYetStarted and Completed = False
				        bool		Evolvix_CalcExpression_CurrentlyParsing__Completed;  		// Completed:   True while NotYetStarted = False , Completed = False
				        long		Evolvix_CalcExpression_CurrentlyParsing__ErrorCount  ;  	// ErrorCount: True only if there are any problems:  place msgs in string:
				        std::string	Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages  ; 	// ErrorMesages: accumulate all problem info here.
				        bool		Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR  ;   // UsedByMovingToEIR: = False initially, untill calling it all to place it into EIR
				        
				        
        
        
        
        
        
        
}

@members {

    int Evolvix_Language_Definition_ANTLRParser::Set_Quest(EPB::Quest* quest){
        if ( quest == NULL ){
            return -1;
        }else{
            this->myQuest = quest;
            Quest_Input  = new EIR::Interface_Input (myQuest);
            Quest_Output = new EIR::Interface_Output(myQuest);
            
		 GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive  	= "60"       		;    // 2017 addition
		 GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer  	= "1000"       		;    // 2017 addition
		 GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer  	= "72000"       		;    // 2017 addition

		
		

        
 	// eCalc		 2017-08-17 	Lion
        // Global or Module-global variables 
        //		were previously marked by "eGlobal_" for handing info back to 
        //		eCalc Evolvix Math ArithmeticExpressions as a whole for further 
        //		processing elsewhere. 
        // Approach: 	make one uniquely entered parser rule for expressions that will populate 
        // 		the global string for the most recent Calc Expression parsed.
        // 		So the latter is always easily accessible. 
        // 		It works like the Verbosity settings used for some time. 
        // 		This is possible, because the ANTLR Parser is NOT parallel.  
     	eParseVar_eCalc_LatestParse_FullText_FromEvolvix  = "" ;   	// LatestParse_FullText_FromEvolvix: The payload expr text as parsed by this ANTLR parser for Evolvix. Below are some useful status variables for marking clear transition states
     	eParseVar_eCalc_Transformed_FullText_ForMuParser  = "" ;   	// Transformed_FullText_ForMuParser: Construct payload expr text as you go, is ready for MuParser  (e.g. constructed by THIS ANTLR Parser)
     	eParseVar_eCalc_Transformed_FullText_ForVfGenXML  = "" ;   	// Transformed_FullText_ForVfGenXML: Construct as you go Translation for VfGen (Vector field generator with xml syntax that maps to LaTeX)  
     	eParseVar_eCalc_Transformed_FullText_ForLLVMintR  = "" ;   	// Transformed_FullText_ForLLVMintR: Construct as you go Translation for VfGen (Vector field generator with xml syntax that maps to LaTeX)  
     	eParseVar_eCalc_LatestParse_is_WaitingForStart    = true ;	// LatestParse_is_WaitingForStart  : 	True if  WorkingOnProgress = False and WrappedByMove2EIR = True
     	eParseVar_eCalc_LatestParse_is_WorkingOnProgress  = false; 	// LatestParse_is_WorkingOnProgress:  	True while WaitingForStart = False and DoneAddingSymbols = False
     	eParseVar_eCalc_LatestParse_is_DoneAddingSymbols  = true ;  	// LatestParse_is_DoneAddingSymbols:    True while WaitingForStart = False and DoneAddingSymbols = False
     	eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR  = false ;	// LatestParse_is_WrappedByMove2EIR:    False since WaitingForStart, True after FnCall places Parse into EIR
     	eParseVar_eCalc_LatestParse_Count_of_ExprErrors   = 0;		// LatestParse_Count_of_ExprErrors : >0 only if any problems exist. Details go into next report string 
     	eParseVar_eCalc_LatestParse_FullText_ErrorReport  = "" ; 	// LatestParse_FullText_ErrorReport: Accumulate all problem related info here.
        

	// eCalc_ArithmeticExpression - Existence management for ErrorReporting and increasing Backwards Compatibility
	eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK    = 0; // as judged by the ANTLR implementation for now
	eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK    = 0; //  ANTLR implementation could not complete the Parse
	
	// eCalc Equation parsing management (cannot track bytes, ==> rather track parsed segments or rules in all expressions) ==> also useful for test case checking...
	eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop   = 0; 	// To provide overview of calc expression complexity by counting top expressions only
	eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpressions_ParseTry  = 0; 	// To provide overview of futile attempts to interpret calc expressions
	eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 0; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions

	eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop   = 0; 	// To provide overview of calc expression complexity by counting top expressions only
	eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpressions_ParseTry  = 0; 	// To provide overview of futile attempts to interpret calc expressions
	eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   = 0; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions


	// eCalc Semantics of Nothing: tracking the missing expressions	
	eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK      = 0; // To help with counting various types of implicit calc expressions related syntax use-cases 
	eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation    = 0; // To help prepare for long-term Evolvix syntax with respect to implicit calc expressions.
	eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule     = 0; // To help with counting various types of implicit calc expressions related errors 
		

	// Whitespace management (TODO: same for Comments + BEST Names management later below)
	eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol  = 0; // eventually WS may grow to include all invisibles (e.g. other control characters)
	eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK    = 0; // To help with counting various types of whitespace related syntax use-cases 
	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation  = 0; // To help prepare for long-term Evolvix syntax with respect to whitespace.
	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule   = 0; // To help with counting various types of whitespace related errors 

	
	
	// to help tell user where spaces are missing:
	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   = 0 ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   = 0 ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;
	
	
	
	// Mix below...
	
	
	

        	Debug_Verbosity_Max = 1000000000; 		// max for all executables like parser, transformers, analyzers.   = 1e9 in long int to provide for much flexibility 
        	Debug_Verbosity_Min = 10; 			// min for all executables like parser, transformers, analyzers.  = 10 or more to reserve digits for special cases
        
        	Debug_Parser_Verbosity_Current  = 999; 		// current verbosity is a state variable for the current Evolvix-wide parser that may change while parsing individual files. // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
        	Debug_Parser_Verbosity_Max = 1000000000; 	// max for parser verbosity; must stay in general limits above.   = 1e9 in long int to provide for much flexibility 
        	Debug_Parser_Verbosity_Min = 10; 		// min for parser verbosity; must stay in general limits above    = 10 or more to reserve digits for special cases
        	Debug_Parser_Verbosity_Default = 999; 		// Usually best use 999 as default parser verbosity; // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
	            
	            
	            
	   	            
	            
	   
	
	            
            Debug_Parser_Verbosity = 999;  // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
        	
        	// TODO adjust the following as needed.
        	Debug_Transformer_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        	Debug_Analyzer_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        	Debug_Transformer_X_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        	Debug_Analyzer_X_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        
        
									        
									        
										        // 2017-08-08 Global string for handing back Math Arithmetic expressions as a whole for further processing elsewhere. 
										        // Approach: make  one uniquely entered parser rule for expressions that will populate the global string for the last implicit Calc Expression parsed.
										        // So it is always easily accessible, like the verbosity settings. This is possible, because the parser is NOT parallel.  
										         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt = "" ;   // Latest_CalcExpr_AsParsedInEvx_Txt: The payload expr text as rceived from Evolvix. Others are Status variables for FSM keeping states safe: 
										         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt = "" ;   // Latest_CalcExpr_AsBuilt4MuParser_Txt: The payload expr text, as constructed by THIS ANTLR Parser for MuParser  
										         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt = "" ;   // Latest_CalcExpr_AsBuilt4vfGen_Txt: Construct as you go Translation for vfGen (vector-field Generator... xml syntax...)  
										         Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted = true ; 	// NotYetStarted: True if InProgress = False and Used = True
										         Evolvix_CalcExpression_CurrentlyParsing__InProgress = false ; 		// InProgress  True while NotYetStarted and Completed = False
										         Evolvix_CalcExpression_CurrentlyParsing__Completed = false ;  		// Completed:   True while NotYetStarted = False , Completed = False
										         Evolvix_CalcExpression_CurrentlyParsing__ErrorCount  = 0 ;  		// ErrorCount: True only if there are any problems:  place msgs in string:
										         Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages    = "" ; 		// ErrorMesages: accumulate all problem info here.
										         Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR = false;    // UsedByMovingToEIR: = False initially, untill calling it all to place it into EIR
										         
									         
         
            return 0;
        }
    }
}


////////////////////////////////////////////////////////////////////
//
//   Prefixes for Rules in the Evolvix grammar to help navigate
//
// To order rules in the parser the following prefix system is used:
// c_ = some explicit statement about the Category or higher level.
// s_ = some explicit statement about a Section of a Category.
// f_ = some explicit statement about a Field in a Section of a Category.
// d_ = a rule on details needed to implement a Field in a Section of a Category
// b_ = the most elementary parser rules needed to build any detailed rules for fields.
// i_ = implicit statement of Evolvix, designed to make the language easier.
// All these MUST start with a lower case letter, to comply with ANTLRs rule that 
// all parser rules are lowercase and all lexer rules (and tokens) are uppercase.
//
// LEXER rules prefixes:
// KC_ = Keyword usually defined as special token
// all other lexer rules are few and do not use a special prefix. ALL LEXER RULE NAMES ARE CAPITALIZED. 



///////////////////////////////// High-level grammar Overview of top level statements //////////////////////////////////////////



c_QuestFile   // returns [] 
	scope {
	
		/// Variables defined in the Scope statement of a rule are visible to 
		/// any rule called by this method or rule directly or indirectly.
       	/// There is also a stack of these variables, one slot for each nested
       	/// invocation of this method that is generated by this rule.  
       	/// If you have a method nested within another method then you have
       	/// these variables on the stack.  Referencing
       	/// 	 $parser_rule_name.variable_name    
       	/// always access the topmost variable, i.e. the one that was read last.  
       	/// Currently we do not have a way to access earlier elements on the stack.
       	/// If there is a sequence of elements and you need to access each one, then do this
       	///    ( MyMatchedElement { $MyContextRuleOfMyMatchedElement::MyVariableAsDefinedInScopeOfMyContextRule =  $MyMatchedElement.text ; } )*
       	/// which repatedly assigns the text of MyMatchedElement element to the variable available.
       	/// While this is not very useful in itself, the same trick can send the info to more useful destinations.
       	 
      	std::string Quest_Filename_Current 	; 
      	long 		Quest_Filename_ID		; 
      	
      	// remember the context of the current parsing activity to quote it back to the Interface.
      	long 		Current_Namespace_ID		; 
      	long 		Current_Model_ID		; 
      	long 		Current_Query_ID		; 
      	long 		Current_Task_ID		; 
      	long 		Current_Item_ID		; 
      	
      	
    	}
	@init
	{		
		$c_QuestFile::Quest_Filename_Current = ""; 
		$c_QuestFile::Quest_Filename_ID = 0;
		
		$c_QuestFile::Current_Namespace_ID = 0;
		$c_QuestFile::Current_Model_ID = 0;
		$c_QuestFile::Current_Query_ID = 0;
		$c_QuestFile::Current_Task_ID = 0;
		$c_QuestFile::Current_Item_ID = 0;
		
		
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: QuestFile"    
			;
		}
			 ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
				<< "Log Parser STARTED interpretation of rule: QuestFile"    
				;

		// TODO get namespace ID... etc whenever context is changed...
	}
	: 
		wso
		// b_ReplaceStatement ws* b_Identifier_or_String_or_ReplaceStatement ws*	
		//  {  std::cout  << "   c_QuestFile b_Identifier_or_String_or_ReplaceStatement = "   << $b_Identifier_or_String_or_ReplaceStatement.text << std::endl   ;  }  //  this print... leads to CRASH with ugly seg fault in low level fragment.. 

		// Leftfactor out all whitespace: meaning no rule has to parse whitespace at the begining AND
		//                                each rule at the lowest level consumes all remaining whitespace at the end
		( 	  	c_Quest_Statement  		// ws*  
		 	//	|    	c_Statement_Explicit  	// ws*  
			// 	|  		c_Statement_Implicit  	// ws* 		
			 	|		c_DebugStatement
			// 	| 		( any_Letter_or_Digit_English_Evolvix_Core wsm* )

				
				//  How to print completely parsed statements
				// 	{  std::cout  << "   c_QuestFile c_Statement_Implicit = "   << $c_Statement_Implicit.text << std::endl   ;  }  
				//  this print... leads to CRASH with ugly seg fault in low level fragment.. 
				//  The same result can be achived without a crash by an @after clause in c_Statement_Implicit accessing $text

				)*
		EOF 
		{            	
			if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
				<< "Log Parser EOF ENDED interpretation of rule: QuestFile"    
				;

 			}
 			
				ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
				<< "Log Parser EOF ENDED interpretation of rule: QuestFile"    
				;
 			
 		}
	;












/*

c_Statement_Implicit 		
@after{  	

		if (  Debug_Parser_Verbosity_Current >= static_cast<long>( DebugParser__Category_Initialization_PrintAfter_enum ) ) {
			std::cout  << "    Complete  the parsing of an implicit statement ...    "<<  std::endl ; //  << $ text   // ONLY ONE of these dollar TEXT statements is posible
		}



}
	:		i_Part_Initialize_Amount 
		| 	i_Simulate_Easy_Start
		
	;
	
c_Statement_Explicit 
@after{  	

		if (  Debug_Parser_Verbosity_Current >= static_cast<long>( DebugParser__Category_Initialization_PrintAfter_enum ) ) {
		//   std::cout  << "    Complete   Statement_Explicit   after parsing =    " << $  text   <<  std::endl ;    // If this is called, it leads to crashes... for  Debug Parser Verbosity =  2000
		     std::cout  << "    Completed the parsing of an explicit statement ... " <<     std::endl ;  // << $ text 
		}



}
				// LESSON LEARNED:
				//  How to print completely parsed statements
				// 	{  std::cout  << "   c_QuestFile c_Statement_Implicit = "   << $c_Statement_Implicit.text << std::endl   ;  }  
				//  this print... leads to CRASH with ugly seg fault in low level fragment.. 
				//  The same result can be achived without a crash by an @after clause in c_Statement_Implicit accessing $text

	:	
			c_Action_Statement
	// |		c_Rate_Statement
	|		c_TimeSeries_Statement 
	;

*/
///////////////////////////////// Quest Statement Begin //////////////////////////////////////////


c_Quest_Statement
	scope {
	
		/// Variables defined in the Scope statement of a rule are visible to 
		/// any rule called by this method or rule directly or indirectly.
       	/// There is also a stack of these variables, one slot for each nested
       	/// invocation of this method that is generated by this rule.  
       	/// If you have a method nested within another method then you have
       	/// these variables on the stack.  Referencing
       	/// 	 $parser_rule_name.variable_name    
       	/// always access the topmost variable, i.e. the one that was read last.  
       	/// Currently we do not have a way to access earlier elements on the stack.
       	/// If there is a sequence of elements and you need to access each one, then do this
       	///    ( MyMatchedElement { $MyContextRuleOfMyMatchedElement::MyVariableAsDefinedInScopeOfMyContextRule =  $MyMatchedElement.text ; } )*
       	/// which repatedly assigns the text of MyMatchedElement element to the variable available.
       	/// While this is not very useful in itself, the same trick can send the info to more useful destinations.
       	 
      	std::string UserName; 
      	std::string UserIndex; 
    	}
	@init
	{		
		$c_Quest_Statement::UserName = ""; 
		$c_Quest_Statement::UserIndex = "";
		
		
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Quest_Statement"    
			;
		}

	}
	:
		keyA_Evolvix  					// TODO: add minimal requested Evolvix version info here??
		wso
		keyA_Concept_Quest					 	
		wso 
	
		// LL: There are difficulties with separating UserIndex from numbers... so I will not do UserIndices right now. 
		// (   b_UserIndex ws+  )   	{  std::cout << "    UserIndex = "  <<$b_UserIndex.text  << std::endl; }
	
		//(   b_UserName ws+  )  	// the following works: DEBUG   {  std::cout << "    UserName = "  <<$b_UserName.text  << std::endl; }
		
	/*	
		
		///////////////////////////////////////////////////////////////////////////////////////////////////
		(	// This block of code reads in UserName and UserIndex in any sequence, where both are optional. 
			// The UIUN and UNUI forms are necessary to be able to extract the strings out of both.
			// TODO: In the Code below: Adjust the base class (here      c_Quest_Statement    ) to its rightful identity...
			( b_UserIndex_UIUN ws*  (b_UserName_UIUN ws* )?			// if both are given, then an alternative sequence is allowed too.
				{
					$c_Quest_Statement::UserIndex = $b_UserIndex_UIUN.text; 
					$c_Quest_Statement::UserName = $b_UserName_UIUN.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
								std::cout  << "    UserIndex = "  << $c_Quest_Statement::UserIndex  << "   UserName = "  << $c_Quest_Statement::UserName << std::endl   ;
					}
					//DEBUG
				}
			 )
			 |
			 (  b_UserName_UNUI ws* ( b_UserIndex_UNUI ws* )? 			// if both are given, then an alternative sequence is allowed too.
				{
					$c_Quest_Statement::UserIndex = $b_UserIndex_UNUI.text; 
					$c_Quest_Statement::UserName = $b_UserName_UNUI.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
								std::cout  << "    UserName = "  << $c_Quest_Statement::UserName    << "   UserIndex = "  << $c_Quest_Statement::UserIndex << std::endl   ;
					}
				}
			 )   |   ( )       // Nothing is a valid option too.
		)  	 // End of reading in UserIndex and UserName 
		///////////////////////////////////////////////////////////////////////////////////////////////////
		
		*/
		
		 PUNCT_BRACKET_ROUND_OPENING   wsm
		
			( any_Letter_or_Digit_English_Evolvix_Core wsm )+
			
			
 			{     
			// 	$ c_Quest_Statement::UserIndex = $ b_UserIndex.text; 
			//	$ c_Quest_Statement::UserName = $ b_UserName.text; 
				
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
							std::cout << "    Quest UserIndex = "  << $c_Quest_Statement::UserIndex << "   UserName = "  << $c_Quest_Statement::UserName  << std::endl; 
					}
			} 
		

		//  d_InfoBlock    // the following somehow makes ANTLR C++ crash badly...  {  std::cout << "    InfoBlock = "  <<$d_InfoBlock.text  << std::endl; }
		
		// wso*
    	PUNCT_BRACKET_ROUND_CLOSING
		wsm
	
	;	
	
	
///////////////////////////////// Quest Statement End //////////////////////////////////////////





















	
c_DebugStatement
	:	      keyA_Concept_Debug		
	

			( wsr  
				( (  'Parser' 	|'parser')  	wso  	)? 
				( ( 'verbosity' |'Verbosity') 	wso 	)?
			  s_Debug_Unit_Address 
			  wso 
			 )
	;
	
s_Debug_Unit_Address
	:
	( 	('Help' | 'help') // give info on verbosity types Debug_Verbosity_Max to the highest possible value allowed here (long = 1e9)
			{
			
			

	// The following debug verbosities can change while a parser works on individual files
       
        /*
        	Debug_Verbosity_Max = 1000000000; 		// max for all executables like parser, transformers, analyzers.   = 1e9 in long int to provide for much flexibility 
        	Debug_Verbosity_Min = 10; 			// min for all executables like parser, transformers, analyzers.  = 10 or more to reserve digits for special cases
        
        	Debug_Parser_Verbosity_Current  = 999; 		// current verbosity is a state variable for the current Evolvix-wide parser that may change while parsing individual files. // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
        	Debug_Parser_Verbosity_Max = 1000000000; 	// max for parser verbosity; must stay in general limits above.   = 1e9 in long int to provide for much flexibility 
        	Debug_Parser_Verbosity_Min = 10; 		// min for parser verbosity; must stay in general limits above    = 10 or more to reserve digits for special cases
        	Debug_Parser_Verbosity_Default = 999; 		// Usually best use 999 as default parser verbosity; // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
	            
	     
	       	// TODO adjust the following as needed.
	       	Debug_Transformer_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
	       	Debug_Analyzer_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
	       	Debug_Transformer_X_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
	       	Debug_Analyzer_X_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
	       
				        			
		*/		
			
			
			
			
				std::cout  << ""
			   << "+-----------------------------------------------------------------------------------------------------" << std::endl
		           << "|  Debugging for the Parser is switched     ON     and has current Debug Parser Verbosity Level:   " << Debug_Parser_Verbosity_Current << std::endl
		           << "|  More Verbosity will include details on more individual steps as they are attempted while parsing a file. "  << std::endl  
		           << "|  Verbosity Levels can vary from min  " << Debug_Parser_Verbosity_Min << "   to max  " 
		           		<< Debug_Parser_Verbosity_Max << "   where the UsualDefault is  ==> "  << Debug_Parser_Verbosity_Default << " <=="<< std::endl   
		           << "|  The following types of Debug Messages from the Parser require at least the respective Verbosity given next: "   << std::endl   
		           << "|  " << Debug_Verbosity_Min << " ... Debug_Verbosity_Min "   << std::endl   
		           << "|  " << Debug_Parser_Verbosity_Min << " ... Debug_Parser_Verbosity_Min "   << std::endl   
		           << "|  " << DebugParser__Lexer_Errors_enum << " ... Lexer_Errors "   << std::endl   
		           << "|  " << DebugParser__Parser_Errors_enum << " ... Parser_Errors "   << std::endl   
		           << "|  " << DebugParser__DebugStatement_Reporting_enum << " ... Milestone Reporting "   << std::endl   
		           << "|  " << DebugParser__Category_Initialization_enum << " ... Category_Initialization "   << std::endl   
		           << "|  " << DebugParser__Category_Initialization_PrintAfter_enum << " ... Category_Initialization_PrintAfter "   << std::endl   
		           << "|  " << DebugParser__Section_Initialization_enum << " ... Section_Initialization "   << std::endl   
		           << "|  " << DebugParser__Section_Summary_enum << " ... Section_Summary "   << std::endl   
		           << "|  " << DebugParser__Field_Initialization_enum << " ... Field_Initialization "   << std::endl   
		           << "|  " << DebugParser__Field_Summary_enum << " ... Field_Summary "   << std::endl   
		           << "|  " << DebugParser__EvolvixCalcExpression_Summary_enum << " ... EvolvixCalcExpression_Summary "   << std::endl   
		           << "|  " << DebugParser__EvolvixCalcExpression_Details_enum << " ... EvolvixCalcExpression_Details "   << std::endl   
		           << "|  " << DebugParser__DetailData_Initialization_enum << " ... DetailData_Initialization "   << std::endl   
		           << "|  " << DebugParser__BasicData_Initialization_enum << " ... BasicData_Initialization "   << std::endl   
		           << "|  " << DebugParser__BasicData_Level_2_enum << " ... BasicData_Level_2 "   << std::endl   
		           << "|  " << DebugParser__BasicData_Level_3_enum << " ... BasicData_Level_3 "   << std::endl   
		           << "|  " << DebugParser__BasicData_Level_4_enum << " ... BasicData_Level_4 "   << std::endl   
		           << "|  " << DebugParser__Lexer_Initialization_enum << " ... Lexer_Initialization "   << std::endl   
		           << "|  " << DebugParser__WhitespaceAndComments_Tracking_enum << " ... WhitespaceAndComments_Tracking "   << std::endl   
		           << "|  " << DebugParser__Highest_enum << " ... Highest used in this Parser "   << std::endl   
		           << "|  " << Debug_Parser_Verbosity_Max << " ... Maximal Parser Verbosity anywhere  "   << std::endl   
		           << "|  " << Debug_Verbosity_Max << " ... Maximal Verbosity of any Type in any Context"   << std::endl   
		           << "+---------------- Debug Commands supported for adjusting current arser Verbosity ---------------------" << std::endl   
		           << "|  Debug Parser Verbosity   Help      ::= Produce the above list of supported Verbosity Levels  " << std::endl     
		           << "|  Debug Parser Verbosity   On        ::= Switch to maximal Verbosity from now on :  " << Debug_Parser_Verbosity_Min << std::endl     
		           << "|  Debug Parser Verbosity   Default   ::= Switch to default Verbosity from now on :  " << Debug_Parser_Verbosity_Default << std::endl     
		           << "|  Debug Parser Verbosity   is 4000   ::= Switch to Verbosity 4000 (see above to interpret this example) "  << std::endl      
		           << "|  Debug Parser Verbosity   Off       ::= Switch to minimal Verbosity from now on :  " << Debug_Parser_Verbosity_Max << std::endl   
		           << "+-----------------------------------------------------------------------------------------------------" << std::endl 
		             ;


			}
		)
		|
		( 	( keyA_Choice_ON ) // Turn Debugger on in principle by setting Debug_Verbosity_Max to the highest possible value allowed here (long = 1e9)
			{
				// Debug_Verbosity_Max = 1000000000 ;
				Debug_Parser_Verbosity_Current = Debug_Parser_Verbosity_Max ;
				std::cout  << ""
			   << "+-----------------------------------------------------------------------------------------------------" << std::endl
		           << "|  Parser Debugging is switched     ON     to  MAXIMAL  Verbosity: " << Debug_Parser_Verbosity_Current << " " << std::endl
		           << "|  Add \"Debug help\" to your Quest code to get a list of DebugMessageTypes and their Verbosity Levels for tuning. "  << std::endl  
		           << "|  "  << std::endl  
		           ;
		           
			}
		)
		|
		( 	( keyA_Choice_OFF ) 
			{
				// Debug_Verbosity_Min = 10  ;
				Debug_Parser_Verbosity_Current = Debug_Parser_Verbosity_Min ;
				std::cout  << ""
			   << "|  " << std::endl
		           << "|  Parser Debugging is switched     OFF     to  MINIMAL  Verbosity  " << Debug_Parser_Verbosity_Current << " " << std::endl
		           << "|  Add \"Debug help\" to your Quest code to get a list of DebugMessageTypes and their Verbosity Levels"  << std::endl  
			   << "+-----------------------------------------------------------------------------------------------------" << std::endl
		           <<   std::endl  
		           ;
		           
		           
			}
		)
		|	
		( 	('Default' | 'default') 
			{
				// Debug_Parser_Verbosity_Default = 999 ;
				Debug_Parser_Verbosity_Current = Debug_Parser_Verbosity_Default ;
				std::cout  << ""
			   << "|  " << std::endl
		           << "|  Parser Debugging is switched     BACK to DEFAULT     Verbosity  " << Debug_Parser_Verbosity_Current << " (usually appropriate)" << std::endl
		           << "|  Add \"Debug help\" to your Quest code to get a list of DebugMessageTypes and their Verbosity Levels"  << std::endl  
			   << "+-----------------------------------------------------------------------------------------------------" << std::endl
		           <<   std::endl  
		           ;
		           
		           
			}
		)
		|
		( 	// (K_Verbosity | K_verbosity)  wsr  
			 
			(	
				// (K_max | K_Max | K_Maximum | K_maximum ) w*    ( PUNCT_EQUALS_SIGN  wsr )?  
				'is' wsr verbosityCurrentParser=b_Integer_Unsigned 	wso
				{
					Debug_Parser_Verbosity_Current = std::atol ( ($verbosityCurrentParser.text).c_str() ) ;
					if ( Debug_Parser_Verbosity_Current > Debug_Verbosity_Max ) { Debug_Parser_Verbosity_Current = Debug_Verbosity_Max ; }
					std::cout  << ""
			   << "+-----------------------------------------------------------------------------------------------------" << std::endl
		           << "|  Parser Debugging is now	   LIMITED   to  Current Verbosity " << Debug_Parser_Verbosity_Current << "" << std::endl
		           << "|  Add \"Debug help\" to your Quest code to get a list of DebugMessageTypes and their Verbosity Levels"  << std::endl  
			   << "+-----------------------------------------------------------------------------------------------------" << std::endl
			   ;
			   
				}
			)
		)
		;	
			
	/*		 
			|
			(
				( PUNCT_EQUALS_SIGN  w* )?  verbosityGeneral=b_Integer_Unsigned 	w*
				{
					Debug_Parser_Verbosity = std::atol ( ($verbosityGeneral.text).c_str() ) ;
					if ( Debug_Parser_Verbosity > Debug_Verbosity_Max ) { 
						Debug_Verbosity_Max = Debug_Parser_Verbosity ; 
					}
					std::cout  << ""
			   << "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << std::endl
		           << "|  Debugging in general is now       LIMITED    to     Verbosity Level   " << Debug_Verbosity_Max << " " << std::endl
		           << "|  Add \"Debug help\" to your Quest code to get a list of DebugMessageTypes and their Verbosity Levels"  << std::endl  
			   << "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << std::endl 
			   ; 
				}
			)
			)
		)
		|
		( 	(	K_Parser	 		w* 	
				K_Verbosity			w*  	
				PUNCT_EQUALS_SIGN 			w* 
				b_Integer_Unsigned 	w*
			    ( K_Report w* | K_report w* )? 
				message=b_String? w*
				(	( K_To | K_to ) w*  
					( ( K_Console 				{ std::cout  << "\nReporting to Target K_Console ... still needs to be implemented!"   << std::endl  ;} )
					| ( K_File w* (filepath=b_String)? 	{ std::cout  << "\nReporting to Target K_File "<< $filepath.text << "... still needs to be implemented!"   << std::endl  ; } )
					| ( K_Local w* K_ErrorLog  		{ std::cout  << "\nReporting to Target K_Local K_ErrorLog ... still needs to be implemented!"   << std::endl  ; } )
					| ( K_Remote w* K_ErrorLog  		{ std::cout  << "\nReporting to Target K_Remote K_ErrorLog ... still needs to be implemented!"  << std::endl   ; } )
					) w*
				)?

 			)
			{
				Debug_Parser_Verbosity = std::atol ( ($b_Integer_Unsigned.text).c_str() ) ;   
				if ( Debug_Parser_Verbosity > Debug_Verbosity_Max ) { Debug_Parser_Verbosity = Debug_Verbosity_Max ; }
				
				if (  Debug_Parser_Verbosity >= static_cast<long>(DebugParser__DebugStatement_Reporting_enum ) ) {				
					//DEBUG
					std::cout  << ""
			   << "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << std::endl
			   << "|   Debugging Parser Problems      " << $message.text << std::endl
		           << "|  Debugging in general is now       LIMITED    to     Verbosity Level   " << Debug_Verbosity_Max << " " << std::endl
		           << "|  Add \"Debug help\" to your Quest code to get a list of DebugMessageTypes and their Verbosity Levels"  << std::endl  
			   << "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << std::endl 
			   ; 
			  }

			}
		)
		|
		( 	(K_Transformer)
			{
				std::cout  << "\Debugging for K_Transformer ... still needs to be implemented!"  << "\n";
			}
		)
		|
		( 	(K_Analyzer)
			{
				std::cout  << "\Debugging for K_Analyzer ... still needs to be implemented!"  << "\n";
			}
		)
		
		;
*/

	 

b_Integer_Unsigned
	:		( anyDigit_Decimal_Evolvix_Core )+
	;


	
wsr1	// == WhitespaceRecommended exactly only 1 recommended; is necessary to avoid multiple warnings!  
		scope 
	{ 	// Set up a variable that will be able to detect if ANY whitespace (ws) was recognized
		long	WhitespaceCounter_Local ; 
		// long	eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol ; 
		// long	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation ; 
	}
	@init
	{	// Reset WhitespaceCounter at Init Checkpoint  to enable 
		// the recogniztion of 'nothing' (i.e. no whitespace)
		// and accordingly produce a warning to users to 
		// encourage the use of syntax compatible with future Evolvix
		$wsr1::WhitespaceCounter_Local = 0; 
	}
	@after
	{
		// Output a warning to log and screen IFF there was NO whitespace
		// As needed, do other Error Reporting Final Checkpoint. 
		
		if ( $wsr1::WhitespaceCounter_Local == 0  ) {
			
			
		 	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation = 
		 	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation + 1 ;
		 	
			ELOG( WARNING_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
		 		<< "WhiteSpace Missing at line " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile
		 		<< ", pos " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine
		 	<< " ! ADDING a whitespace is RECOMMENDED to work better with formalisms Evolvix is likely to use in the future (Violation " << eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation << " of a WhitespaceRecommendation)." ;
		
		} else {
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol =
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol + $wsr1::WhitespaceCounter_Local ; 
		}
		
		
		
		// Execute along with live visualization of Whitespace positions
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
			ELOG( STATE_ALL ) 
					<< "WhiteSpace counted so far: "<< $wsr1::WhitespaceCounter_Local << " here, "
					<< eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol << " in file; omissions: "
					<< eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK << " OK, "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation << " OKO (ADD space RECOMMENDED), "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule << " KO (ADD space REQUIRED)." 
					<< " "; // 

		}
		
		 
	}
	:	( 	ws_SingleWhiteSpace_ReadingAttempt	
			{ 
				$wsr1::WhitespaceCounter_Local = 
				$wsr1::WhitespaceCounter_Local + 1 ; 
				// std::cout << "WS solo count++";
			} 
		)*	// Counter will only move, when actual ws is recognized. 
		
	
	;	

	
wsr // == WhitespaceRecommended One or More // Enforced Allowed  == other options + counters
	scope 
	{ 	// Set up a variable that will be able to detect if ANY whitespace (ws) was recognized
		long	WhitespaceCounter_Local ; 
		// long	eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol ; 
		// long	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation ; 
	}
	@init
	{	// Reset WhitespaceCounter at Init Checkpoint  to enable 
		// the recogniztion of 'nothing' (i.e. no whitespace)
		// and accordingly produce a warning to users to 
		// encourage the use of syntax compatible with future Evolvix
		$wsr::WhitespaceCounter_Local = 0; 
	}
	@after
	{
		// Output a warning to log and screen IFF there was NO whitespace
		// As needed, do other Error Reporting Final Checkpoint. 
		
		if ( $wsr::WhitespaceCounter_Local == 0  ) {
			
			
		 	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation = 
		 	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation + 1 ;
		 	
			ELOG( WARNING_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
		 		<< "WhiteSpace Missing at line " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile
		 		<< ", pos " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine
		 	<< " ! ADDING a whitespace is RECOMMENDED to work better with formalisms Evolvix is likely to use in the future (Violation " << eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation << " of a WhitespaceRecommendation)." ;
		
		} else {
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol =
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol + $wsr::WhitespaceCounter_Local ; 
		}
		
		
		
		// Execute along with live visualization of Whitespace positions
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
			ELOG( STATE_ALL ) 
					<< "WhiteSpace counted so far: "<< $wsr::WhitespaceCounter_Local << " here, "
					<< eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol << " in file; omissions: "
					<< eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK << " OK, "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation << " OKO (ADD space RECOMMENDED), "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule << " KO (ADD space REQUIRED)." 
					<< " "; // 

		}
		
		
	}
	:	( 	ws_SingleWhiteSpace_ReadingAttempt	
			{ 
				$wsr::WhitespaceCounter_Local = 
				$wsr::WhitespaceCounter_Local + 1 ; 
				// std::cout << "WS R count++";
			} 
		)*	// Counter will only move, when actual ws is recognized. 
		
	
	;	

wsm // == WhitespaceMustHaveOne // WhitespaceRecommended WhitespaceOptional  == other options + counters
	scope 
	{ 	// Set up a variable that will be able to detect if ANY whitespace (ws) was recognized
		long	WhitespaceCounter_Local ; 
		// long	eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol ; 
		// long	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation ; 
	}
	@init
	{	// Reset WhitespaceCounter at Init Checkpoint  to enable 
		// the recogniztion of 'nothing' (i.e. no whitespace)
		// and accordingly produce a warning to users to 
		// encourage the use of syntax compatible with future Evolvix
		$wsm::WhitespaceCounter_Local = 0; 
	}
	@after
	{
		// Output a warning to log and screen IFF there was NO whitespace
		// As needed, do other Error Reporting Final Checkpoint. 
		
		if ( $wsm::WhitespaceCounter_Local == 0  ) {
			
			
		 	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule = 
		 	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule + 1 ;
		 	
		 	
			ELOG( WARNING_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
		 		<< "WhiteSpace Missing at line " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile
		 		<< ", pos " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine
		 	<< " ! It MUST be ADDED (Violation " << eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule << " of a Whitespace_MustHaveOne_Rule)." ;
		
		} else {
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol =
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol + $wsm::WhitespaceCounter_Local ; 
		}
		
		
		
		// Execute along with live visualization of Whitespace positions
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
			
			ELOG( STATE_ALL ) 
					<< "WhiteSpace counted so far: "<< $wsm::WhitespaceCounter_Local << " here, "
					<< eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol << " in file; omissions: "
					<< eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK << " OK, "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation << " OKO (ADD space RECOMMENDED), "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule << " KO (ADD space REQUIRED)." 
					<< " "; // 

		}
		
		
	}
	:	( 	ws_SingleWhiteSpace_ReadingAttempt	
			{ 
				$wsm::WhitespaceCounter_Local = 
				$wsm::WhitespaceCounter_Local + 1 ; 
				
				// std::cout << "WS M count++";
			} 
		)*	// Counter will only move, when actual ws is recognized. 
		
	
	;	
		

wso // == WhitespaceOptional // WhitespaceMustHaveOne // WhitespaceRecommended WhitespaceOptional  == other options + counters
	scope 
	{ 	// Set up a variable that will be able to detect if ANY whitespace (ws) was recognized
		long	WhitespaceCounter_Local ; 
		// long	eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol ; 
		// long	eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation ; 
	}
	@init
	{	// Reset WhitespaceCounter at Init Checkpoint  to enable 
		// the recogniztion of 'nothing' (i.e. no whitespace)
		// and accordingly produce a warning to users to 
		// encourage the use of syntax compatible with future Evolvix
		$wso::WhitespaceCounter_Local = 0; 
	}
	@after
	{
		// Output a warning to log and screen IFF there was NO whitespace
		// As needed, do other Error Reporting Final Checkpoint. 
		
		if ( $wso::WhitespaceCounter_Local == 0  ) {
			
			
		 	eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK = 
		 	eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK + 1 ;
		 	
			if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {			
		 	
			ELOG( STATE_ALL ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
		 		<< "WhiteSpace omitting at line " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile
		 		<< ", pos " << eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine
				<< " ! Omitting or adding whitespace is equally OK here (count " 
		 		<< eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK << " of WhitespaceOmissionIsOK)." ;
			}
		
		} else {
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol =
			eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol + $wso::WhitespaceCounter_Local ; 
		}
		
		
		
		// Execute along with live visualization of Whitespace positions
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {			
			ELOG( STATE_ALL ) 
					<< "WhiteSpace counted so far: "<< $wso::WhitespaceCounter_Local << " here, "
					<< eParseVar_Whitespace_in_ThisFile_CountOccurrence_of_EachInvisibleSymbol << " in file; omissions: "
					<< eParseVar_Whitespace_in_AllFiles_CountOccurrence_of_SpaceOmissionIsOK << " OK, "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceRecommendation << " OKO (ADD space RECOMMENDED), "
					<< eParseVar_Whitespace_in_AllFiles_CountViolations_of_SpaceMustExistRule << " KO (ADD space REQUIRED)." 
					<< " "; // 
		}
		
		
	}
	:	( 	ws_SingleWhiteSpace_ReadingAttempt	
			{ 
				$wso::WhitespaceCounter_Local = 
				$wso::WhitespaceCounter_Local + 1 ; 
				
				// std::cout << "WSMcount++";
			} 
		)*	// Counter will only move, when actual ws is recognized. 
		
	
	;	





















//    
//    
//    
//    Token Info - Passive ANTLRv3r5p2 Listening API    of    antlr3commontoken.hpp        
//    ========================================================================================== 
//    
//    Can be called on any token a rule might provide access to like this, for example:
//    
//        $OneOfMyRules_with_StartAndStopToken.start->get_line()
//        $OneOfMyRules_with_StartAndStopToken.stop->get_line()
//    
//    The following common token API functions can be called for either of them 
//    (Lion thinks as of 2017-11-09; still need to test this, maybe they only work for start;
//    also, the active token-stream manipulation calls are not given here):
//    
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->get_line() ;  
//                            //  Pointer to Fn that gets line number where the token resides
//                            
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->get_charPositionInLine() ;  
//                            //  Pointer to Fn that gets pos number ( offset in line where token exists)
//    
//    StringType      result = $OneOfMyRules_with_StartAndStopToken.start->toString() ; 
//                            // more user friendly type of token variant of getText() below
//                            // Pointer to Fn getting a text representation of this token that 
//                            // can be printed with embedded control codes such as \n is replaced 
//                            // with the printable sequence "\\n". This also yields a string 
//                            // structure that can be used more easily than the pointer to 
//                            // the input stream in certain situations.
//                            //
//                            // Raw API: careful:  
//                            // $OneOfMyRules_with_StartAndStopToken.start->getText() has only a pointer to
//                            // non-escaped text of token (not the friendly pANTLR3_STRING from above! ) 
//    
//    
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->getType() ;  
//                            //  Pointer to Fn that gets the type of the token.
//    
//    ANTLR_UINT32    result = $OneOfMyRules_with_StartAndStopToken.start->get_channel() ;  
//                            //  Pointer to Fn that gets the channel into which the token was placed 
//                            //  allowing parsers to tune in and out of such channels for diverse purposes.
//                            //  channel 99 is by definition "Hidden" and makes its content be ignored. 
//    
//    //  ANTLR_MARKER        //  is an element of the current token input stream 
//                            //  and points to some token index in the range of 0...n-1 
//    
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_tokenIndex() ;  
//                            //  Pointer to Fn that gets the index 0...n-1 of the token in the token input stream.
//                            
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_startIndex() ;  
//                            //  Pointer to Fn that gets the start index of the token as an   
//                            //  index position in the token input stream.
//                            //  TODO: check if this is identical with    get_tokenIndex
//                            
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_stopIndex() ;  
//                            //  Pointer to Fn that gets the stop index for this token as an   
//                            //  index position in the token input stream.
//                            //  TODO: check if this is identical or +1 of get_startIndex () for 1 character tokens. ???
//                            
//                            
//    ANTLR_MARKER    result = $OneOfMyRules_with_StartAndStopToken.start->get_lineStart() ;  
//                            //  Pointer to Fn that gets the line start for this token as an   
//                            //  index position in the token input stream.
//                            //  TODO: check if this is identical or +1 of get_startIndex () for 1 character tokens. ???
//                            
//                                
//                                
//                                
//                            
//    
//    Risky Token Stream manipulation ANTLRv3r5p2 API Function Calls (sometimes used by ANTLR3). 
//    ========================================================================================== 
//    
//    //      Pointer to a function that 'might' be able to set the text associated
//    //      with a token. Imaginary tokens such as an ANTLR3_CLASSIC_TOKEN may actually
//    //      do this, however many tokens such as ANTLR3_COMMON_TOKEN do not actaully have
//    //      strings associated with them but just point into the current input stream. These
//    //      tokens will implement this function with a function that errors out (probably
//    //      drastically.
//    void    set_tokText( const StringType& text );
//    void	setText(ANTLR_UINT8* text);
//    void	setText(const char* text);
//    
//    //      Pointer to Fn that sets the type of this token
//    void	set_type(ANTLR_UINT32 ttype);
//    
//    //      Pointer to Fn that sets the 'line' number where this token reside
//    void set_line(ANTLR_UINT32 line);
//    
//    //      Pointer to Fn that sets the offset in the line where this token exists
//    void	set_charPositionInLine(ANTLR_INT32 pos);
//    
//    //      Pointer to Fn that sets the channel that this token should belong to
//    void set_channel(ANTLR_UINT32 channel);
//    
//    //      Pointer to Fn that can set the token index of this token in the token input stream.
//    void	set_tokenIndex(ANTLR_MARKER tokenIndex);
//    
//    //      Pointer to Fn that sets the start index in the input stream for this token.
//    void	set_startIndex(ANTLR_MARKER index);
//    
//    //      Pointer to Fn that sets the stop index in the input stream for this token.
//    void	set_stopIndex(ANTLR_MARKER index);
//    
//    //      (Lion-Assumed 2017-11 TODO: Test ):      
//    //      Pointer to Fn that sets the stop index in the input stream for this token.
//    void	set_lineStart( const StreamDataType* lineStart );
//    
//    
//    	





		
ws_SingleWhiteSpace_ReadingAttempt

    // @ after
    // see DEBUG output below for indicating positions of recognized whitespaces
    // 
    // Higher level Functions will : Output a warning to log and screen 
    // IFF there was NO whitespace where one was expected.  
    // ==> Goal: Train users to work with sufficient Whitespace in Evolvix 
		
:
			// Later: Todo integrate Comments ...
			// COMMENT_MULTI_LINE_NESTED_Unimportant   
			// Must follow after Multi line comment to avoid allowing Single line comments to mask multi-line comments in "//  !!/ " 
			// old_COMMENT_SINGLE_LINE 

(	    // should be equivalent to 1 character of ws (WhiteSpace);
	 	
    ( 	ws_SingleLineEnding 
    {
        // Execute for live visualization of Whitespace positions
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
    
            // Remember the last potential whitespace single position, that may not have been parsed	
            ELOG( STATE_ALL ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
                << "WS-le: "    // Indicate to users that any whitespace was recognized, where "w" stands for ws_SingleSpaceOrHorizontalTab and "W" for ws_SingleLineEnding etc.
            //	<< "line"    <<  ( 0 + $ ws_SingleLineEnding.line  ) // ANTLR line 1 = 1st line in TextWrangler too
            //	<< ", pos"   <<  ( 1 + $ ws_SingleLineEnding.pos ) //ANTLR pos0 = 1st char in line
            //	<< "line"    <<  ( 0 + $ ws_SingleLineEnding->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
            //	<< ", pos"   <<  ( 1 + $ ws_SingleLineEnding->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
                ; 
            // std::cout << "Wle" ; // << std::endl
            // << " line ending  LineNumber = "  << ( 0 + $ ws_SingleLineEnding->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
            // << " line ending  Position = "   <<  ( 1 + $ ws_SingleLineEnding->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
            // << " parsed   ->"  << $ ws_SingleLineEnding->getText() << "<-" << std::endl   
    
            //   Both of the following work in C++:  getCharPositionInLine  get_charPositionInLine
            //   TEST : see if they also work for missing parse text... (i.e. nothing there...)
                    
                    
                    
                                    // std::cout << "Wle" ; // << std::endl
                                    // << " line ending  LineNumber = "  << ( 0 + $ ws_SingleLineEnding->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
                                    // << " line ending  Position = "   <<  ( 1 + $ ws_SingleLineEnding->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
                                    
                                    
                                    
                                    
                                    // << " parsed   ->"  << $ ws_SingleLineEnding->getText() << "<-" << std::endl   
    

        ELOG(   ERROR_CATASTROPHE   ) 
                                        // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, 
                                        // DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, 
                                        // WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, 
                                        // ERROR_CATASTROPHE//
                                        
                << "WS-le: "    // Indicate to users that any whitespace was recognized, where "w" stands for ws_SingleSpaceOrHorizontalTab and "W" for ws_SingleLineEnding etc.
                
                
                            	<< "\n"<< "$ws_SingleLineEnding.start->get_line   : " <<     $ws_SingleLineEnding.start->get_line()   // ANTLR line 1 = 1st line in TextWrangler too
                            	<< "\n"<< "get_charPositionInLine   : " <<     $ws_SingleLineEnding.start->get_charPositionInLine()   // 
                           	<< "\n"<< "toString   : --->" <<     $ws_SingleLineEnding.start->toString()  << "<---" // 
                            
                            	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.start->getType()   // 
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.start->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.start->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.start->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.start->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.start->get_lineStart   : " <<     $ws_SingleLineEnding.start->get_lineStart()   // 
                            << "\n"<< "start Done. " 
                
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_line   : " <<     $ws_SingleLineEnding.stop->get_line()   // ANTLR line 1 = 1st line in TextWrangler too
                            	<< "\n"<< "get_charPositionInLine   : " <<     $ws_SingleLineEnding.stop->get_charPositionInLine()   // 
                           	<< "\n"<< "toString   : --->" <<     $ws_SingleLineEnding.stop->toString()  << "<---" // 
                            
                            	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.stop->getType()   // 
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.stop->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.stop->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.stop->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.stop->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_lineStart   : " <<     $ws_SingleLineEnding.stop->get_lineStart()   // 
                            << "\n"<< "stop Done. " 
                            
        ;
                            
                          
                            
                
            //	<< "line"    <<  ( 0 + $ ws_SingleLineEnding->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
            //	<< ", pos"   <<  ( 1 + $ ws_SingleLineEnding->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
             //   ;                 
            //	<< "line"    <<  ( 0 + $ ws_SingleLineEnding.line  ) // ANTLR line 1 = 1st line in TextWrangler too
            //	<< ", pos"   <<  ( 1 + $ ws_SingleLineEnding.pos ) //ANTLR pos0 = 1st char in line

                
//                    
//                    
//                        
//                            Brief Token Info Overview  of  Passive ANTLRv3r5p2 Listening API of antlr3commontoken.hpp        
//                            ========================================================================================== 
//    
//                            Call that may be made for any token that a rule might specify (start, stop, ...)
//                                ANTLR_UINT32 result = $MyRuleX.start    ->get_line()
//                                ANTLR_UINT32 result = $MyRuleX.start    ->get_charPositionInLine()
//                                StringType   result = $MyRuleX.start    ->toString()  // encoded of type pANTLR3_STRING
//                                ANTLR_UINT32 result = $MyRuleX.start    ->getType()
//                                ANTLR_UINT32 result = $MyRuleX.start    ->get_channel()
//                                ANTLR_MARKER result = $MyRuleX.start    ->get_tokenIndex()
//                                ANTLR_MARKER result = $MyRuleX.start    ->get_startIndex()
//                                ANTLR_MARKER result = $MyRuleX.start    ->get_stopIndex()
//                                ANTLR_MARKER result = $MyRuleX.start    ->get_lineStart()
//                            //  ANTLR_MARKER // element of current token input stream, points to an index in range of 0...n-1 


                       
                    
                    
}	









// to help tell user where spaces are missing:
    eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   = 
            ( 0 + $ws_SingleLineEnding.start->get_line()  ) ;                 
            
            // ->get_line()   ANTLR line 1 = 1st line in TextWrangler too ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
            
            
	            
	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   = 
	( 1 + $ws_SingleLineEnding.start->get_charPositionInLine() ) ;   // ->get_charPositionInLine()  ANTLR pos0 = 1st char in line ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;


        //	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   = 
        //	( 0 + $ ws_SingleLineEnding.line ) ; // ANTLR line 1 = 1st line in TextWrangler too ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
        //	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   = 
        //	( 1 + $ ws_SingleLineEnding.pos ) ;//ANTLR pos0 = 1st char in line ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;


        ELOG( MILESTONE_KEY ) 
			// Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//

        // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL,
        //              MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, 
        //              ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
        
        
                
        
           << "Log EvolvixCoreParser ==> Rule: ws_SingleWhiteSpace_ReadingAttempt found ==> Case: ws_SingleLineEnding ==> Details: line ending"
           << "\n"<< "Lexer  GrammarFile 		: " <<     " TBD from  const char* Evolvix_Language_Definition_ANTLRLexer::getGrammarFileName()"
           << "\n"<< "Parser GrammarFile 		: " <<     getGrammarFileName() 
           
          

           << "\n"<< "SourceFile parsed : " <<    "To be implemented"
			<< "\n" 
			<< "\n"<< "**** Rule                   : ws_SingleWhiteSpace_ReadingAttempt  " 
			<< "\n"<< "Start Token (first token already belonging to currently parsed Rule) has these Infos : " 
			<< "\n"<< " 	Line in File 		   : " <<      $ws_SingleLineEnding.start->get_line()   					// ANTLR line 1 = 1st line 		in TextWrangler 
			<< "\n"<< " 	Position in Line	   : " <<   (  $ws_SingleLineEnding.start->get_charPositionInLine()+ 1 )  	// ANTLR posi 0 = 1st position 	in TextWrangler  
			<< "\n"<< " 	Token Type Name (ID)   : " <<      getTokenNames()[   $ws_SingleLineEnding.stop->getType() 		]      	// 
										<< "  ( " <<     					$ws_SingleLineEnding.start->getType()  << " ) " 	// 
			
			<< "\n"<< " 	Channel    Name (ID)   : " <<  "To be named  ( " << $ws_SingleLineEnding.start->get_channel()  << " ) "   //  
			
			<< "\n"<< " 	Token Position in File : " 	<<     $ws_SingleLineEnding.start->get_tokenIndex()   // 
			
									<< " ( from  " 	<<     $ws_SingleLineEnding.start->get_startIndex()   // 
									<< "  to  " 	<<     $ws_SingleLineEnding.start->get_stopIndex()   << "  )" // 
			<< "\n"<< " 	SourceFile Text from beginning of line : "    // 
			<< "\n"<< " 	--->" <<     $ws_SingleLineEnding.start->get_lineStart()  << "<---" // 
			<< "\n"<< " 	4Geeks: Internal Error Message from the Parser ( ANTLR3 token->toString() ): " 
			<< "\n"<< " 	--->" <<     $ws_SingleLineEnding.start->toString()  << "<---" // 
			
			<< "\n"<< "Stop Token (last token still belonging to currently parsed Rule) has these Infos : " 
			<< "\n"<< " 	Line in File 		   : " <<      $ws_SingleLineEnding.stop->get_line()   					// ANTLR line 1 = 1st line 		in TextWrangler 
			<< "\n"<< " 	Position in Line	   : " <<   (  $ws_SingleLineEnding.stop->get_charPositionInLine()+ 1 )  	// ANTLR posi 0 = 1st position 	in TextWrangler  
			<< "\n"<< " 	Token Type Name (ID)   : " <<      getTokenNames()[   $ws_SingleLineEnding.stop->getType() 		]      	// 
										<< "  ( " <<     					$ws_SingleLineEnding.stop->getType()  << " ) " 	// 
			
			<< "\n"<< " 	Channel    Name (ID)   : " <<  "To be named  ( " << $ws_SingleLineEnding.stop->get_channel()  << " ) "   //  
			
			<< "\n"<< " 	Token Position in File : " 	<<     $ws_SingleLineEnding.stop->get_tokenIndex()   // 
			
									<< " ( from  " 	<<     $ws_SingleLineEnding.stop->get_startIndex()   // 
									<< "  to  " 	<<     $ws_SingleLineEnding.stop->get_stopIndex()   << "  )" // 
			<< "\n"<< " 	SourceFile Text from beginning of line : "    // 
			<< "\n"<< " 	--->" <<     $ws_SingleLineEnding.stop->get_lineStart()  << "<---" // 
			<< "\n"<< " 	4Geeks: Internal Error Message from the Parser ( ANTLR3 token->toString() ): " 
			<< "\n"<< " 	--->" <<     $ws_SingleLineEnding.stop->toString()  << "<---" // 
			<< "\n"<< "**** End ****\n" 

		// CodeCatchup: (Lion 2017-11-17)
		// Instructions for how to construct these messages:
		

			// Table of all token names in symbolic order, mainly used for error reporting. 
			// Cpp: using namespace antlr3;  which means that the following line is NOT in the antlr3 namespace
			// ANTLR_UINT8* Evolvix_Language_Definition_ANTLRParserTokenNames[347+4]  = { 
			//		  (ANTLR_UINT8*) "<invalid>",       //  String to print to indicate an invalid token 
			//        (ANTLR_UINT8*) "<NextToken>",
			//       }
                  // The following worked and was equivalent to the shorter function call used in the end (i.e.  getTokenNames()[  $ws_SingleLineEnding.stop->getType() ] ; see below   ):     
                  //         	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.stop->getType()   // 
                  //         	<< "\n"<< "getType (text from dereferencing  Evolvix_Language_Definition_ANTLRParserTokenNames[ $ws_SingleLineEnding.stop->getType() ]  : " 
                  //         		<<     Evolvix_Language_Definition_ANTLRParserTokenNames[  $ws_SingleLineEnding.stop->getType() ]     // 
                  //         	// the following did NOT work:   since this is not in the namespace antlr3:   *antlr3::Evolvix_Language_Definition_ANTLRParserTokenNames[  $ws_SingleLineEnding.stop->getType() ]     // 
			// 
            //         
			//  // Return token names used by this parser:  
			//  // The returned pointer is used as an index into the token names table 
			//  // (using the token number as the index = return Pointer to first char * in the table )
			//  //    static ANTLR_UINT8**	getTokenNames()   {      return Evolvix_Language_Definition_ANTLRParserTokenNames;  }
			//		      cout:   << "\n"<< "getType (text from dereferencing  getTokenNames()[  $ws_SingleLineEnding.stop->getType() ]  : " 
			//                    <<    getTokenNames()[  $ws_SingleLineEnding.stop->getType() ]     // 
					
					
					
					
					
//    
						//      Symbolic definitions of all the tokens that the parser will work with.
						//    
						//      class Evolvix_Language_Definition_ANTLRParserTokens
						//      {   public: enum Tokens  {
						//    		EOF_TOKEN = Evolvix_Language_Definition_ANTLRParserImplTraits::CommonTokenType::TOKEN_EOF 
						//    		// special case
						//                    Antlr will define EOF, but we can't use that as it it is too common in in C header 
						//                    files and that would be confusing. There is no way to filter this out at the moment
						//                    so we just undef it here for now. That isn't the value we get back from C recognizers
						//                    anyway. We are looking for ANTLR_TOKEN_EOF.
						//    		, ASCII_C_Control_CARRIAGE_RETURN = 5           // Standard Rules look like this. 
						//    		, ASCII_C_Control_LINE_FEED = 8 
						//    		// ...  Symbolic definitions of all the tokens that the parser will work with.
						//    	    , UTF8_CodePoint_Above7bit_OK = 340 
						//          };  // end enum
						//      };      // end class
						//    
						//      Access enums for back-translating in the course as follows:
						//      
						//          x =  $MyRule.start->getType()          // gets the start-token of MyRule. 
						//
						//      
						//          Define something similar to S005_ParameterArray,
						//          where the position of each element coincides with the one determined by the Parser-Enum
						//          Then use the parser number to look up the texts.

        
        
        
        
        //  The following code was the original where the working translation was found; Keep for now for futher debugging. The code above maybe too "nice" to be informative....
        //  ultimately the code below has to go or be formalihzed too...
        
        
        
                                    	<< "\n\n\n\n\n\n\n------------------------------------- rest is MM much less polished ----------"
                            	<< "\n"<< "getType (text from dereferencing  getTokenNames()[  $ws_SingleLineEnding.stop->getType() ]  : " 
                            		<<    getTokenNames()[  $ws_SingleLineEnding.stop->getType() ]     // 
                            	
		
                            	
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.stop->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.stop->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.stop->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.stop->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_lineStart   : " <<     $ws_SingleLineEnding.stop->get_lineStart()   // 
                            << "\n"<< "stop Done. " 

        
        
        
           << "\n\n\nLog Parser worked through another line... "    
           
                           
                
                            	<< "\n"<< "$ws_SingleLineEnding.start->get_line   : " <<     $ws_SingleLineEnding.start->get_line()   // ANTLR line 1 = 1st line in TextWrangler too
                            	<< "\n"<< "get_charPositionInLine   : " <<     $ws_SingleLineEnding.start->get_charPositionInLine()   // 
                           	<< "\n"<< "toString   : --->" <<     $ws_SingleLineEnding.start->toString()  << "<---" // 
                            
                            	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.start->getType()   // 
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.start->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.start->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.start->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.start->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.start->get_lineStart   : " <<     $ws_SingleLineEnding.start->get_lineStart()   // 
                            << "\n"<< "start Done. " 
                
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_line   : " <<     $ws_SingleLineEnding.stop->get_line()   // ANTLR line 1 = 1st line in TextWrangler too
                            	<< "\n"<< "get_charPositionInLine   : " <<     $ws_SingleLineEnding.stop->get_charPositionInLine()   // 
                           	<< "\n"<< "toString   : --->" <<     $ws_SingleLineEnding.stop->toString()  << "<---" // 
                            
                            



					// Table of all token names in symbolic order, mainly used for error reporting. 
					// Cpp: using namespace antlr3;  which means that the following line is NOT in the antlr3 namespace
					// ANTLR_UINT8* Evolvix_Language_Definition_ANTLRParserTokenNames[347+4]  = { 
					//		  (ANTLR_UINT8*) "<invalid>",       //  String to print to indicate an invalid token 
					//        (ANTLR_UINT8*) "<NextToken>",
					//       }
                    // The following worked and was equivalent to the shorter function call used in the end (i.e.  getTokenNames()[  $ws_SingleLineEnding.stop->getType() ] ; see below   ):     
                    //         	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.stop->getType()   // 
                    //         	<< "\n"<< "getType (text from dereferencing  Evolvix_Language_Definition_ANTLRParserTokenNames[ $ws_SingleLineEnding.stop->getType() ]  : " 
                    //         		<<     Evolvix_Language_Definition_ANTLRParserTokenNames[  $ws_SingleLineEnding.stop->getType() ]     // 
                    //         	// the following did NOT work:   since this is not in the namespace antlr3:   *antlr3::Evolvix_Language_Definition_ANTLRParserTokenNames[  $ws_SingleLineEnding.stop->getType() ]     // 
					// 
                    //         
					//  // Return token names used by this parser:  
					//  // The returned pointer is used as an index into the token names table 
					//  // (using the token number as the index = return Pointer to first char * in the table )
					//  //    static ANTLR_UINT8**	getTokenNames()   {      return Evolvix_Language_Definition_ANTLRParserTokenNames;  }

                            	<< "\n"<< "getType (text from dereferencing  getTokenNames()[  $ws_SingleLineEnding.stop->getType() ]  : " 
                            		<<    getTokenNames()[  $ws_SingleLineEnding.stop->getType() ]     // 
                            	
		
                            	
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.stop->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.stop->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.stop->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.stop->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_lineStart   : " <<     $ws_SingleLineEnding.stop->get_lineStart()   // 
                            << "\n"<< "stop Done. " 
                            

        ;
        
						
    
}
			)
		| 	
			(	ws_SingleSpaceOrHorizontalTab
			{
				// Execute for live visualization of Whitespace positions
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
					
					// Remember the last potential whitespace single position, that may not have been parsed	
					ELOG( STATE_ALL ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
						<< "ws-st: "    // Indicate to users that any whitespace was recognized, where "w" stands for ws_SingleSpaceOrHorizontalTab and "W" for ws_SingleLineEnding etc.
					//	<< "line"    <<  ( 0 + $ ws_SingleSpaceOrHorizontalTab->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
					//	<< ", pos"   <<  ( 1 + $ ws_SingleSpaceOrHorizontalTab->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
						; 
					// std::cout << "Wst" ; // << std::endl
					// << " line ending  LineNumber = "  << ( 0 + $ ws_SingleSpaceOrHorizontalTab->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
					// << " line ending  Position = "   <<  ( 1 + $ ws_SingleSpaceOrHorizontalTab->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
					// << " parsed   ->"  << $ ws_SingleSpaceOrHorizontalTab->getText() << "<-" << std::endl   
					
					//   Both of the following work in C++:  getCharPositionInLine  get_charPositionInLine
					//   TEST : see if they also work for missing parse text... (i.e. nothing there...)
					 				
				}	
	
				// to help tell user where spaces are missing:
				eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   = 
				( 0 + $ws_SingleSpaceOrHorizontalTab.start->get_line()   ) ;                 // ->get_line()ANTLR line 1 = 1st line in TextWrangler too ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
				eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   = 
				( 1 + $ws_SingleSpaceOrHorizontalTab.start->get_charPositionInLine()     ) ;   // ->get_charPositionInLine() ANTLR pos0 = 1st char in line ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;
	
	
	
		
                
                
                
                
        ELOG( MILESTONE_KEY ) 
			// Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//

        // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL,
        //              MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, 
        //              ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
        
        
                
        
           << "Log EvolvixCoreParser ==> Rule: ws_SingleWhiteSpace_ReadingAttempt found ==> Case: ws_SingleSpaceOrHorizontalTab ==> Details: space or tab "
           << "\n"<< "Lexer  GrammarFile 		: " <<     " TBD from  const char* Evolvix_Language_Definition_ANTLRLexer::getGrammarFileName()"
           << "\n"<< "Parser GrammarFile 		: " <<     getGrammarFileName() 
           
          

           << "\n"<< "SourceFile parsed : " <<    "To be implemented"
			<< "\n" 
			<< "\n"<< "**** Rule                   : ws_SingleWhiteSpace_ReadingAttempt  " 
			<< "\n"<< "Start Token (first token already belonging to currently parsed Rule) has these Infos : " 
			<< "\n"<< " 	Line in File 		   : " <<      $ws_SingleSpaceOrHorizontalTab.start->get_line()   					// ANTLR line 1 = 1st line 		in TextWrangler 
			<< "\n"<< " 	Position in Line	   : " <<   (  $ws_SingleSpaceOrHorizontalTab.start->get_charPositionInLine()+ 1 )  	// ANTLR posi 0 = 1st position 	in TextWrangler  
			<< "\n"<< " 	Token Type Name (ID)   : " <<      getTokenNames()[   $ws_SingleSpaceOrHorizontalTab.stop->getType() 		]      	// 
										<< "  ( " <<     					$ws_SingleSpaceOrHorizontalTab.start->getType()  << " ) " 	// 
			
			<< "\n"<< " 	Channel    Name (ID)   : " <<  "To be named  ( " << $ws_SingleSpaceOrHorizontalTab.start->get_channel()  << " ) "   //  
			
			<< "\n"<< " 	Token Position in File : " 	<<     $ws_SingleSpaceOrHorizontalTab.start->get_tokenIndex()   // 
			
									<< " ( from  " 	<<     $ws_SingleSpaceOrHorizontalTab.start->get_startIndex()   // 
									<< "  to  " 	<<     $ws_SingleSpaceOrHorizontalTab.start->get_stopIndex()   << "  )" // 
			<< "\n"<< " 	SourceFile Text from beginning of line : "    // 
			<< "\n"<< " 	--->" <<     $ws_SingleSpaceOrHorizontalTab.start->get_lineStart()  << "<---" // 
			<< "\n"<< " 	4Geeks: Internal Error Message from the Parser ( ANTLR3 token->toString() ): " 
			<< "\n"<< " 	--->" <<     $ws_SingleSpaceOrHorizontalTab.start->toString()  << "<---" // 
			
			<< "\n"<< "Stop Token (last token still belonging to currently parsed Rule) has these Infos : " 
			<< "\n"<< " 	Line in File 		   : " <<      $ws_SingleSpaceOrHorizontalTab.stop->get_line()   					// ANTLR line 1 = 1st line 		in TextWrangler 
			<< "\n"<< " 	Position in Line	   : " <<   (  $ws_SingleSpaceOrHorizontalTab.stop->get_charPositionInLine()+ 1 )  	// ANTLR posi 0 = 1st position 	in TextWrangler  
			<< "\n"<< " 	Token Type Name (ID)   : " <<      getTokenNames()[   $ws_SingleSpaceOrHorizontalTab.stop->getType() 		]      	// 
										<< "  ( " <<     					$ws_SingleSpaceOrHorizontalTab.stop->getType()  << " ) " 	// 
			
			<< "\n"<< " 	Channel    Name (ID)   : " <<  "To be named  ( " << $ws_SingleSpaceOrHorizontalTab.stop->get_channel()  << " ) "   //  
			
			<< "\n"<< " 	Token Position in File : " 	<<     $ws_SingleSpaceOrHorizontalTab.stop->get_tokenIndex()   // 
			
									<< " ( from  " 	<<     $ws_SingleSpaceOrHorizontalTab.stop->get_startIndex()   // 
									<< "  to  " 	<<     $ws_SingleSpaceOrHorizontalTab.stop->get_stopIndex()   << "  )" // 
			<< "\n"<< " 	SourceFile Text from beginning of line : "    // 
			<< "\n"<< " 	--->" <<     $ws_SingleSpaceOrHorizontalTab.stop->get_lineStart()  << "<---" // 
			<< "\n"<< " 	4Geeks: Internal Error Message from the Parser ( ANTLR3 token->toString() ): " 
			<< "\n"<< " 	--->" <<     $ws_SingleSpaceOrHorizontalTab.stop->toString()  << "<---" // 
			<< "\n"<< "**** End ****\n" 

                /*
                
                            	<< "\n"<< "$ws_SingleLineEnding.start->get_line   : " <<     $ws_SingleLineEnding.start->get_line()   // ANTLR line 1 = 1st line in TextWrangler too
                            	<< "\n"<< "get_charPositionInLine   : " <<     $ws_SingleLineEnding.start->get_charPositionInLine()   // 
                           	<< "\n"<< "toString   : --->" <<     $ws_SingleLineEnding.start->toString()  << "<---" // 
                            
                            	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.start->getType()   // 
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.start->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.start->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.start->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.start->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.start->get_lineStart   : " <<     $ws_SingleLineEnding.start->get_lineStart()   // 
                            << "\n"<< "start Done. " 
                
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_line   : " <<     $ws_SingleLineEnding.stop->get_line()   // ANTLR line 1 = 1st line in TextWrangler too
                            	<< "\n"<< "get_charPositionInLine   : " <<     $ws_SingleLineEnding.stop->get_charPositionInLine()   // 
                           	<< "\n"<< "toString   : --->" <<     $ws_SingleLineEnding.stop->toString()  << "<---" // 
                            
                            	<< "\n"<< "getType   : " <<     $ws_SingleLineEnding.stop->getType()   // 
                            	<< "\n"<< "get_channel   : " <<     $ws_SingleLineEnding.stop->get_channel()   // 
                            	<< "\n"<< "get_tokenIndex   : " <<     $ws_SingleLineEnding.stop->get_tokenIndex()   // 
                            	<< "\n"<< "get_startIndex   : " <<     $ws_SingleLineEnding.stop->get_startIndex()   // 
                            << "\n"<< "get_stopIndex   : " <<     $ws_SingleLineEnding.stop->get_stopIndex()   // 
                            	<< "\n"<< "$ws_SingleLineEnding.stop->get_lineStart   : " <<     $ws_SingleLineEnding.stop->get_lineStart()   // 
                            << "\n"<< "stop Done. " 
                            
                            */
           ;       

		}
	)
)  
;
			
			
		
		 


old_STRING		
	// use a subset of Python strings as starting point:  
	// http://marc.info/?l=antlr-interest&m=120485776953797
	// http://www.antlr3.org/pipermail/antlr-interest/2008-January/025500.html
	:	
		(  
		 // '\'\'\'' (options {greedy=false;}:.)* '\'\'\''   // works but does not allow arbitrary quotes.... 
		 // '\'\'\'' '\''* (options {greedy=false;}: ~('\''))+ '\'\'\'' '\''* // does not work: excluding the next \' prevents recognition of end. 
		 // '\'\'\'' '\''* (options {greedy=false;}: .)+ '\'\'\'' '\''*    // does not work: complains about multiple alternatives: Not clear if a sequence of quotes is one or more quotes....
         // '"""' '"'* (options {greedy=false;}:.)* '"""'  '"'*  // does not work. complains about multiple alternatives: Not clear if a sequence of quotes is one or more quotes....
       	 // |   '\'' (ESC|~('\\'|'\n'|'\''))* '\''
       	 
       	 // TODO: 
       	 //  -  For now do not allow single quotes (reserve for chemical notations like 5 prime 2 diazo etc... = "5'2diazo.."
       	 //  -  Evaluate Python's philosophy of r"..." raw strings without escaping and the "do not replace in '...' strings philosophy"
       	 //  -  Is it really not possible to bring back the line of arbitrary many quotes to help optical demarkation of Details text.
       	        	 
         '"""'   (options {greedy=false;}:.)* '"""'   // works
   //     |   '"' (ESC_SEQ|~('\\'|'\n'|'"'))* '"'        // TODO: Should the \n be in here? Why can't that be in a String??  . Also, handle EOF better...
        )
	;





ws_SingleLineEnding  : 
	( ASCII_C_Control_CARRIAGE_RETURN?  ASCII_C_Control_LINE_FEED ) 

	; // {$channel=HIDDEN;}  // careful, this clashes with Whitespace assumptions (i.e. all whitespace is hidden...)


ws_SingleSpaceOrHorizontalTab
	:	 PUNCT_SPACE 
	| 	 ASCII_C_Control_HORIZONTAL_TAB
;

 
 
 
 


















// DIGIT_0 DIGIT_1 DIGIT_2 DIGIT_3 DIGIT_4 DIGIT_5 DIGIT_6 DIGIT_7 DIGIT_8 DIGIT_9 
//
// Letter_a Letter_b Letter_c Letter_d Letter_e Letter_f Letter_g Letter_h Letter_i Letter_j Letter_k Letter_l Letter_m  
// Letter_n Letter_o Letter_p Letter_q Letter_r Letter_s Letter_t Letter_u Letter_v Letter_w Letter_x Letter_y Letter_z  
//
// LETTER_A LETTER_B LETTER_C LETTER_D LETTER_E LETTER_F LETTER_G LETTER_H LETTER_I LETTER_J LETTER_K LETTER_L LETTER_M
// LETTER_N LETTER_O LETTER_P LETTER_Q LETTER_R LETTER_S LETTER_T LETTER_U LETTER_V LETTER_W LETTER_X LETTER_Y LETTER_Z 
//
// anyLETTER_Aa anyLETTER_Bb anyLETTER_Cc anyLETTER_Dd anyLETTER_Ee anyLETTER_Ff anyLETTER_Gg anyLETTER_Hh anyLETTER_Ii
// anyLETTER_Jj anyLETTER_Kk anyLETTER_Ll anyLETTER_Mm anyLETTER_Nn anyLETTER_Oo anyLETTER_Pp anyLETTER_Qq anyLETTER_Rr 
// anyLETTER_Ss anyLETTER_Tt anyLETTER_Uu anyLETTER_Vv anyLETTER_Ww anyLETTER_Xx anyLETTER_Yy anyLETTER_Zz 





////////////////////////////////////////////// Keywords section including BEST_Names for Keywords are below ////////////////////////////
////////////////////////////////////////////// Keywords section including BEST_Names for Keywords are below ////////////////////////////

//  Abbreviations for managing Keywords and other fixed end-literal combinations through
//  a small type system making it easier to find certain types of keywords

//	1. Prefix GenericType	= 	No Brief       Use Explicit     No use of Summarizing
//								( - ) 				any	 	    Any_SingleLetter_SetOfAlternatives
//								( a ) 				aha	 	    AnyHelpArea_Related_
//								( b ) 				bid	 	    BEST_Names_and_IDentifier_Related_
//								( c ) 				com	 	    Comment_Related_

//								( d ) 				doc	 	    Documentation
//								( e ) 				evx	 	    EvolvixSpecial_
//								( f ) 				fix	 	    Fixword_	(some literal combination representing a word that is smaller than a Keyword)
//								( k ) 				key	 	    Keyword_
//								( n ) 				num	 	    NameRelated_
//								( i ) 				info	    InfoBlock_		
//								( w ) 				ws	 	    WhiteSpace_ 
//								( z ) 				zen	 	    ZenStableLinkForParserWhereNeeded

//	2. Prefix for Dialect = 	Brief       Explicit 		Summarizing		// Keep this 2nd to make intra-dialect comparisons easier. (Design W6)
//								A			( ---- )	 	( Any )
//								B 			( Brf_ )	 		
//								E 			( Exp_ )	 		
//								S 			( Spk_ )	 		
//								T 			( Tch_ )

//	3. Prefix SubType 	= 		No Brief    Only Explicit 		No Summarizing
//								( - ) 	    ( - )	 			Any_Dialect_MayBeUsed
//													 		    Concept


// TODO: rewrite all literal rules with the new underpinning characters... ///////////////////////////////////////
	
	

keyA_Evolvix                    		// 	Keyword 	Each_Name for keyA_Concept_Evolvix_Language_Name  
	:	
	(   ( keyB_Evolvix  ) =>  keyB_Evolvix  
	|	( keyE_Evolvix  ) =>  keyE_Evolvix  
	) {	  ELOG( MILESTONE_KEY ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
				<< "Log Parser recognized keyA_Evolvix ... "    				;

	}
	;
	keyB_Evolvix                    	// 	Brief_Name 	Each_Name for keyB_Concept_Evolvix_Language_Name  
		:
		    anyLETTER_Ee 
		        Letter_v   
		        Letter_x
		;
	keyE_Evolvix                    	// 	Explicit_Name 	Each_Name for keyE_Concept_Evolvix_Language_Name  
		:	
		    anyLETTER_Ee 
		    anyLETTER_Vv 
		    anyLETTER_Oo
		    anyLETTER_Ll 
		    anyLETTER_Vv  
		    anyLETTER_Ii
		    anyLETTER_Xx
		;



keyA_Concept_Quest						// 	Keyword 	Each_Name for this Concept  
	:	
	   ( keyE_Concept_Quest  ) =>  keyE_Concept_Quest  
	   									//  Not sure how to abbreviate, since Q (other) U (usual) are shorter
	    
	//|	( keyB_Concept_Quest )
	//|	( keyE_Concept_Quest )
	//|	( keyS_Concept_Quest )
	//|	( keyT_Concept_Quest )
	;

	keyE_Concept_Quest					//	Explicit_Name
		:	
		    anyLETTER_Qq 
		    anyLETTER_Uu 
		    anyLETTER_Ee 
		    anyLETTER_Ss 
		    anyLETTER_Tt 
		;



keyA_Concept_Debug						// 	Keyword 	Each_Name for this Concept  
	:	( keyE_Concept_Debug  ) =>  keyE_Concept_Debug  
	|	( keyB_Concept_Debug  ) =>  keyB_Concept_Debug  
	
	;
	keyB_Concept_Debug					//	Brief_Name
		:
		    anyLETTER_Dd 
		        Letter_b 
		        Letter_g
		;
	keyE_Concept_Debug					//	Explicit_Name
		:	
		    anyLETTER_Dd 
		    anyLETTER_Ee 
		    anyLETTER_Bb 
		    anyLETTER_Uu 
		    anyLETTER_Gg 
		;




// DIGIT_0 DIGIT_1 DIGIT_2 DIGIT_3 DIGIT_4 DIGIT_5 DIGIT_6 DIGIT_7 DIGIT_8 DIGIT_9 
//
// Letter_a Letter_b Letter_c Letter_d Letter_e Letter_f Letter_g Letter_h Letter_i Letter_j Letter_k Letter_l Letter_m  
// Letter_n Letter_o Letter_p Letter_q Letter_r Letter_s Letter_t Letter_u Letter_v Letter_w Letter_x Letter_y Letter_z  
//
// LETTER_A LETTER_B LETTER_C LETTER_D LETTER_E LETTER_F LETTER_G LETTER_H LETTER_I LETTER_J LETTER_K LETTER_L LETTER_M
// LETTER_N LETTER_O LETTER_P LETTER_Q LETTER_R LETTER_S LETTER_T LETTER_U LETTER_V LETTER_W LETTER_X LETTER_Y LETTER_Z 
//
// anyLETTER_Aa anyLETTER_Bb anyLETTER_Cc anyLETTER_Dd anyLETTER_Ee anyLETTER_Ff anyLETTER_Gg anyLETTER_Hh anyLETTER_Ii
// anyLETTER_Jj anyLETTER_Kk anyLETTER_Ll anyLETTER_Mm anyLETTER_Nn anyLETTER_Oo anyLETTER_Pp anyLETTER_Qq anyLETTER_Rr 
// anyLETTER_Ss anyLETTER_Tt anyLETTER_Uu anyLETTER_Vv anyLETTER_Ww anyLETTER_Xx anyLETTER_Yy anyLETTER_Zz 




keyA_Choice_ON					// 	Keyword 	Each_Name for this Concept  
	:	keyE_Choice_ON	 
	;

keyE_Choice_ON					//	Explicit_Name
	:	
	    anyLETTER_Oo    
	    anyLETTER_Nn 
	;


keyA_Choice_OFF					// 	Keyword 	Each_Name for this Concept  
	:	
	    keyE_Choice_OFF	 
	;

keyE_Choice_OFF					//	Explicit_Name
	:	
        anyLETTER_Oo  
        anyLETTER_Ff  
        anyLETTER_Ff
	;



/*





K_INFOTYPE_QUEST_DOCU
	:	'Purpose' |'Question' |'Hypothesis' |'Motivation' 
	;
	

K_INFOTYPE	
	:	'Definition' |'Evidence' |'Speculation' |'Unknown' 
	 	| 'Tutorial' |'Introduction' |'ManualChapter' |'Help' |'FAQ' 
	 	| 'Background' |'Comment' | 'Application' |'Discussion'
	 	| 'Todo' |'ChangeLog' |'Error'  |'Bug' |'Warning' 
	;
	

  

*/

































// DIGIT_0 DIGIT_1 DIGIT_2 DIGIT_3 DIGIT_4 DIGIT_5 DIGIT_6 DIGIT_7 DIGIT_8 DIGIT_9 
//
// Letter_a Letter_b Letter_c Letter_d Letter_e Letter_f Letter_g Letter_h Letter_i Letter_j Letter_k Letter_l Letter_m  
// Letter_n Letter_o Letter_p Letter_q Letter_r Letter_s Letter_t Letter_u Letter_v Letter_w Letter_x Letter_y Letter_z  
//
// LETTER_A LETTER_B LETTER_C LETTER_D LETTER_E LETTER_F LETTER_G LETTER_H LETTER_I LETTER_J LETTER_K LETTER_L LETTER_M
// LETTER_N LETTER_O LETTER_P LETTER_Q LETTER_R LETTER_S LETTER_T LETTER_U LETTER_V LETTER_W LETTER_X LETTER_Y LETTER_Z 
//
// anyLETTER_Aa anyLETTER_Bb anyLETTER_Cc anyLETTER_Dd anyLETTER_Ee anyLETTER_Ff anyLETTER_Gg anyLETTER_Hh anyLETTER_Ii
// anyLETTER_Jj anyLETTER_Kk anyLETTER_Ll anyLETTER_Mm anyLETTER_Nn anyLETTER_Oo anyLETTER_Pp anyLETTER_Qq anyLETTER_Rr 
// anyLETTER_Ss anyLETTER_Tt anyLETTER_Uu anyLETTER_Vv anyLETTER_Ww anyLETTER_Xx anyLETTER_Yy anyLETTER_Zz 



     




////////////////////////////////////////////// Keywords section including BEST_Names for Keywords are above ////////////////////////////
////////////////////////////////////////////// Keywords section including BEST_Names for Keywords are above ////////////////////////////


////  Key Rule about the Lexer: Rules below are processed in Order: take First matching one!
////  That makes it tricky....

	// ANTLR has a lexical filter mode that lets you sift through an input file 
	// looking for certain grammatical structures. The rules are prioritized in 
	// the order specified in case an input construct matches more than a single 
	// rule, with the first rule having the highest priority. The filter proceeds 
	// character-by-character looking for a match among the rules. If no match, 
	// consume that char and try again. The following example, prints found var 
	// foo for every field foo in the input:
	// 
	// lexer grammar FuzzyJava;
	// options {filter=true;}
	// 
	// FIELD  :   TYPE WS name=ID '[]'? WS? (';'|'=')
	//         {System.out.println("found var "+$name.text);}   ;
	// fragment    TYPE :   ID ('.' ID)*     ;
	// fragment ID  :   ('a'..'z'|'A'..'Z'|'_') ('a'..'z'|'A'..'Z'|'_'|'0'..'9')*  ;
	// WS  :   (' '|'\t'|'\n')+   ;
	// Don't forget that you must ignore text in comments, so add another rule:
	// COMMENT   :   '/*' (options {greedy=false;} : . )* '*/'
	//        {System.out.println("found comment "+getText());}   ;
	





 
 
 



// DIGIT_0 DIGIT_1 DIGIT_2 DIGIT_3 DIGIT_4 DIGIT_5 DIGIT_6 DIGIT_7 DIGIT_8 DIGIT_9 
//
// Letter_a Letter_b Letter_c Letter_d Letter_e Letter_f Letter_g Letter_h Letter_i Letter_j Letter_k Letter_l Letter_m  
// Letter_n Letter_o Letter_p Letter_q Letter_r Letter_s Letter_t Letter_u Letter_v Letter_w Letter_x Letter_y Letter_z  
//
// LETTER_A LETTER_B LETTER_C LETTER_D LETTER_E LETTER_F LETTER_G LETTER_H LETTER_I LETTER_J LETTER_K LETTER_L LETTER_M
// LETTER_N LETTER_O LETTER_P LETTER_Q LETTER_R LETTER_S LETTER_T LETTER_U LETTER_V LETTER_W LETTER_X LETTER_Y LETTER_Z 
//
// anyLETTER_Aa anyLETTER_Bb anyLETTER_Cc anyLETTER_Dd anyLETTER_Ee anyLETTER_Ff anyLETTER_Gg anyLETTER_Hh anyLETTER_Ii
// anyLETTER_Jj anyLETTER_Kk anyLETTER_Ll anyLETTER_Mm anyLETTER_Nn anyLETTER_Oo anyLETTER_Pp anyLETTER_Qq anyLETTER_Rr 
// anyLETTER_Ss anyLETTER_Tt anyLETTER_Uu anyLETTER_Vv anyLETTER_Ww anyLETTER_Xx anyLETTER_Yy anyLETTER_Zz 



// TODO :
//  - OKScale
//  - UsualOther_DefaultSpecial = QUDS
//  - Nucleotide parsing including ambiguities

anyBooleanValue  // TODO
    :   DIGIT_0  // BooleanValue_True
    |   DIGIT_1  // BooleanValue_False
    ; 
      


anyDigit_Binary
    :   DIGIT_0  
    |   DIGIT_1  
    ; 
      
      
anyDigit_Quadary
    :   DIGIT_0  
    |   DIGIT_1  
    |   DIGIT_2  
    |   DIGIT_3  
    ; 
      
          
anyDigit_Octal
    :   DIGIT_0  
    |   DIGIT_1  
    |   DIGIT_2  
    |   DIGIT_3  
    |   DIGIT_4  
    |   DIGIT_5  
    |   DIGIT_6  
    |   DIGIT_7  
    ; 

      
anyDigit_HexaDecimal
    :   DIGIT_0  
    |   DIGIT_1  
    |   DIGIT_2  
    |   DIGIT_3  
    |   DIGIT_4  
    |   DIGIT_5  
    |   DIGIT_6  
    |   DIGIT_7  
    |   DIGIT_8  
    |   DIGIT_9 
    |   LETTER_A  // UPPERCASE
    |   LETTER_B  
    |   LETTER_C  
    |   LETTER_D  
    |   LETTER_E  
    |   LETTER_F  
    |   LETTER_G  
    |   LETTER_H     
    |   Letter_a  // Lowercase
    |   Letter_b  
    |   Letter_c  
    |   Letter_d  
    |   Letter_e  
    |   Letter_f  
    |   Letter_g  
    |   Letter_h      
    ; 
    

anyDigit_Decimal_NotZero
    :   DIGIT_1  
    |   DIGIT_2  
    |   DIGIT_3  
    |   DIGIT_4  
    |   DIGIT_5  
    |   DIGIT_6  
    |   DIGIT_7  
    |   DIGIT_8  
    |   DIGIT_9 
    ; 
    
    
anyDigit_Decimal
    :   DIGIT_0  
    |   DIGIT_1  
    |   DIGIT_2  
    |   DIGIT_3  
    |   DIGIT_4  
    |   DIGIT_5  
    |   DIGIT_6  
    |   DIGIT_7  
    |   DIGIT_8  
    |   DIGIT_9 
    ; 

anyDigit_Decimal_Evolvix_Core  
	  :     DIGIT_0  
      |     DIGIT_1  
      |     DIGIT_2  
      |     DIGIT_3  
      |     DIGIT_4  
      |     DIGIT_5  
      |     DIGIT_6  
      |     DIGIT_7  
      |     DIGIT_8  
      |     DIGIT_9 
      ; 



any_Letter_or_Digit_English_Evolvix_Core  
	: 	anyLETTER_UPPERCASE_English_ASCII 
	|	anyLetter_Lowercase_English_ASCII
	|	anyDigit_Decimal_Evolvix_Core
	;

    

anyLETTER   //  =   AnyCase English ASCII = azAZ   
    :   anyLetter_Lowercase_English_ASCII  
    |   anyLETTER_UPPERCASE_English_ASCII  
    ;


any_Letter_English_Evolvix_Core  
    :	anyLETTER_UPPERCASE_English_ASCII 
	|	anyLetter_Lowercase_English_ASCII
	;


anyLETTER_Aa :  LETTER_A | Letter_a ; 
anyLETTER_Bb :  LETTER_B | Letter_b ; 
anyLETTER_Cc :  LETTER_C | Letter_c ; 
anyLETTER_Dd :  LETTER_D | Letter_d ; 
anyLETTER_Ee :  LETTER_E | Letter_e ; 
anyLETTER_Ff :  LETTER_F | Letter_f ; 
anyLETTER_Gg :  LETTER_G | Letter_g ; 
anyLETTER_Hh :  LETTER_H | Letter_h ; 
anyLETTER_Ii :  LETTER_I | Letter_i ; 
anyLETTER_Jj :  LETTER_J | Letter_j ; 
anyLETTER_Kk :  LETTER_K | Letter_k ; 
anyLETTER_Ll :  LETTER_L | Letter_l ; 
anyLETTER_Mm :  LETTER_M | Letter_m ; 
anyLETTER_Nn :  LETTER_N | Letter_n ; 
anyLETTER_Oo :  LETTER_O | Letter_o ; 
anyLETTER_Pp :  LETTER_P | Letter_p ; 
anyLETTER_Qq :  LETTER_Q | Letter_q ; 
anyLETTER_Rr :  LETTER_R | Letter_r ; 
anyLETTER_Ss :  LETTER_S | Letter_s ; 
anyLETTER_Tt :  LETTER_T | Letter_t ; 
anyLETTER_Uu :  LETTER_U | Letter_u ; 
anyLETTER_Vv :  LETTER_V | Letter_v ; 
anyLETTER_Ww :  LETTER_W | Letter_w ; 
anyLETTER_Xx :  LETTER_X | Letter_x ; 
anyLETTER_Yy :  LETTER_Y | Letter_y ; 
anyLETTER_Zz :  LETTER_Z | Letter_z ; 

    
anyLetter_Lowercase_English_ASCII
    :   Letter_a  
    |   Letter_b  
    |   Letter_c  
    |   Letter_d  
    |   Letter_e  
    |   Letter_f  
    |   Letter_g  
    |   Letter_h  
    |   Letter_i  
    |   Letter_j  
    |   Letter_k  
    |   Letter_l  
    |   Letter_m  
    |   Letter_n  
    |   Letter_o  
    |   Letter_p  
    |   Letter_q  
    |   Letter_r  
    |   Letter_s  
    |   Letter_t  
    |   Letter_u  
    |   Letter_v  
    |   Letter_w  
    |   Letter_x  
    |   Letter_y  
    |   Letter_z  
    ;


anyLETTER_UPPERCASE_English_ASCII
    :   LETTER_A  
    |   LETTER_B  
    |   LETTER_C  
    |   LETTER_D  
    |   LETTER_E  
    |   LETTER_F  
    |   LETTER_G  
    |   LETTER_H  
    |   LETTER_I  
    |   LETTER_J  
    |   LETTER_K  
    |   LETTER_L  
    |   LETTER_M  
    |   LETTER_N  
    |   LETTER_O  
    |   LETTER_P  
    |   LETTER_Q  
    |   LETTER_R  
    |   LETTER_S  
    |   LETTER_T  
    |   LETTER_U  
    |   LETTER_V  
    |   LETTER_W  
    |   LETTER_X  
    |   LETTER_Y  
    |   LETTER_Z 
    ;







// ASCII_C_Control_BELL_ALERT_HUMANS               :      FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_C_CHARACTER   ;
ASCII_C_Control_BACKSPACE_DELETE_PREVIOUS_CHAR  :      FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_C_CHARACTER   ;

ASCII_C_Control_HORIZONTAL_TAB                  :      FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_C_CHARACTER   ;
ASCII_C_Control_LINE_FEED                       :      FRAGMENT_CONTROL_LINE_FEED_ASCII_C_CHARACTER   ;
// ASCII_C_Control_VERTICAL_TAB                    :      FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_C_CHARACTER   ;
ASCII_C_Control_FORM_FEED                       :      FRAGMENT_CONTROL_FORM_FEED_ASCII_C_CHARACTER   ;
ASCII_C_Control_CARRIAGE_RETURN                 :      FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_C_CHARACTER   ;
 
 
 
 
 



//  Separator Punctuation
PUNCT_SPACE             :   FRAGMENT_SPACE_ASCII_32                 ; //
PUNCT_COMMA             :   FRAGMENT_COMMA_ASCII_44                 ; //
PUNCT_SEMI_COLON        :   FRAGMENT_SEMI_COLON_ASCII_59            ; //

//  HumanInfoTag    Punctuation
PUNCT_EXCLAMATION_MARK  :   FRAGMENT_EXCLAMATION_MARK_ASCII_33      ; //
PUNCT_TAG_HASH_SIGN     :   FRAGMENT_TAG_HASH_NUMBER_SIGN_ASCII_35  ; //

//  Data Structure Punctuation for nesting, typing, linking 
PUNCT_DOT               :   FRAGMENT_DOT_FULL_STOP_ASCII_46         ; //
PUNCT_COLON             :   FRAGMENT_COLON_ASCII_58                 ; //
PUNCT_AT_SIGN           :   FRAGMENT_AT_SIGN_ASCII_64               ; //
PUNCT_UNDERSCORE        :   FRAGMENT_UNDERSCORE_ASCII_95            ; //

//  Conditional Restrictions Punctuation                             
PUNCT_VERTICAL_SLASH    :   FRAGMENT_VERTICAL_SLASH_ASCII_124       ; //
PUNCT_QUESTION_MARK     :   FRAGMENT_QUESTION_MARK_ASCII_63         ; //
PUNCT_TILDE_SWUNG_DASH  :   FRAGMENT_TILDE_SWUNG_DASH_ASCII_126     ; //

//  Comparison operators Punctuation
PUNCT_EQUALS_SIGN       :   FRAGMENT_EQUALS_SIGN_ASCII_61           ; //
PUNCT_GREATER_THAN_SIGN :   FRAGMENT_GREATER_THAN_SIGN_ASCII_62     ; //
PUNCT_SMALLER_THAN_SIGN :   FRAGMENT_SMALLER_THAN_SIGN_ASCII_60     ; //

// System control and implementation Punctuation
PUNCT_AMPERSAND         :   FRAGMENT_AMPERSAND_ASCII_38             ; //
PUNCT_DOLLAR_SIGN       :   FRAGMENT_DOLLAR_SIGN_ASCII_36           ; //
PUNCT_BACK_QUOTE        :   FRAGMENT_BACK_QUOTE_ACCENT_GRAVE_ASCII_96   ; //
PUNCT_PERCENT           :   FRAGMENT_PERCENT_SIGN_ASCII_37          ; //

// Punctuation for naming synonyms, escaping and quoting
PUNCT_BACKWARD_SLASH                :   FRAGMENT_BACKWARD_SLASH_ASCII_92                ; //
PUNCT_QUOTATION_MARK_DOUBLE_QUOTE   :   FRAGMENT_QUOTATION_MARK_DOUBLE_QUOTE_ASCII_34   ; //
PUNCT_APOSTROPHE_SINGLE_QUOTE       :   FRAGMENT_APOSTROPHE_SINGLE_QUOTE_ASCII_39       ; //

//  Grouping Brackets Punctuation
PUNCT_BRACKET_ROUND_OPENING         :   FRAGMENT_BRACKET_ROUND_OPENING_ASCII_40         ; //
PUNCT_BRACKET_ROUND_CLOSING         :   FRAGMENT_BRACKET_ROUND_CLOSING_ASCII_41         ; //
PUNCT_BRACKET_SQUARE_OPENING        :   FRAGMENT_BRACKET_SQUARE_OPENING_ASCII_91        ; //
PUNCT_BRACKET_SQUARE_CLOSING        :   FRAGMENT_BRACKET_SQUARE_CLOSING_ASCII_93        ; //
PUNCT_BRACKET_CURLY_OPENING         :   FRAGMENT_BRACKET_CURLY_OPENING_ASCII_123        ; //
PUNCT_BRACKET_CURLY_CLOSING         :   FRAGMENT_BRACKET_CURLY_CLOSING_ASCII_125        ; //

//  Arithmetic Operators Punctuation
PUNCT_HYPHEN_MINUS_SIGN             :   FRAGMENT_HYPHEN_MINUS_SIGN_ASCII_45             ; //
PUNCT_PLUS_SIGN                     :   FRAGMENT_PLUS_SIGN_ASCII_43                     ; //
PUNCT_ASTERISK_MULTIPY              :   FRAGMENT_ASTERISK_MULTIPY_ASCII_42              ; //
PUNCT_CARET_CIRCUMFLEX_POWER        :   FRAGMENT_CARET_CIRCUMFLEX_POWER_ASCII_94        ; //
PUNCT_FORWARD_SLASH_DIVISION        :   FRAGMENT_FORWARD_SLASH_DIVISION_ASCII_47        ; //






 
DIGIT_0 :  FRAGMENT_DIGIT_0 ; 
DIGIT_1 :  FRAGMENT_DIGIT_1 ; 
DIGIT_2 :  FRAGMENT_DIGIT_2 ; 
DIGIT_3 :  FRAGMENT_DIGIT_3 ; 
DIGIT_4 :  FRAGMENT_DIGIT_4 ; 
DIGIT_5 :  FRAGMENT_DIGIT_5 ; 
DIGIT_6 :  FRAGMENT_DIGIT_6 ; 
DIGIT_7 :  FRAGMENT_DIGIT_7 ; 
DIGIT_8 :  FRAGMENT_DIGIT_8 ; 
DIGIT_9 :  FRAGMENT_DIGIT_9 ; 


 
 






LETTER_A :  FRAGMENT_LETTER_UPPERCASE_A ; 
LETTER_B :  FRAGMENT_LETTER_UPPERCASE_B ; 
LETTER_C :  FRAGMENT_LETTER_UPPERCASE_C ; 
LETTER_D :  FRAGMENT_LETTER_UPPERCASE_D ; 
LETTER_E :  FRAGMENT_LETTER_UPPERCASE_E ; 
LETTER_F :  FRAGMENT_LETTER_UPPERCASE_F ; 
LETTER_G :  FRAGMENT_LETTER_UPPERCASE_G ; 
LETTER_H :  FRAGMENT_LETTER_UPPERCASE_H ; 
LETTER_I :  FRAGMENT_LETTER_UPPERCASE_I ; 
LETTER_J :  FRAGMENT_LETTER_UPPERCASE_J ; 
LETTER_K :  FRAGMENT_LETTER_UPPERCASE_K ; 
LETTER_L :  FRAGMENT_LETTER_UPPERCASE_L ; 
LETTER_M :  FRAGMENT_LETTER_UPPERCASE_M ; 
LETTER_N :  FRAGMENT_LETTER_UPPERCASE_N ; 
LETTER_O :  FRAGMENT_LETTER_UPPERCASE_O ; 
LETTER_P :  FRAGMENT_LETTER_UPPERCASE_P ; 
LETTER_Q :  FRAGMENT_LETTER_UPPERCASE_Q ; 
LETTER_R :  FRAGMENT_LETTER_UPPERCASE_R ; 
LETTER_S :  FRAGMENT_LETTER_UPPERCASE_S ; 
LETTER_T :  FRAGMENT_LETTER_UPPERCASE_T ; 
LETTER_U :  FRAGMENT_LETTER_UPPERCASE_U ; 
LETTER_V :  FRAGMENT_LETTER_UPPERCASE_V ; 
LETTER_W :  FRAGMENT_LETTER_UPPERCASE_W ; 
LETTER_X :  FRAGMENT_LETTER_UPPERCASE_X ; 
LETTER_Y :  FRAGMENT_LETTER_UPPERCASE_Y ; 
LETTER_Z :  FRAGMENT_LETTER_UPPERCASE_Z ; 


Letter_a :  FRAGMENT_LETTER_Lowercase_a ; 
Letter_b :  FRAGMENT_LETTER_Lowercase_b ; 
Letter_c :  FRAGMENT_LETTER_Lowercase_c ; 
Letter_d :  FRAGMENT_LETTER_Lowercase_d ; 
Letter_e :  FRAGMENT_LETTER_Lowercase_e ; 
Letter_f :  FRAGMENT_LETTER_Lowercase_f ; 
Letter_g :  FRAGMENT_LETTER_Lowercase_g ; 
Letter_h :  FRAGMENT_LETTER_Lowercase_h ; 
Letter_i :  FRAGMENT_LETTER_Lowercase_i ; 
Letter_j :  FRAGMENT_LETTER_Lowercase_j ; 
Letter_k :  FRAGMENT_LETTER_Lowercase_k ; 
Letter_l :  FRAGMENT_LETTER_Lowercase_l ; 
Letter_m :  FRAGMENT_LETTER_Lowercase_m ; 
Letter_n :  FRAGMENT_LETTER_Lowercase_n ; 
Letter_o :  FRAGMENT_LETTER_Lowercase_o ; 
Letter_p :  FRAGMENT_LETTER_Lowercase_p ; 
Letter_q :  FRAGMENT_LETTER_Lowercase_q ; 
Letter_r :  FRAGMENT_LETTER_Lowercase_r ; 
Letter_s :  FRAGMENT_LETTER_Lowercase_s ; 
Letter_t :  FRAGMENT_LETTER_Lowercase_t ; 
Letter_u :  FRAGMENT_LETTER_Lowercase_u ; 
Letter_v :  FRAGMENT_LETTER_Lowercase_v ; 
Letter_w :  FRAGMENT_LETTER_Lowercase_w ; 
Letter_x :  FRAGMENT_LETTER_Lowercase_x ; 
Letter_y :  FRAGMENT_LETTER_Lowercase_y ; 
Letter_z :  FRAGMENT_LETTER_Lowercase_z ; 



 
 
 
 
 
 

///////////////////// FRAGMENTS   //////////////////////////////////////////////
///////////////////// FRAGMENTS   //////////////////////////////////////////////

///////////////////// Punctuation //////////////////////////////////////////////

        //  Separator Punctuation
            fragment FRAGMENT_SPACE_ASCII_32	 		            : ' '  ;
            fragment FRAGMENT_COMMA_ASCII_44	 		            : ','  ;
            fragment FRAGMENT_SEMI_COLON_ASCII_59	 		        : ';'  ;

        //  HumanInfoTag    Punctuation
            fragment FRAGMENT_EXCLAMATION_MARK_ASCII_33	            : '!'  ;
            fragment FRAGMENT_TAG_HASH_NUMBER_SIGN_ASCII_35	 		: '#'  ;

        //  Data Structure Punctuation for nesting, typing, linking 
            fragment FRAGMENT_DOT_FULL_STOP_ASCII_46	 		    : '.'  ;
            fragment FRAGMENT_COLON_ASCII_58	 		            : ':'  ;
            fragment FRAGMENT_AT_SIGN_ASCII_64	 		            : '@'  ;
            fragment FRAGMENT_UNDERSCORE_ASCII_95	 	            : '_'  ;

        //  Conditional Restrictions Punctuation                                //  (or set operators?)
            fragment FRAGMENT_VERTICAL_SLASH_ASCII_124	 	        : '|'  ;    //  use crisp criteria from materialistic sets (abstract, network, arrays)
            fragment FRAGMENT_QUESTION_MARK_ASCII_63	 		    : '?'  ;    //  use crisp criteria from category functions (traits) (abstract, network, arrays)
            fragment FRAGMENT_TILDE_SWUNG_DASH_ASCII_126	 	    : '~'  ;    //  use fuzzy / probabilistic criteria for deciding logic questions (fuzzy logic + distribution calculus)

        //  Comparison operators Punctuation
            fragment FRAGMENT_EQUALS_SIGN_ASCII_61	 		        : '='  ;
            fragment FRAGMENT_GREATER_THAN_SIGN_ASCII_62 	        : '>'  ;
            fragment FRAGMENT_SMALLER_THAN_SIGN_ASCII_60	 	    : '<'  ;

        // System control and implementation Punctuation
            fragment FRAGMENT_AMPERSAND_ASCII_38	 	            : '&'  ;
            fragment FRAGMENT_DOLLAR_SIGN_ASCII_36	 		        : '$'  ;
            fragment FRAGMENT_BACK_QUOTE_ACCENT_GRAVE_ASCII_96 	    : '`'  ;
            fragment FRAGMENT_PERCENT_SIGN_ASCII_37	 		        : '%'  ;

        // Punctuation for naming synonyms, escaping and quoting
            fragment FRAGMENT_BACKWARD_SLASH_ASCII_92	 	        : '\\' ;
            fragment FRAGMENT_QUOTATION_MARK_DOUBLE_QUOTE_ASCII_34  : '"'  ;
            fragment FRAGMENT_APOSTROPHE_SINGLE_QUOTE_ASCII_39	    : '\'' ;

        //  Grouping Brackets Punctuation
            fragment FRAGMENT_BRACKET_ROUND_OPENING_ASCII_40	    : '('  ;
            fragment FRAGMENT_BRACKET_ROUND_CLOSING_ASCII_41	    : ')'  ;
            fragment FRAGMENT_BRACKET_SQUARE_OPENING_ASCII_91	    : '['  ;
            fragment FRAGMENT_BRACKET_SQUARE_CLOSING_ASCII_93	    : ']'  ;
            fragment FRAGMENT_BRACKET_CURLY_OPENING_ASCII_123	    : '{'  ;
            fragment FRAGMENT_BRACKET_CURLY_CLOSING_ASCII_125	    : '}'  ;

        //  Arithmetic Operators Punctuation
            fragment FRAGMENT_HYPHEN_MINUS_SIGN_ASCII_45	 	    : '-'  ;
            fragment FRAGMENT_PLUS_SIGN_ASCII_43	 		        : '+'  ;
            fragment FRAGMENT_ASTERISK_MULTIPY_ASCII_42	 	        : '*'  ;
            fragment FRAGMENT_CARET_CIRCUMFLEX_POWER_ASCII_94       : '^'  ;
            fragment FRAGMENT_FORWARD_SLASH_DIVISION_ASCII_47       : '/'  ;





            fragment FRAGMENT_DIGIT_0  :	'0' ;
            fragment FRAGMENT_DIGIT_1  :	'1' ;
            fragment FRAGMENT_DIGIT_2  :	'2' ;
            fragment FRAGMENT_DIGIT_3  :	'3' ;
            fragment FRAGMENT_DIGIT_4  :	'4' ;
            fragment FRAGMENT_DIGIT_5  :	'5' ;
            fragment FRAGMENT_DIGIT_6  :	'6' ;
            fragment FRAGMENT_DIGIT_7  :	'7' ;
            fragment FRAGMENT_DIGIT_8  :	'8' ;
            fragment FRAGMENT_DIGIT_9  :	'9' ;



            fragment FRAGMENT_LETTER_Lowercase_a  :	'a' ;
            fragment FRAGMENT_LETTER_Lowercase_b  :	'b' ;
            fragment FRAGMENT_LETTER_Lowercase_c  :	'c' ;
            fragment FRAGMENT_LETTER_Lowercase_d  :	'd' ;
            fragment FRAGMENT_LETTER_Lowercase_e  :	'e' ;
            fragment FRAGMENT_LETTER_Lowercase_f  :	'f' ;
            fragment FRAGMENT_LETTER_Lowercase_g  :	'g' ;
            fragment FRAGMENT_LETTER_Lowercase_h  :	'h' ;
            fragment FRAGMENT_LETTER_Lowercase_i  :	'i' ;
            fragment FRAGMENT_LETTER_Lowercase_j  :	'j' ;
            fragment FRAGMENT_LETTER_Lowercase_k  :	'k' ;
            fragment FRAGMENT_LETTER_Lowercase_l  :	'l' ;
            fragment FRAGMENT_LETTER_Lowercase_m  :	'm' ;
            fragment FRAGMENT_LETTER_Lowercase_n  :	'n' ;
            fragment FRAGMENT_LETTER_Lowercase_o  :	'o' ;
            fragment FRAGMENT_LETTER_Lowercase_p  :	'p' ;
            fragment FRAGMENT_LETTER_Lowercase_q  :	'q' ;
            fragment FRAGMENT_LETTER_Lowercase_r  :	'r' ;
            fragment FRAGMENT_LETTER_Lowercase_s  :	's' ;
            fragment FRAGMENT_LETTER_Lowercase_t  :	't' ;
            fragment FRAGMENT_LETTER_Lowercase_u  :	'u' ;
            fragment FRAGMENT_LETTER_Lowercase_v  :	'v' ;
            fragment FRAGMENT_LETTER_Lowercase_w  :	'w' ;
            fragment FRAGMENT_LETTER_Lowercase_x  :	'x' ;
            fragment FRAGMENT_LETTER_Lowercase_y  :	'y' ;
            fragment FRAGMENT_LETTER_Lowercase_z  :	'z' ;



            fragment FRAGMENT_LETTER_UPPERCASE_A  :	'A' ;
            fragment FRAGMENT_LETTER_UPPERCASE_B  :	'B' ;
            fragment FRAGMENT_LETTER_UPPERCASE_C  :	'C' ;
            fragment FRAGMENT_LETTER_UPPERCASE_D  :	'D' ;
            fragment FRAGMENT_LETTER_UPPERCASE_E  :	'E' ;
            fragment FRAGMENT_LETTER_UPPERCASE_F  :	'F' ;
            fragment FRAGMENT_LETTER_UPPERCASE_G  :	'G' ;
            fragment FRAGMENT_LETTER_UPPERCASE_H  :	'H' ;
            fragment FRAGMENT_LETTER_UPPERCASE_I  :	'I' ;
            fragment FRAGMENT_LETTER_UPPERCASE_J  :	'J' ;
            fragment FRAGMENT_LETTER_UPPERCASE_K  :	'K' ;
            fragment FRAGMENT_LETTER_UPPERCASE_L  :	'L' ;
            fragment FRAGMENT_LETTER_UPPERCASE_M  :	'M' ;
            fragment FRAGMENT_LETTER_UPPERCASE_N  :	'N' ;
            fragment FRAGMENT_LETTER_UPPERCASE_O  :	'O' ;
            fragment FRAGMENT_LETTER_UPPERCASE_P  :	'P' ;
            fragment FRAGMENT_LETTER_UPPERCASE_Q  :	'Q' ;
            fragment FRAGMENT_LETTER_UPPERCASE_R  :	'R' ;
            fragment FRAGMENT_LETTER_UPPERCASE_S  :	'S' ;
            fragment FRAGMENT_LETTER_UPPERCASE_T  :	'T' ;
            fragment FRAGMENT_LETTER_UPPERCASE_U  :	'U' ;
            fragment FRAGMENT_LETTER_UPPERCASE_V  :	'V' ;
            fragment FRAGMENT_LETTER_UPPERCASE_W  :	'W' ;
            fragment FRAGMENT_LETTER_UPPERCASE_X  :	'X' ;
            fragment FRAGMENT_LETTER_UPPERCASE_Y  :	'Y' ;
            fragment FRAGMENT_LETTER_UPPERCASE_Z  :	'Z' ;


 
 
        
        


    
   // fragment FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS     
   //     :     // '\\'   this did not seem to work!    e.g. prefix for the t in: \t tab etc. 
        
   //     ;

			
		    	fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_SYMBOL_NAME :      'BEL'       ; //   
			    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_UNICODE_HEX :      '07'        ; //  
			    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_UNICODE_DEC :      '07'        ; //  
			    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_C_CHARACTER :      '\a'         ; //  
			    
    
    
    
    
    
    

    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_SYMBOL_NAME :      'BS'        ; //   
    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_UNICODE_HEX :      '08'        ; //  
    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_UNICODE_DEC :      '08'        ; //  
    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_C_CHARACTER :      '\b'         ; //  

    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_SYMBOL_NAME :      'HT'        ; //   
    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_UNICODE_HEX :      '09'        ; //  
    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_UNICODE_DEC :      '09'        ; //  
    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_C_CHARACTER :      '\t'         ; // 

    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_SYMBOL_NAME :      'LF'         ; //   
    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_UNICODE_HEX :     ('0A' | '0a') ; //  
    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_UNICODE_DEC :      '10'         ; //  
    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_C_CHARACTER :      '\n'          ; //  

			    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_SYMBOL_NAME :      'VT'         ; //   
			    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_UNICODE_HEX :     ('0B' | '0b') ; //  
			    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_UNICODE_DEC :      '11'         ; //  
			    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_C_CHARACTER :      '\v'          ; // 

    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_SYMBOL_NAME :      'FF'         ; //   
    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_UNICODE_HEX :     ('0C' | '0c') ; //  
    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_UNICODE_DEC :      '12'         ; //  
    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_C_CHARACTER :      '\f'          ; // 

    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_SYMBOL_NAME :      'CR'         ; //   
    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_UNICODE_HEX :     ('0D' | '0d') ; //  
    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_UNICODE_DEC :      '13'         ; //  
    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_C_CHARACTER :      '\r'          ; // 





            //   For Evolvix encodings follow the C standard:
            //   See table in : 
            //      https://en.wikipedia.org/wiki/Escape_sequences_in_C
            //      http://en.cppreference.com/w/cpp/language/escape
            //   
            //   Escape sequence 	Hex value in ASCII 	Character represented
            //   \a 	            07 	                Alert (Beep, Bell)      (added in C89) 
            //   \b 	            08 	                Backspace
            //   \f 	            0C 		            Formfeed
            //   \n 	            0A 		            Newline (Line Feed);    see notes in wikipedia: is 1 byte in C translated only into two once actually printed.
            //   \r 	            0D 		            Carriage Return
            //   \t 	            09 		            Horizontal Tab
            //   \v 	            0B 		            Vertical Tab
            //   \\ 	            5C 		            Backslash
            //   \' 	            27 		            Single quotation mark
            //   \" 	            22 		            Double quotation mark
                
                        //   Reserve for future use in Evolvix
                        //   \e          note2  1B 	                Escape character (some character sets)      CAREFUL WITH THIS ONE: MAYBE USE FOR EVOLVIX SPECIAL?
                        //   \E                 ??                  Future use in Evolvix reserved
                        //
                                //   DEPRECATED for Evolvix:
                                //   \? 	            3F 		            (= NOT IN EVOLVIX: WHAT IS THE POINT?) Question mark           (used to avoid trigraphs)
                                //   \nnn        note1  any 	            OCTAL (= NOT IN EVOLVIX: WHAT IS THE POINT?) The byte whose numerical value is given by nnn 
                                //                                          interpreted as an octal number \0 is also easily represented as \x00 (and arguably should not be that short anyway)
                
                                //   NOT UTF-8 compatible ==> do not allow in E sources:
                                //   These are flexible, but may be dangerous: entering \x00 equivalents will lead to premature NULL termination! ===> UTF8 may be MUCH better (only allow in strings for now...)
                                //   \xhh… 	            any 	            The byte whose numerical value is given by hh… interpreted as a hexadecimal number (= IN EVOLVIX ALLOW 2 HEX DIGITS ONLY) = 8 bit only
                                //   \Uhhhhhhhh  note3 	none 	            Unicode code point where h is a hexadecimal digit   (= 8 HEX DIGITS ONLY) = 32 bit
                                //   \uhhhh      note4  none 	            Unicode code point below 10000 hexadecimal          (= 4 HEX DIGITS ONLY) = 16 bit
                                //
                                //   
                                //       Note 1.^ There may be one, two, or three octal numerals n present; see the Notes section in wikipedia.
                                //       Note 2.^ Common non-standard code; see the Notes section in wikipedia.
                                //       Note 3.^ \U takes 8 hexadecimal digits h; see the Notes section in wikipedia.
                                //       Note 4.^ \u takes 4 hexadecimal digits h; see the Notes section in wikipedia. 

        // Conclusions:
        // What we need for Evolvix to be able to parse everything is this:
        //  - NO special introductory byte for unicode UTF8 introduction; unix, posix etc are supposed to 
        //    use LOCALE to know that this file is unicode encoded. Tell the C code this by  
        //    calling all string handling file locales at intro (see libutf8 info, et al. intros)
        //  - the base texts are of Type Text7bit = 7bit ASCII that are NUL terminated  
        //    (ONLY 1 NUL at the END, not inbetween from non-UTF8 encodings) and recognize  
        //    the following escapes:
        //  - the escaped characters above as in C standard 
        //  - some way of allowing for UTF8 sequences (=Text8bit) in the corresponding contexts (e.g. "...."= 8bit UTF8 text by default!)
        
        
        
        
        
        
        
        






  
        
////////////////////////////////////////////////////// ASCII CONTROL TREASURES STORED FOR LATER START /////////////////////////    
        
        
   fragment FRAGMENT_CONTROL_NULL_CHARACTER_ASCII_SYMBOL_NAME :      'NULL'        ; //   
   fragment FRAGMENT_CONTROL_NULL_CHARACTER_ASCII_UNICODE_HEX :      '00'        ; //  
   fragment FRAGMENT_CONTROL_NULL_CHARACTER_ASCII_UNICODE_DEC :      '00'        ; //  
   fragment FRAGMENT_CONTROL_NULL_CHARACTER_ASCII_UNICODE_OCT :      '0'        ; //  
// fragment FRAGMENT_CONTROL_NULL_CHARACTER_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_START_OF_HEADER_ASCII_SYMBOL_NAME :      'SOH'        ; //   
   fragment FRAGMENT_CONTROL_START_OF_HEADER_ASCII_UNICODE_HEX :      '01'        ; //  
   fragment FRAGMENT_CONTROL_START_OF_HEADER_ASCII_UNICODE_DEC :      '01'        ; //  
   fragment FRAGMENT_CONTROL_START_OF_HEADER_ASCII_UNICODE_OCT :      '1'        ; //  
// fragment FRAGMENT_CONTROL_START_OF_HEADER_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_START_OF_TEXT_ASCII_SYMBOL_NAME :      'STX'        ; //   
   fragment FRAGMENT_CONTROL_START_OF_TEXT_ASCII_UNICODE_HEX :      '02'        ; //  
   fragment FRAGMENT_CONTROL_START_OF_TEXT_ASCII_UNICODE_DEC :      '02'        ; //  
   fragment FRAGMENT_CONTROL_START_OF_TEXT_ASCII_UNICODE_OCT :      '2'        ; //  
// fragment FRAGMENT_CONTROL_START_OF_TEXT_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_END_OF_TEXT_ASCII_SYMBOL_NAME :      'ETX'        ; //   
   fragment FRAGMENT_CONTROL_END_OF_TEXT_ASCII_UNICODE_HEX :      '03'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_TEXT_ASCII_UNICODE_DEC :      '03'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_TEXT_ASCII_UNICODE_OCT :      '3'        ; //  
// fragment FRAGMENT_CONTROL_END_OF_TEXT_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_ASCII_SYMBOL_NAME :      'EOT'        ; //   
   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_ASCII_UNICODE_HEX :      '04'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_ASCII_UNICODE_DEC :      '04'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_ASCII_UNICODE_OCT :      '4'        ; //  
// fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_ENQUIRY_ASCII_SYMBOL_NAME :      'ENQ'        ; //   
   fragment FRAGMENT_CONTROL_ENQUIRY_ASCII_UNICODE_HEX :      '05'        ; //  
   fragment FRAGMENT_CONTROL_ENQUIRY_ASCII_UNICODE_DEC :      '05'        ; //  
   fragment FRAGMENT_CONTROL_ENQUIRY_ASCII_UNICODE_OCT :      '5'        ; //  
// fragment FRAGMENT_CONTROL_ENQUIRY_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_ACKNOWLEDGE_ASCII_SYMBOL_NAME :      'ACK'        ; //   
   fragment FRAGMENT_CONTROL_ACKNOWLEDGE_ASCII_UNICODE_HEX :      '06'        ; //  
   fragment FRAGMENT_CONTROL_ACKNOWLEDGE_ASCII_UNICODE_DEC :      '06'        ; //  
   fragment FRAGMENT_CONTROL_ACKNOWLEDGE_ASCII_UNICODE_OCT :      '6'        ; //  
// fragment FRAGMENT_CONTROL_ACKNOWLEDGE_ASCII_C_CHARACTER :      ''          ; //  not available        
        
        
        
        
        
        
        
        
        
        
   fragment FRAGMENT_CONTROL_SHIFT_OUT_ASCII_SYMBOL_NAME :      'SO'        ; //   
   fragment FRAGMENT_CONTROL_SHIFT_OUT_ASCII_UNICODE_HEX :     ('0E' | '0e') ; //  
   fragment FRAGMENT_CONTROL_SHIFT_OUT_ASCII_UNICODE_DEC :      '14'         ; //  
   fragment FRAGMENT_CONTROL_SHIFT_OUT_ASCII_UNICODE_OCT :      '16'         ; //  
// fragment FRAGMENT_CONTROL_SHIFT_OUT_ASCII_C_CHARACTER :      ''           ; //  not available
 
   fragment FRAGMENT_CONTROL_SHIFT_IN_ASCII_SYMBOL_NAME :      'SI'        ; //   
   fragment FRAGMENT_CONTROL_SHIFT_IN_ASCII_UNICODE_HEX :     ('0F' | '0f') ; //  
   fragment FRAGMENT_CONTROL_SHIFT_IN_ASCII_UNICODE_DEC :      '15'         ; //  
   fragment FRAGMENT_CONTROL_SHIFT_IN_ASCII_UNICODE_OCT :      '17'         ; //  
// fragment FRAGMENT_CONTROL_SHIFT_IN_ASCII_C_CHARACTER :      ''           ; //  not available
 
   fragment FRAGMENT_CONTROL_DATA_LINK_ESCAPE_ASCII_SYMBOL_NAME :      'DLE'        ; //   
   fragment FRAGMENT_CONTROL_DATA_LINK_ESCAPE_ASCII_UNICODE_HEX :      '10'        ; //  
   fragment FRAGMENT_CONTROL_DATA_LINK_ESCAPE_ASCII_UNICODE_DEC :      '16'        ; //  
   fragment FRAGMENT_CONTROL_DATA_LINK_ESCAPE_ASCII_UNICODE_OCT :      '20'        ; //  
// fragment FRAGMENT_CONTROL_DATA_LINK_ESCAPE_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_1_ASCII_SYMBOL_NAME :      'DC1'        ; //   
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_1_ASCII_UNICODE_HEX :      '11'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_1_ASCII_UNICODE_DEC :      '17'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_1_ASCII_UNICODE_OCT :      '21'        ; //  
// fragment FRAGMENT_CONTROL_DEVICE_CONTROL_1_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_2_ASCII_SYMBOL_NAME :      'DC2'        ; //   
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_2_ASCII_UNICODE_HEX :      '12'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_2_ASCII_UNICODE_DEC :      '18'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_2_ASCII_UNICODE_OCT :      '22'        ; //  
// fragment FRAGMENT_CONTROL_DEVICE_CONTROL_2_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_3_ASCII_SYMBOL_NAME :      'DC3'        ; //   
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_3_ASCII_UNICODE_HEX :      '13'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_3_ASCII_UNICODE_DEC :      '19'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_3_ASCII_UNICODE_OCT :      '23'        ; //  
// fragment FRAGMENT_CONTROL_DEVICE_CONTROL_3_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_4_ASCII_SYMBOL_NAME :      'DC4'        ; //   
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_4_ASCII_UNICODE_HEX :      '14'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_4_ASCII_UNICODE_DEC :      '20'        ; //  
   fragment FRAGMENT_CONTROL_DEVICE_CONTROL_4_ASCII_UNICODE_OCT :      '24'        ; //  
// fragment FRAGMENT_CONTROL_DEVICE_CONTROL_4_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_NAK_NEGATIVE_ACKNOWLEDGE_ASCII_SYMBOL_NAME :      'NAK'        ; //   
   fragment FRAGMENT_CONTROL_NAK_NEGATIVE_ACKNOWLEDGE_ASCII_UNICODE_HEX :      '15'        ; //  
   fragment FRAGMENT_CONTROL_NAK_NEGATIVE_ACKNOWLEDGE_ASCII_UNICODE_DEC :      '21'        ; //  
   fragment FRAGMENT_CONTROL_NAK_NEGATIVE_ACKNOWLEDGE_ASCII_UNICODE_OCT :      '25'        ; //  
// fragment FRAGMENT_CONTROL_NAK_NEGATIVE_ACKNOWLEDGE_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_SYNCHRONOUS_IDLE_ASCII_SYMBOL_NAME :      'SYN'        ; //   
   fragment FRAGMENT_CONTROL_SYNCHRONOUS_IDLE_ASCII_UNICODE_HEX :      '16'        ; //  
   fragment FRAGMENT_CONTROL_SYNCHRONOUS_IDLE_ASCII_UNICODE_DEC :      '22'        ; //  
   fragment FRAGMENT_CONTROL_SYNCHRONOUS_IDLE_ASCII_UNICODE_OCT :      '26'        ; //  
// fragment FRAGMENT_CONTROL_SYNCHRONOUS_IDLE_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_BLOCK_ASCII_SYMBOL_NAME :      'ETB'        ; //   
   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_BLOCK_ASCII_UNICODE_HEX :      '17'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_BLOCK_ASCII_UNICODE_DEC :      '23'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_TRANSMISSION_BLOCK_ASCII_UNICODE_OCT :      '27'        ; //  
// fragment FRAGMENT_CONTROL_END_OF_MEDIUM_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_CANCEL_SIGN_ASCII_SYMBOL_NAME :      'CAN'        ; //   
   fragment FRAGMENT_CONTROL_CANCEL_SIGN_ASCII_UNICODE_HEX :      '18'        ; //  
   fragment FRAGMENT_CONTROL_CANCEL_SIGN_ASCII_UNICODE_DEC :      '24'        ; //  
   fragment FRAGMENT_CONTROL_CANCEL_SIGN_ASCII_UNICODE_OCT :      '30'        ; //  
// fragment FRAGMENT_CONTROL_CANCEL_SIGN_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_END_OF_MEDIUM_ASCII_SYMBOL_NAME :      'EM'        ; //   
   fragment FRAGMENT_CONTROL_END_OF_MEDIUM_ASCII_UNICODE_HEX :      '19'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_MEDIUM_ASCII_UNICODE_DEC :      '25'        ; //  
   fragment FRAGMENT_CONTROL_END_OF_MEDIUM_ASCII_UNICODE_OCT :      '31'        ; //  
// fragment FRAGMENT_CONTROL_END_OF_MEDIUM_ASCII_C_CHARACTER :      ''          ; //  not available

   fragment FRAGMENT_CONTROL_SUBSTITUTE_ASCII_SYMBOL_NAME :      'SUB'        ; //   
   fragment FRAGMENT_CONTROL_SUBSTITUTE_ASCII_UNICODE_HEX :     ('1A' | '1a') ; //  
   fragment FRAGMENT_CONTROL_SUBSTITUTE_ASCII_UNICODE_DEC :      '26'         ; //  
   fragment FRAGMENT_CONTROL_SUBSTITUTE_ASCII_UNICODE_OCT :      '32'         ; //  
// fragment FRAGMENT_CONTROL_SUBSTITUTE_ASCII_C_CHARACTER :      ''           ; //  not available

   fragment FRAGMENT_CONTROL_ESCAPE_SYMBOL_ASCII_SYMBOL_NAME :      'ESC'        ; //   
   fragment FRAGMENT_CONTROL_ESCAPE_SYMBOL_ASCII_UNICODE_HEX :     ('1B' | '1b') ; //  
   fragment FRAGMENT_CONTROL_ESCAPE_SYMBOL_ASCII_UNICODE_DEC :      '27'         ; //  
   fragment FRAGMENT_CONTROL_ESCAPE_SYMBOL_ASCII_UNICODE_OCT :      '33'         ; //  
// fragment FRAGMENT_CONTROL_ESCAPE_SYMBOL_ASCII_C_CHARACTER :      ''           ; //  not available

   fragment FRAGMENT_CONTROL_FILE_SEPARATOR_ASCII_SYMBOL_NAME :      'FS'         ; //   
   fragment FRAGMENT_CONTROL_FILE_SEPARATOR_ASCII_UNICODE_HEX :     ('1C' | '1c') ; //  
   fragment FRAGMENT_CONTROL_FILE_SEPARATOR_ASCII_UNICODE_DEC :      '28'         ; //  
   fragment FRAGMENT_CONTROL_FILE_SEPARATOR_ASCII_UNICODE_OCT :      '34'         ; //  
// fragment FRAGMENT_CONTROL_FILE_SEPARATOR_ASCII_C_CHARACTER :      ''           ; //  not available

   fragment FRAGMENT_CONTROL_GROUP_SEPARATOR_ASCII_SYMBOL_NAME :      'GS'         ; //   
   fragment FRAGMENT_CONTROL_GROUP_SEPARATOR_ASCII_UNICODE_HEX :     ('1D' | '1d') ; //  
   fragment FRAGMENT_CONTROL_GROUP_SEPARATOR_ASCII_UNICODE_DEC :      '29'         ; //  
   fragment FRAGMENT_CONTROL_GROUP_SEPARATOR_ASCII_UNICODE_OCT :      '35'         ; //  
// fragment FRAGMENT_CONTROL_GROUP_SEPARATOR_ASCII_C_CHARACTER :      ''           ; //  not available

   fragment FRAGMENT_CONTROL_RECORD_SEPARATOR_ASCII_SYMBOL_NAME :      'RS'         ; //   
   fragment FRAGMENT_CONTROL_RECORD_SEPARATOR_ASCII_UNICODE_HEX :     ('1E' | '1e') ; //  
   fragment FRAGMENT_CONTROL_RECORD_SEPARATOR_ASCII_UNICODE_DEC :      '30'         ; //  
   fragment FRAGMENT_CONTROL_RECORD_SEPARATOR_ASCII_UNICODE_OCT :      '36'         ; //  
// fragment FRAGMENT_CONTROL_RECORD_SEPARATOR_ASCII_C_CHARACTER :      ''           ; //  not available

   fragment FRAGMENT_CONTROL_UNIT_SEPARATOR_ASCII_SYMBOL_NAME :      'US'         ; //   
   fragment FRAGMENT_CONTROL_UNIT_SEPARATOR_ASCII_UNICODE_HEX :     ('1F' | '1f') ; //  
   fragment FRAGMENT_CONTROL_UNIT_SEPARATOR_ASCII_UNICODE_DEC :      '31'         ; //  
   fragment FRAGMENT_CONTROL_UNIT_SEPARATOR_ASCII_UNICODE_OCT :      '37'        ; //  
// fragment FRAGMENT_CONTROL_UNIT_SEPARATOR_ASCII_C_CHARACTER :      ''           ; //  not available


   fragment FRAGMENT_CONTROL_DELETE_NEXT_CHAR_ASCII_SYMBOL_NAME :      'DEL'        ; //   
   fragment FRAGMENT_CONTROL_DELETE_NEXT_CHAR_ASCII_UNICODE_HEX :     ('7F' | '7f') ; //  
   fragment FRAGMENT_CONTROL_DELETE_NEXT_CHAR_ASCII_UNICODE_DEC :      '127'        ; //  
   fragment FRAGMENT_CONTROL_DELETE_NEXT_CHAR_ASCII_UNICODE_OCT :      '177'        ; //  
// fragment FRAGMENT_CONTROL_DELETE_NEXT_CHAR_ASCII_C_CHARACTER :      ''           ; //  not available

         
        
        
        


////////////////////////////////////////////////////// ASCII CONTROL TREASURES STORED FOR LATER START /////////////////////////    
        


            //           Direct defs in case they are needed 
            // 
            //                     //  Separator Punctuation
            //                     PUNCT_SPACE_ASCII_32	 		            : ' '  ;
            //                     PUNCT_COMMA_ASCII_44	 		            : ','  ;
            //                     PUNCT_SEMI_COLON_ASCII_59	 		        : ';'  ;
            // 
            //                     //  HumanInfoTag    Punctuation
            //                     PUNCT_EXCLAMATION_MARK_ASCII_33	            : '!'  ;
            //                     PUNCT_TAG_HASH_NUMBER_SIGN_ASCII_35	 		: '#'  ;
            // 
            // 
            // 
            //                     //  Data Structure Punctuation for nesting, typing, linking 
            //                     PUNCT_DOT_FULL_STOP_ASCII_46	 		    : '.'  ;
            //                     PUNCT_COLON_ASCII_58	 		            : ':'  ;
            //                     PUNCT_AT_SIGN_ASCII_64	 		            : '@'  ;
            //                     PUNCT_UNDERSCORE_ASCII_95	 	            : '_'  ;
            // 
            // 
            //                     //  Conditional Restrictions Punctuation                                //  (or set operators?)
            //                     PUNCT_VERTICAL_SLASH_ASCII_124	 	        : '|'  ;    //  use crisp criteria from materialistic sets (abstract, network, arrays)
            //                     PUNCT_QUESTION_MARK_ASCII_63	 		    : '?'  ;    //  use crisp criteria from category functions (traits) (abstract, network, arrays)
            //                     PUNCT_TILDE_SWUNG_DASH_ASCII_126	 	    : '~'  ;    //  use fuzzy / probabilistic criteria for deciding logic questions (fuzzy logic + distribution calculus)
            // 
            // 
            //                     //  Grouping Brackets Punctuation
            //                     PUNCT_BRACKET_ROUND_OPENING_ASCII_40	    : '('  ;
            //                     PUNCT_BRACKET_ROUND_CLOSING_ASCII_41	    : ')'  ;
            //                     PUNCT_BRACKET_SQUARE_OPENING_ASCII_91	    : '['  ;
            //                     PUNCT_BRACKET_SQUARE_CLOSING_ASCII_93	    : ']'  ;
            //                     PUNCT_BRACKET_CURLY_OPENING_ASCII_123	    : '{'  ;
            //                     PUNCT_BRACKET_CURLY_CLOSING_ASCII_125	    : '}'  ;
            // 
            // 
            //                     //  Arithmetic Operators Punctuation
            //                     PUNCT_HYPHEN_MINUS_SIGN_ASCII_45	 	    : '-'  ;
            //                     PUNCT_PLUS_SIGN_ASCII_43	 		        : '+'  ;
            //                     PUNCT_ASTERISK_MULTIPY_ASCII_42	 	        : '*'  ;
            //                     PUNCT_CARET_CIRCUMFLEX_POWER_ASCII_94       : '^'  ;
            //                     PUNCT_FORWARD_SLASH_DIVISION_ASCII_47       : '/'  ;
            // 
            // 
            //                     //  Comparison operators Punctuation
            //                     PUNCT_EQUALS_SIGN_ASCII_61	 		        : '='  ;
            //                     PUNCT_GREATER_THAN_SIGN_ASCII_62 	        : '>'  ;
            //                     PUNCT_SMALLER_THAN_SIGN_ASCII_60	 	    : '<'  ;
            // 
            // 
            //                     // System control and implementation Punctuation
            // 
            //                     PUNCT_AMPERSAND_ASCII_38	 	            : '&'  ;
            //                     PUNCT_DOLLAR_SIGN_ASCII_36	 		        : '$'  ;
            //                     PUNCT_BACK_QUOTE_ACCENT_GRAVE_ASCII_96 	    : '`'  ;
            //                     PUNCT_PERCENT_SIGN_ASCII_37	 		        : '%'  ;
            // 
            // 
            // 
            // 
            //                     // Punctuation for naming synonyms, escaping and quoting
            //                     PUNCT_BACKWARD_SLASH_ASCII_92	 	        : '\\' ;
            //                     PUNCT_QUOTATION_MARK_DOUBLE_QUOTE_ASCII_34  : '"'  ;
            //                     PUNCT_APOSTROPHE_SINGLE_QUOTE_ASCII_39	    : '\'' ;

        


















        
        
      
        
        
    
//////////////////////////////// UTF8 Character Octet parsing  ////////////////////////////////////// 
//


UTF8_CodePoint_Above7bit_OK			

    // All higher code points (>127) are allowed in Unicode UTF8 ==> (go to ASCII of core Evolvix for lower 7 bits above)
    // Allow all these inside of selected strings and InfoBlocks. No Need to compose UTF8 in parser (for now...)
    // NOT a fragment, since UTF8 recognition is really something the Lexer could be doing in a good way.
    // Also, NOT a longer token, to give parser more control on the use of Quotes of various types.
    
            // Does not include the first 7 bits of Unicode and/or ASCII 
            //  ==> are combined above in the Parser to preserve individual compositionally
            //	    Compose elsewhere: UTF8_CodePoint_Sequence_OK__WithoutQuotes

:

        ( OCTAL_ESC_UTF8_Byte_1of2  OCTAL_ESC_UTF8_Byte_2ofN  )
    |	( OCTAL_ESC_UTF8_Byte_1of3  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )
    |	( OCTAL_ESC_UTF8_Byte_1of4  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )
    |	( OCTAL_ESC_UTF8_Byte_1of5  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )
    |	( OCTAL_ESC_UTF8_Byte_1of6  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )                 

    // TODO: Detect and Warn and Log about malformed or overly long UTF8_CodePoint_
;      



UTF8_CodePoint_Above7bit_KO			
    // List of all illegal bytes to pass them on to parser for processing and warning.
:	OCTAL_ESC_UTF8_Byte_Illegal
;



//
//  CodeCatchup for:
//  
//  UTF-8 Octet = Byte sequence (binary)
//
//	see 	https://www.ietf.org/rfc/rfc2044.txt
//			https://www.codeproject.com/Articles/38242/Reading-UTF-with-C-streams#mozTocId645325
//
//	UTF-8 encoding breakes the bit-string representing an Unicode Code Point into Bytes
//		bits      UCS-4 range (hex.)      UTF-8 byte sequence (binary)
//		7 bits    0000 0000 - 0000 007F   0xxxxxxx									    ( = 7 bit ASCII characters )
//		11 bits   0000 0080 - 0000 07FF   110xxxxx 10xxxxxx
//		16 bits   0000 0800 - 0000 FFFF   1110xxxx 10xxxxxx 10xxxxxx
//		21 bits   0001 0000 - 001F FFFF   11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
//		26 bits   0020 0000 - 03FF FFFF   111110xx 10xxxxxx 10xxxxxx 10xxxxxx 10xxxxxx				( Hypothetical )
//		31 bits   0400 0000 - 7FFF FFFF   1111110x 10xxxxxx 10xxxxxx 10xxxxxx 10xxxxxx 10xxxxxx 	( Hypothetical )
//	As far the actual UCS space concerned, no encoding should exist for more than 21 bits. Hence, the last
//  two rules don't have an actual application, and -in fact- actual Unicode specifications consider them invalid.
//  Endiannes is irrelevant since all bytes define an implicit order becuase they 
//  are given in a certain sequence. Hence, they remain the same independently on who read/writes them.
//
//  Byte value ranges (0...255)
//
//		Type of Byte (8bit)            Byte HexRange      OctalRange        BinaryRange                             SymbolCount
//
// 	OCTAL_ESC__UTF8_Byte_1of2 :  	// 	('C0'   'DF')	('300'   '337')		110xxxxx	= 	11000000 to	11011111	32	char
// 	OCTAL_ESC__UTF8_Byte_1of3 :  	// 	('E0'   'EF')	('340'   '357')		1110xxxx	= 	11100000 to	11101111	16 	char
// 	OCTAL_ESC__UTF8_Byte_1of4 :  	// 	('F0'   'F7')	('360'   '367')		11110xxx	= 	11110000 to	11110111	8 	char
// 	OCTAL_ESC__UTF8_Byte_1of5 : 	// 	('F8'   'FB')	('370'   '373')		111110xx	= 	11111000 to	11111011	4 	char
// 	OCTAL_ESC__UTF8_Byte_1of6 : 	// 	('FC'   'FD')	('374'   '375')		1111110x	= 	11111100 to	11111101	2 	char
//
// 	OCTAL_ESC__UTF8_Byte_2ofN : 	//  ('80'   'BF')	('200'   '277')		10xxxxxx	= 	10000000 to	10111111	64 	char



	


fragment 
OCTAL_ESC_UTF8_Byte_1of2   // 	('C0'   'DF')	('300'   '337')		110xxxxx	= 	11000000 to	11011111	32	char
    :   
    	'\\' ('3') ('0'..'3') ('0'..'7')
    ;

fragment
OCTAL_ESC_UTF8_Byte_1of3   // 	('E0'   'EF')	('340'   '357')		1110xxxx	= 	11100000 to	11101111	16 	char
    :   
    	'\\' ('3') ('4'..'5') ('0'..'7')
    ;

fragment
OCTAL_ESC_UTF8_Byte_1of4   // 	('F0'   'F7')	('360'   '367')		11110xxx	= 	11110000 to	11110111	8 	char
    :   
    	'\\' ('3') ('6') ('0'..'7')
    ;

fragment
OCTAL_ESC_UTF8_Byte_1of5  	// 	('F8'   'FB')	('370'   '373')		111110xx	= 	11111000 to	11111011	4 	char
    :   
    	'\\' ('3') ('7') ('0'..'3')
    ;

fragment
OCTAL_ESC_UTF8_Byte_1of6  // 	('FC'   'FD')	('374'   '375')		1111110x	= 	11111100 to	11111101	2 	char
    :   
    	'\\' ('3') ('7') ('4'..'5')
    ;

fragment
OCTAL_ESC_UTF8_Byte_2ofN  //  ('80'   'BF')	('200'   '277')		10xxxxxx	= 	10000000 to	10111111	64 	char
    :   
    	'\\' ('2') ('0'..'7') ('0'..'7')
    ;


    fragment
    OCTAL_ESC_UTF8_Byte_Illegal  
    
    //  ('FE'   'FF')	('376'   '377')		1111111x	= 	11111110 to	11111111	2 	char		
    //  Fully Illegal in all of UTF-8  = SHOULD Never appear!
        :   
            '\\' ('3') ('7') ('6'..'7')
        ;
        
    fragment
    OCTAL_ESC_UTF8_NULL_Byte  
    
    //  ('00'   '00')	('000'   '000')		00000000	= 	00000000 to	00000000	1 	char		
    //  Indicates end of string in C and C++
        :   
            '\\' ('0') 
        ;



/////////////////////////////////////


  
								
							         
								        
        

       
        
        
        
        
        
        
        



        
        
        

 
 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Symbols Design goals:
//  - make parsing simple: single and multi-line comments need to be easy to distinguish
//  - allow nested multi-line comments
//  - do not use anything that we might otherwise use in evolvix or related tools or that could crop up in documentation

// Here are some symbol candidates considered (single line, multi-line start, multi-line stop):
//   //  //* *//   ==  Hard to get ANTLR Lexer to distinguish between the two; how hard will this be for syntax editors.....? Generated by outommenting bullet points starting with *
//   #   		   ==  Might need the number symbol for other stuff
//   /* */		   ==  Might need the +- and */ or /*  for plus-minus and times-divided to quantify geometric standard devidations
//   /// /** **/   ==  Doxygen uses all these strings... 
//   /{  }/        ==  Avoid the divided by some curly bracket notion...
//   /-  -/        ==  Too easily generated by automatically outcommenting a bullet list starting with - Also, this is nice and easy on the eyes; reserve for something else.
//   /--  --/      ==  This is nice and easy on the eyes; reserve for something else, 
//                     like drawing escapable pictures in Infoblocks: e.g. http://stackoverflow.com/questions/2542156/openssl-ssl-encryption
//   // /{{  }}/   ==  This is very rare, see http://symbolhound.com/?q=%2F%7B%7B 
//   // /�  �/     ==  This is very rare, see http://symbolhound.com/?q=%2F�+   BUT Hard to find on US keyboard  AND the parser has problems with this...
//   // /!!  !!/   ==  This is very rare, see http://symbolhound.com/?q=%21%21%2F    WORKS!


// It does not work to deal with comments in the parser. ==> hide comments in the Lexer => no need to deal with it in parser...


// Current favorite:
//    // for single line comment (to follow the c++ standard...); this is the recommended type of comments and hence easy
//    
//    /!!  to open and !!/ to close a multi line comment. This is very rare, see http://symbolhound.com/?q=%2F�+
//    This is harder to find on the US keyboard. But Multi-line comments shouldn't be used a lot, just in emergencies, so making this harder to access is OK.
											// This is the exception for outcommenting blocks of code => OK to make harder to use. Is an advanced feature. 
											// Do not add a verose comment like " Comment start" to avoid clutter if fractions of a line /� are to be �/ commented out.




                        ////////////////////////////////////////////////////////////////////////////////////
                        //
                        // Must follow after Multi line comment to avoid allowing Single line comments to mask multi-line comments in "//  !!/ " 

                        /*
                    old_COMMENT_SINGLE_LINE  
                        :   '!' ( UPPERCASE_L | Lowercase_l )  ~('\n'|'\r')*  ( ws_SingleLineEnding | EOF )	
                            {$channel=HIDDEN;} // Hide these comments from parser works much better than not...   
                        ;


                    old_COMMENT_MULTI_LINE_NESTED_Unimportant   
                        :    COMMENT_MULTI_LINE_NESTED_START_Unimportant  
                             ( 		options {greedy=false;} : 
                                ( COMMENT_MULTI_LINE_NESTED_Unimportant 
                                | .)
                             )* 
                             COMMENT_MULTI_LINE_NESTED_END_Unimportant      		 	
                             // Not possible to match EOF: Since these comments can be nested, multiple EOF would be needed to make the Lexer close this properly. 
                             // However, these do not exist, so ...  the only alternatives seem to be
                             //    - multi-level nested comments and a run-time error if EOF comes too early or
                             //    - we drop the extra level of comment nesting and we can deal with EOF as properly terminating a comment. 

                             {$channel=HIDDEN;}  // Hide these comments from parser works much better than not...    
                        ;










                                // Do not yet finalize these in the Lexer! 
                                // It may be essential to access letters individually in the parser!
                                fragment LETTER_ENGLISH_CORE_EVOLVIX 
                                    : ( FRAGMENT_LETTER_Lowercase_any | FRAGMENT_LETTER_UPPERCASE_ANY ) 
                                    ;

                                fragment FRAGMENT_LETTER_Lowercase_any  :	( 'a' .. 'z' ) ;

                                fragment FRAGMENT_LETTER_UPPERCASE_ANY  :	( 'A' .. 'Z' ) ;


                                fragment FRAGMENT_DIGIT  :	( '0' .. '9' ) ;






                    fragment
                    COMMENT_SINGLE_LINE_START_BIG   		:	'L'   ;   // make this easy to use = frequent comment, so little to learn.

                    fragment
                    COMMENT_SINGLE_LINE_START_SMALL   		:	'l'   ;   // make this easy to use = frequent comment, so little to learn.


                     // some nesting issues make this happen....
                      // fragment
                     // COMMENT_MULTI_LINE_NESTED_START_Important    	:	'!++'   ;   // This is the exception for outcommenting blocks of code => OK to make harder to use. Is an advanced feature. 
                                                                        // Do not add a verose comment like " Comment start" to avoid clutter if fractions of a line /!! are to be !!/ commented out.
                     // fragment
                      // COMMENT_MULTI_LINE_NESTED_END_Important    	:	'++!'   ;   


                    fragment
                    COMMENT_MULTI_LINE_NESTED_START_Unimportant    	:	'!--'   ;   // This is the exception for outcommenting blocks of code => OK to make harder to use. Is an advanced feature. 
                                                                        // Do not add a verose comment like " Comment start" to avoid clutter if fractions of a line /!! are to be !!/ commented out.
                    fragment
                    COMMENT_MULTI_LINE_NESTED_END_Unimportant    	:	'--!'   ;   

                        */



////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
        











        
        
        
/////////////////KnownKillers for Parsing Evolvix (as of 2017_10 Lion, collected from older code): /////////////////
/////////////////KnownKillers for Parsing Evolvix (as of 2017_10 Lion, collected from older code): /////////////////
/////////////////KnownKillers for Parsing Evolvix (as of 2017_10 Lion, collected from older code): /////////////////
        

        //
        //    DANGER_DEACTIVATE_2017_08_Lion_FIX_THIS_HACK
        //        UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL
        //            :	( DIGIT+ DOT DIGIT+ )   // 1.2 can be UserIndex or Float without exponent
        //            // no longer allowed in puncutation syntax, where leading dot is an item; Maybe allow later, but not for now!      |	(        DOT DIGIT+ )	
        //            // .05 is short for 0.05  // leading dot is allowed in UserIndex
        //            |	( DIGIT+ DOT        )	// 1.   is short for 1.0 and should not be a syntax error for float or UserIndex, even if unusual
        //            ;
        //
        //                            UNSIGNED_FLOAT_WITH_EXPONENT
        //                                :	
        //                                        ( UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL 	EXPONENT  )  // 2.2e5 etc
        //                                    | 	( UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL  				EXPONENT  )	 // 1e5  is a valid float too
        //                                ;
        //
        //
        //                            USERINDEX_3LEVEL_OR_MORE
        //                                :	UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL DOT ( DOT | DIGIT )*   // allow dot at the end.
        //                                ;
        //
        //                            DATE
        //                                :	DIGIT DIGIT DIGIT DIGIT '-' DIGIT DIGIT '-' DIGIT DIGIT   // YYYY-MM-DD is easier to parse, internationally compatible and Y2.1K proof
        //                                ;
        //
        //                            fragment DIGIT	 		: ('0'..'9')  ;
        //                            fragment EXPONENT	 	: ('e'|'E') ( PLUS | HYPHEN)? DIGIT+ ;
        //
        //
        //
        //                            fragment LETTER	 		: ('a'..'z') | ('A'..'Z')  ;

        
        
        
        
        
//////////////////////////////////////////// HistoryHeap for Unicode parsing: //////////////////////////////////////
//////////////////////////////////////////// HistoryHeap for Unicode parsing: //////////////////////////////////////
//////////////////////////////////////////// HistoryHeap for Unicode parsing: //////////////////////////////////////
        
        
        
        // 
        //     ////////////////////////////////////////////////////// Older KO HH   KK   UTF8 char parsing here /////////////////////////    
        // 
        //     fragment UTF8_CodePoint_Above7bit_OK			// All higher code points allowed in Unicode UTF8 ==> (go to ASCII of core Evolvix for lower 7 bits above)
        //                 //    fragment    UTF8_CodePoint_Above7bit_OK
        //         :
        //                  (  
        //      
        //                  //		fragment    UTF8_CodePoint_Sequence_OK__WithoutQuotes
        //                  //		( UTF8_Byte_1of1  )   |    // The first 7 bits of Unicode and/or ASCII ==> are combined above in other ways.
        //         
        //      
        //                     ( UTF8_Byte_1of2  UTF8_Byte_2ofN  )
        //                  |	( UTF8_Byte_1of3  UTF8_Byte_2ofN UTF8_Byte_2ofN )
        //                  |	( UTF8_Byte_1of4  UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN )
        //                  |	( UTF8_Byte_1of5  UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN )
        //                  |	( UTF8_Byte_1of6  UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN )                 
        //                  )+
        //                 // TODO EXCLUDE "" and do proper structure.... for a text literal '"' '"'
        //         ;        
        //         //													//   HEX range		OCTAL range			Binary Range										
        //         //	maybe combine rest below in similar ways to the first 128 ...     and while doing it, list all illegal sequences				
        //     fragment UTF8_Byte_1of1 : (  '\u01'   '\u7F' ) ;		//  ('01'   '7F')	('001'   '177')		110xxxxx	= 	00000001 to	01111111	127	char above; Excluding Null Character 	
        // 
        //     fragment UTF8_Byte_1of2 : ( '\\' 'u' ('C0'   'DF') ) ;	// 	('C0'   'DF')	('300'   '337')		110xxxxx	= 	11000000 to	11011111	32	char
        //     fragment UTF8_Byte_1of3 : ( '\\' 'u' ('E0'   'EF') ) ;	// 	('E0'   'EF')	('340'   '357')		1110xxxx	= 	11100000 to	11101111	16 	char
        //     fragment UTF8_Byte_1of4 : ( '\\' 'u' ('F0'   'F7') ) ;	// 	('F0'   'F7')	('360'   '367')		11110xxx	= 	11110000 to	11110111	8 	char
        //     fragment UTF8_Byte_1of5 : ( '\\' 'u' ('F8'   'FB') ) ;	// 	('F8'   'FB')	('370'   '373')		111110xx	= 	11111000 to	11111011	4 	char
        //     fragment UTF8_Byte_1of6 : ( '\\' 'u' ('FC'   'FD') ) ;	// 	('FC'   'FD')	('374'   '375')		1111110x	= 	11111100 to	11111101	2 	char
        // 
        //     fragment UTF8_Byte_2ofN : ( '\\' 'u' ('80'   'BF') ) ;	//  ('80'   'BF')	('200'   '277')		10xxxxxx	= 	10000000 to	10111111	64 	char
        // 
        //     -----TODO NEXT: spell out the characters to get around the counting problem and check if \uFF is a valid way of entering characters!
        // 
        //     fragment UTF8_Byte_Illegal : ( '\uFE' | '\uFF' ) ;	// should never appear
        //     // TODO: test for the UTF8 bytes above but without sufficiently many folloiwng 10xxxxxx bytes! that should be recognizeable and produce a valid error...
        // 
        // 
        //     fragment
        //         OCTAL_ESC
        //             :   '\\' ('0'..'3') ('0'..'7') ('0'..'7')
        //             |   '\\' ('0'..'7') ('0'..'7')
        //             |   '\\' ('0'..'7')
        //             ;
        // 
        //     fragment
        //         HEX_digit_full  : ('0'..'9' |'a'..'f'|'A'..'F') ;
        // 






//////////////////////////////////////        
        
        
        
                // The following can contain NUL that messes up C string handling functions if allowed to be defined freely:
                // Thus allow prefixes only with very specific expected parse points (e.g. the equivalent of \t        
                    //  - the \x 1 byte Hex encoding
                    //  - the \u 2 byte Hex encoding
                    //  - the \U 4 byte Hex encoding
        

        //                DRAFT ----  EXPLICIT_ Fragments are for visible representations in parsed Evolvix Code
        //                fragment FRAGMENT_EXPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_AS_UNICODE_DEC :     '%\\ud'    ; //  % for system technicalities AND Backslash for synonym AND 'ud' for Unicode encoded in DECIMAL digits
        //                fragment FRAGMENT_EXPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_AS_UNICODE_HEX :     '%\\uh'    ; //  % for system technicalities AND Backslash for synonym AND 'uh' for Unicode encoded in HEXadecimal
        //                fragment FRAGMENT_EXPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_AS_C_CHARACTER :     '%\\ac'    ; //  % for system technicalities AND Backslash for synonym AND 'ac' for ASCII ControlCharacter as known from the C Language (e.g. \t for tab)
        //                fragment FRAGMENT_EXPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_BY_SYMBOL_NAME :     '%\\cs'     ; //  % for system technicalities AND Backslash for synonym AND 'cs' for  Control Symbol (e.g. %\cTAB for \t)

        //                // DRAFT ----  IMPLICIT_ Fragments are the actual byte-code number in the parsed stream (directly)
        //                fragment FRAGMENT_IMPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_AS_UNICODE_dec :     '%\\ud'    ; //  % for system technicalities AND Backslash for synonym AND 'ud' for Unicode encoded in Decimal digits
        //                fragment FRAGMENT_IMPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_AS_UNICODE_HEX :     '%\\uh'    ; //  % for system technicalities AND Backslash for synonym AND 'uh' for Unicode encoded in Hexadecimal
        //                fragment FRAGMENT_IMPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_AS_C_CHARACTER :     '%\\ac'    ; //  % for system technicalities AND Backslash for synonym AND 'ac' for ASCII ControlCharacter as known from the C Language (e.g. \t for tab)
        //                fragment FRAGMENT_IMPLICIT_PREFIX_FOR_ASCII_CONTROL_CODES_BY_SYMBOL_NAME :     '%\\cs'    ; //  % for system technicalities AND Backslash for synonym AND 'cs' for  Control Symbol (e.g. %\cTAB for \t)

        //                 // fragment FRAGMENT_ANTLR_PREFIX_FOR_ANY_UNICODE_HEX_u              :     '\\u'       ; //  \u Hexnumber as in the default ANTLR grammar. 
        //                 // fragment FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS              :     '\\'        ; //  e.g. \t tab etc. 


                // UNICODE_CHARACTER_CodePoint_2_Byte_4_HexDigitSequence_C_PREFIX : '\\' 'u' ;

                // The following recognizer is too generic for UTF8 (needs validity check included to avoid breaking out of the box):
                // fragment HEXADECIMAL_DIGIT : ('0'..'9' |'a'..'f'|'A'..'F') ;

                //  fragment
                //  UNICODE_CHARACTER_CodePoint_2_Byte_4_HexDigitSequence_C_PREFIX 
                //      :   '\\' 'u' HEXADECIMAL_DIGIT HEXADECIMAL_DIGIT HEXADECIMAL_DIGIT HEXADECIMAL_DIGIT   ;  //  



///////////////////////////////////



        //         /////////////////////// ANTLR original  (1.5.2 ANTLRworks 3.5 ANTLR)
        //         // These rules should  never be reached if all lexer symbols above work fine!
        // 
        // 
        //         ESC_SEQ
        //             :   '\\' ('b'|'t'|'n'|'f'|'r'|'\"'|'\''|'\\')
        //             |   UNICODE_ESC
        //             |   OCTAL_ESC
        //             ;
        // 
        // 
        // 
        //         fragment
        //         OCTAL_ESC
        //             :   '\\' ('0'..'3') ('0'..'7') ('0'..'7')
        //             |   '\\' ('0'..'7') ('0'..'7')
        //             |   '\\' ('0'..'7')
        //             ;
        // 
        // 
        //         fragment
        //         HEX_DIGIT  : ('0'..'9' |'a'..'f'|'A'..'F') ;
        // 
        // 
        //      
        // 
        //         fragment
        //         UNICODE_ESC
        //             :   '\\' 'u' HEX_DIGIT HEX_DIGIT HEX_DIGIT HEX_DIGIT
        //             ;
        
        
        
        
        
        
        
       