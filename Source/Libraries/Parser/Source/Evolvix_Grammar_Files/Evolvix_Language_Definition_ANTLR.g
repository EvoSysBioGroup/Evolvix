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
 	K_on			='on' ;
 	K_On			='On' ;
 	K_off			='off' ;
 	K_Off			='Off' ;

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


#include <cstdlib>  // atol for debug verbosity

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
		
		// TODO get namespace ID... etc whenever context is changed...
	}
	: 
		ws* 
		// b_ReplaceStatement ws* b_Identifier_or_String_or_ReplaceStatement ws*	
		//  {  std::cout  << "   c_QuestFile b_Identifier_or_String_or_ReplaceStatement = "   << $b_Identifier_or_String_or_ReplaceStatement.text << std::endl   ;  }  //  this print... leads to CRASH with ugly seg fault in low level fragment.. 

		// Leftfactor out all whitespace: meaning no rule has to parse whitespace at the begining AND
		//                                each rule at the lowest level consumes all remaining whitespace at the end
		( 	  	c_Quest_Statement  		// ws*  
				|    	c_Statement_Explicit  	// ws*  
				|  		c_Statement_Implicit  	// ws* 		
				|		c_DebugStatement
				
				//  How to print completely parsed statements
				// 	{  std::cout  << "   c_QuestFile c_Statement_Implicit = "   << $c_Statement_Implicit.text << std::endl   ;  }  
				//  this print... leads to CRASH with ugly seg fault in low level fragment.. 
				//  The same result can be achived without a crash by an @after clause in c_Statement_Implicit accessing $text

				)*
		EOF 
	;
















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
	
		'Evolvix' ws*   // TODO: add minimal requested Evolvix version info here??
		KC_Quest ws* 
	
		// LL: There are difficulties with separating UserIndex from numbers... so I will not do UserIndices right now. 
		// (   b_UserIndex ws+  )   	{  std::cout << "    UserIndex = "  <<$b_UserIndex.text  << std::endl; }
	
		//(   b_UserName ws+  )  	// the following works: DEBUG   {  std::cout << "    UserName = "  <<$b_UserName.text  << std::endl; }
		
		
		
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
		
		
		
		 PUNCT_BRACKET_ROUND_OPENING   ws*
		
		
 			{     
			// 	$ c_Quest_Statement::UserIndex = $ b_UserIndex.text; 
			//	$ c_Quest_Statement::UserName = $ b_UserName.text; 
				
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
							std::cout << "    Quest UserIndex = "  << $c_Quest_Statement::UserIndex << "   UserName = "  << $c_Quest_Statement::UserName  << std::endl; 
					}
			} 
		

		d_InfoBlock    // the following somehow makes ANTLR C++ crash badly...  {  std::cout << "    InfoBlock = "  <<$d_InfoBlock.text  << std::endl; }
		
		ws*
    	PUNCT_BRACKET_ROUND_CLOSING
		ws*
	
	;	
	
	
///////////////////////////////// Quest Statement End //////////////////////////////////////////

///////////////////////////////// Action Statement Start //////////////////////////////////////////

c_Action_Statement
	scope {       	 
      	std::string UserName; 
      	std::string UserIndex; 
      	long  		Currently_Parsed_Action_ID ;
    	}
	@init
	{		
		$c_Action_Statement::UserName = ""; 
		$c_Action_Statement::UserIndex = "";
		$c_Action_Statement::Currently_Parsed_Action_ID = 0;
		
		
		
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Action_Statement"    
			;
		}
		
 	}
	:
	
	 	KC_Action ws* 
			
		///////////////////////////////////////////////////////////////////////////////////////////////////
		(	// This block of code reads in UserName and UserIndex in any sequence, where both are optional. 
			// The UIUN and UNUI forms are necessary to be able to extract the strings out of both.
			// TODO: In the Code below: Adjust the base class (here      c_Action_Statement    ) to its rightful identity...
			( b_UserIndex_UIUN ws*  (b_UserName_UIUN ws* )?			// if both are given, then an alternative sequence is allowed too.
				{
					$c_Action_Statement::UserIndex = $b_UserIndex_UIUN.text; 
					$c_Action_Statement::UserName = $b_UserName_UIUN.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
							std::cout  << "    UserIndex = "  << $c_Action_Statement::UserIndex  << "   UserName = "  << $c_Action_Statement::UserName << std::endl   ;
					}
 				}
			 )
			 |
			 (  b_UserName_UNUI ws* ( b_UserIndex_UNUI ws* )? 			// if both are given, then an alternative sequence is allowed too.
				{
					$c_Action_Statement::UserIndex = $b_UserIndex_UNUI.text; 
					$c_Action_Statement::UserName = $b_UserName_UNUI.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
							std::cout  << "    UserName = "  << $c_Action_Statement::UserName    << "   UserIndex = "  << $c_Action_Statement::UserIndex << std::endl   ;
					}
				}
			 )   |   ( )       // Nothing is a valid option too.
		)  	 // End of reading in UserIndex and UserName 
		///////////////////////////////////////////////////////////////////////////////////////////////////

			// Initialize new Action item 
 			{  	
			// TODO: Return the right type...
			// TODO: SubCategories cannot yet be provided at this point...
			
			// Get a new action from the Interface or an already existing action if it can be found
        	$c_Action_Statement::Currently_Parsed_Action_ID = static_cast <Evolvix::Action_ID> (
        		Quest_Input->Get_Action_ID(	static_cast <Evolvix::Item_ID> ( 	
        						$c_QuestFile::Current_Namespace_ID	),  // const Evolvix::Item_ID,
                                $c_Action_Statement::UserName , 		// const std::string&,
                                $c_Action_Statement::UserIndex , 		// const std::string&,
                                "" , 									// const std::string&,    TODO: What is this? Subcategory?
                                0 ) 									// const Evolvix::Item_ID)  
                ) ;
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
						std::cout << "    Action UserIndex = "  << $c_Action_Statement::UserIndex << "   UserName = "  << $c_Action_Statement::UserName << "   Currently_Parsed_Action_ID = "  << $c_Action_Statement::Currently_Parsed_Action_ID  << std::endl; 
					}
				// DEBUG:

			} 
		
		(
		
		//////////////////////////////
		//
		// decide if dot notation OR curly bracket notation OR implicit notation
		(  	// Dot notation
			// TODO: The following code will need a lot of left-factoring....
			
			// Does.Transform {...}
			 KS_Does ws* PUNCT_DOT ws* KF_Transform ws* PUNCT_BRACKET_ROUND_OPENING ws* i_Action_Does_Transform_Parts  ws* PUNCT_BRACKET_ROUND_CLOSING ws*
		) 
		|
		(  // Curly bracket notation			
			 PUNCT_BRACKET_ROUND_OPENING   ws*
			 
			 (
				 
				// Option 1: A keyword follows (and no implicit notation)
				// Branch to the various sections in order for now:
				( // start of sections
					
					( KS_Is ws* '(' ws* s_Action_Is_Section ws* ')' ws*)?
					|	( KS_Has ws* '(' ws* s_Action_Has_Section ws* ')' ws*)?
					|	( KS_Does ws* '(' ws* s_Action_Does_Section ws* ')' ws*)?
					
			
				) // end of sections
				 
				 |  // OR
	
			 	// Option 2: implicit notation, and not a key word...
				 (
							  // Implicit notation
							//   'asdf' ws*
							 
							i_Action_Does_Transform_Parts  ws*
							
							// | 	 // TODO: DEBUG: This code does not currently work!
							// simplifying shortcut alternative: simple list of parts that are transformed by this action
							// ( i_Action_Does_Transform_Parts  ws*)  
										
				 )
		
				
			) 
	 
	    	PUNCT_BRACKET_ROUND_CLOSING		ws*
	    ) 
		
		)
	;	
	
s_Action_Is_Section  		:	's_Action_Is_Section' ;	
s_Action_Has_Section  		:	's_Action_Has_Section' ;	
s_Action_Does_Section   		:	f_Action_Does_Transform_Parts  ; // | f_Fields_General ;


f_Action_Does_Transform_Parts   
	:	KF_Transform ws*     
		PUNCT_BRACKET_ROUND_OPENING ws* 

		i_Action_Does_Transform_Parts
		
    	PUNCT_BRACKET_ROUND_CLOSING 
			{   //  Is possible to remember variables that were defined in the rule that called this rule... // DEBUG: 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Field_Initialization_enum ) ) {
							std::cout << "    Action Does Transform Field:   UserIndex = "  << $c_Action_Statement::UserIndex << "   UserName = "  << $c_Action_Statement::UserName << "   Currently_Parsed_Action_ID = "  << $c_Action_Statement::Currently_Parsed_Action_ID  << std::endl; 
					}
			}  
;	
	
i_Action_Does_Transform_Parts   // Provide the frame of an Action, but leave Events to be parsed separately...

	scope {       	 
      	std::string RateEquationIdentifier_Forward; 
      	std::string RateEquationIdentifier_Reverse; 
      	bool 		ActionIsReversible; 
      	std::string Action_SubCategory ;
      	
      	// added from previously lower level parses.
      	std::string Rate_Equation_Name_Forward; 
      	std::string ParameterRoleType_demanded_by_Rate; 
      	std::string ParameterValue_given_by_Action; 
      	std::string Rate_MassAction_Constant_Forward; 

    }
	@init
	{		
		$i_Action_Does_Transform_Parts::RateEquationIdentifier_Forward = "MassAction"; 
		$i_Action_Does_Transform_Parts::RateEquationIdentifier_Reverse = "";
		$i_Action_Does_Transform_Parts::ActionIsReversible = false ;  // until shown to be reversible
		$i_Action_Does_Transform_Parts::Action_SubCategory = "CTMC-ExponentialWaitingTime";



		// added from previously lower level parses: was:

				// $ i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterRoleType_demanded_by_Rate = "";
				// $ i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterValue_given_by_Action = "";
				// $ i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward::Rate_Equation_Name_Forward = "MassAction";
	 			// $ i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward::Rate_Equation_Name_Forward = $ b_String.text; 
				// $ i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward::Rate_MassAction_Constant_Forward = "1";

		// not all of these are currently needed....
		$i_Action_Does_Transform_Parts::ParameterRoleType_demanded_by_Rate = "";     	// Not needed
		$i_Action_Does_Transform_Parts::ParameterValue_given_by_Action = "";		   	// Not needed
		$i_Action_Does_Transform_Parts::Rate_Equation_Name_Forward = "MassAction";   	// Not needed
		$i_Action_Does_Transform_Parts::Rate_MassAction_Constant_Forward = "1";   // NEEDED!


		// DEBUG:   
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Field_Initialization_enum ) ) {
							std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts \n";
					}
	}
	@after
	{	// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Field_Summary_enum ) ) {
							std::cout 	<< "    Complete Content of:   Basic Data for     i_Action_Does_Transform_Parts.text  ==  "<< $i_Action_Does_Transform_Parts.text << std::endl;
					}
	}	
:	

		(          i_Action_Does_Transform_Parts_x_Event_Consuming_Part   ws* )? 
		( '+'  ws* i_Action_Does_Transform_Parts_x_Event_Consuming_Part   ws* )*
		
		// Activate later: ( '<' { $ i_Action_Does_Transform_Parts::ActionIsReversible = true ; } )?   // TODO fully activate reversible.. needs more work
		(( '-' '-' ) ('-')+ )  // min 3 dashes: ------------------------------------------------------ 
		 	('['  ws* 
		 	(
				( 
				    KC_Rate  ws* 
				    '='  ws* 	i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward  ws* (b_Units ws*)?  
					    
				)
				
				
				( '+'  ws* i_Action_Does_Transform_Parts_x_Modifying_Interaction   ws* )*
			
			)
			']' (  ( '-' '-' )('-')+  )
			)? '>' ws* // ------------------------------------------------------ 
//		(     i_Action_Does_Transform_Parts_x_Event_Producing_Part   ws* )? 
//		( '+' i_Action_Does_Transform_Parts_x_Event_Producing_Part   ws* )*

//	The following code ran into trouble complaining about an unexpected end of bracket when the action ended(2017-07 Lion) 
//		(   ( i_Action_Does_Transform_Parts_x_Event_Producing_Part | 
//		      i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart )  ws+ )? 
//		(   '+'  ws+  ( i_Action_Does_Transform_Parts_x_Event_Producing_Part | 
//		                i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart )   ws+ )*
		
		(  // Leader without a plus but with both options, i.e. 	A  or   2 A   or  (-1 A) 
			(   i_Action_Does_Transform_Parts_x_Event_Producing_Part   		ws* )? 
		    |	(   i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart   	ws* )? 	
		
		)
		(   '+'  ws*  
		  ( 
			(   i_Action_Does_Transform_Parts_x_Event_Producing_Part   		ws* )? 
		    |	(   i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart   	ws* )? 	
		   )   
		
		)*


	 		{   //  No more RateEquation Identifiers..... Later: We can have "RateFunction = or  LifeTimeFunction = or DoublingTimeFunction = ...."
	 			// 	$ i_Action_Does_Transform_Parts::RateEquationIdentifier_Forward = $ i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward.text; 
				//	$ i_Action_Does_Transform_Parts::RateEquationIdentifier_Reverse = $ i_Action_Does_Transform_Parts.text; 
				//	$ i_Action_Does_Transform_Parts::ActionIsReversible = 			 $ i_Action_Does_Transform_Parts.ActionIsReversible; 
				
				// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Field_Summary_enum ) ) {
							std::cout << "    Action Rate Summary"  
								<< "   Forward Rate Equation Name = "  				<< $i_Action_Does_Transform_Parts::RateEquationIdentifier_Forward
								<< "   Forward Rate Equation Name = "  				<< $i_Action_Does_Transform_Parts::RateEquationIdentifier_Reverse
								<< "   IsReversible = "  			<< $i_Action_Does_Transform_Parts::ActionIsReversible 
								<< std::endl; 
					}
				
				// Call Interface function:  Action_Does_Transform_Add_Rate_Reference (  Namespace_ID  Action_ID  RateEquationIdentifier  );
				
				
				
				// TODO The following function should be called 
				// 				Action_Does_Transform___Add_Mass_Action_Rate_Forward
        		Quest_Input->	Add_Rate(	
        				$i_Action_Does_Transform_Parts::Rate_MassAction_Constant_Forward   ,    			//  payload rate   /// Gets through to mu parser without creating a new variable....
        				static_cast <Evolvix::Action_ID> ( 	$c_Action_Statement::Currently_Parsed_Action_ID	),    	//	essential ID	 
        				static_cast <Evolvix::Item_ID>   ( 	$c_QuestFile::Current_Namespace_ID	),    				//  essential context
        				$i_Action_Does_Transform_Parts::RateEquationIdentifier_Forward  ,    			//	Pre-set MassAction      TODO: leave the presetting here or where... ? TODO: Check if this goes to UserName
                        $c_Action_Statement::UserIndex , // TODO: This shouldn't be here.. 
                        "" , 		// SubCategory_Name   
                        0 ) ;		// SubCategory_ID
				
				
				
				

			} 
	;

// The next three rules are very similar and might maybe be combined...
// i_Action_Does_Transform_Parts_x_Event_Consuming_Part
// i_Action_Does_Transform_Parts_x_Event_Producing_Part
// i_Action_Does_Transform_Parts_x_Modifying_Interaction
 	
i_Action_Does_Transform_Parts_x_Modifying_Interaction
	scope {       	 
      	Evolvix::Part_ID Current_Part_ID; 
      	std::string Part_Name; 
      	std::string Part_Change_Sign; 
      	std::string Part_Amount_Change_Size; 		
      	std::string Part_Amount_for_Propensity;  // see Protobuf_Special for a justification of this parameter
      	std::string Part_Role; 
      	std::string Part_Interaction_Type; 

        // TODO Future expansions for dealing with delay:
            // Event time                      // can be computed (but only for delayed production...computed at time of action for now...)
            // Event probability               // can be computed at time of action
            // Event pseudo_observations       // can be computed at time of action
            // Event pseudo_nononservations    // can be computed at time of action
    }
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Current_Part_ID = 0;
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Name = "";
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Change_Sign = "0";
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_Change_Size = "0";		// should be "required part" // as is it is dangerous  this is overwritten below!!! should be Exponent of propensity
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_for_Propensity = "1";  // should be same as Change_Size by default...
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Role = "";
		$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Interaction_Type = "Modifying";
		// DEBUG:   
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Modifying_Interaction \n";
		}
	}
	:	
		( b_Number_Unsigned   ws+ )? old_IDENTIFIER ws*
//		('(' ws* 'Role' ws* ':' ws* b_String (ws* ',' ws* i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter)* ws* ')')// ?
	 		
	 		
	 		{  
	 		   
	 		   if ($old_IDENTIFIER.text != "" ) {  // Only overrride the Amount change if the user set something
	 		
	 		 	$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Name = $old_IDENTIFIER.text; 
			// DEBUG
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  		std::cout  << "    old_IDENTIFIER.text =   "  << $old_IDENTIFIER.text 
			  		// << " --LineNumber: " <<$ old_IDENTIFIER.line  << " --PositionInLine: " << $ old_IDENTIFIER->get_charPositionInLine()   
			  		<< std::endl   ; 
				}
	 		}
	 		
	 		   
	 		   
	 		   
	 		   if ($b_Number_Unsigned.text != "" ) {  // Only overrride the Amount change if the user set something
	 			
	 				// Lion 2017 : do NOT override the amount change if the Parts were only modifying PROPENSITY (see below)
		 		 	// $ i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_Change_Size = $ b_Number_Unsigned.text;  // should be "required part" // as is it is dangerous 
		 		 	
		 		 	
		 		 	
		 		 	
		 		 	//TODO separate out if statement into independent check for whether propensity was set....
		 		 	$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_for_Propensity = $b_Number_Unsigned.text; 
 	 		    }
//	 		 	$ i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Role = $  b_String.text; 


					
					
					
					
				// Transfer Rate information to Protobuf overview:
				//	1. Get the Part_ID for the part in this event
				//  2. Add all info to Protobuf, quoting all IDs. 
					
				//	1. Get the Part_ID for the part in this event from the Interface or create a new one if none already exists
	        	$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Current_Part_ID 
	        		= static_cast <Evolvix::Part_ID> (
		        		Quest_Input->Get_Part_ID(	static_cast <long> ( 	
		        			$c_QuestFile::Current_Namespace_ID	),    // provide namespace context
		                    $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Name , 	// currently used name of the Part
		                    "" , // UserIndex (of the Part); should remain empty, as this information is not available here.
	                        "" , 		// SubCategory_Name   
	                        0 )  		// SubCategory_ID
	                ) ;
					
				//  2. Add all info to Protobuf, quoting all IDs. 
				// TODO The following function should be called something like
				// 				Action_Does_Transform___Add_Part_Transforming_Event
				// and it should take all the other info that describes an event.
        		Quest_Input->	Add_Part_Transformation (	
        				static_cast <Evolvix::Item_ID>   ( 	$c_QuestFile::Current_Namespace_ID	),    				//  essential bigger namespace context
        				static_cast <Evolvix::Action_ID> ( 	$c_Action_Statement::Currently_Parsed_Action_ID	),    	//  essential smaller actioncontext
        				$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Name ,							//  we could also give the Part_ID since we have it here...
						$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Change_Sign  ,					//     "0.0"  ,    // TODO string				//  increase or decrease in amount by this action?
						$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_Change_Size  ,			//  	"0.0" , 	  // TODO string				change of Amount; TODO: resolve if this includes the sign or not?
						$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_for_Propensity  	,		//  	"1.0" , 		  // TODO string		For catalysts the Amount does not change, but they contribute to propensity calculations.
						// The following is needed for Rate Instantiations:  Role as known to Rate Equations:       Dollar   i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Role  ,   Replace leading Dollar with text to avoid screwups...
 						$i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Interaction_Type    			// Which is it? Consuming, Producing, Modifying, Inhibiting, Stimulating?
				
                                   ,
                                   // For dynamically filtering messages as in parser: Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) 
                                   Debug_Parser_Verbosity_Current, // const long   Debug_Parser_Verbosity_Current__Current_code_number_vpar , 
                                   static_cast<long>(DebugParser__DetailData_Initialization_enum ) // const long  DebugParser__DetailData_Initialization_enum_code_number_vpar
				) ;	
				
				
	 		




				// DEBUG:
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
					std::cout << "    Event: Part"
							  << "   Name = "  << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Name  
							  << "   ID = "  << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Current_Part_ID 
							  << "   Sign = " << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Change_Sign  
							  << "   Change = " << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_Change_Size  
							  << "   Propensity = " << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Amount_for_Propensity  
							  << "   Role = " << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Role  
							  << "   Interact = " << $i_Action_Does_Transform_Parts_x_Modifying_Interaction::Part_Interaction_Type  
							  << std::endl; 
				}
			} 
	;

 	
 	
i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart
	scope {       	 
      	Evolvix::Part_ID Current_Part_ID; 
      	std::string Part_Name; 
      	std::string Part_Change_Sign; 
      	std::string Part_Amount_Change_Size; 		
      	std::string Part_Amount_for_Propensity;  // see Protobuf_Special for a justification of this parameter
      	std::string Part_Role; 
      	std::string Part_Interaction_Type; 

        // TODO Future expansions for dealing with delay:
            // Event time                      // can be computed (but only for delayed production...computed at time of action for now...)
            // Event probability               // can be computed at time of action
            // Event pseudo_observations       // can be computed at time of action
            // Event pseudo_nononservations    // can be computed at time of action
    }
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Current_Part_ID = 0;
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Name = "";
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Change_Sign = "-1";
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_Change_Size = "1";
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_for_Propensity = "1";  // For Backward Actions, this should be same as Change_Size by default; just do not use for forward actions.
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Role = "";
		$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Interaction_Type = "ProducedNegative";   /// Lion 2017-07  WARNING: 
				/// Lion 2017-07  WARNING: Parser Call to C++ EIR function crashes if this is renamed to "ProducedNegative" ==> carefulll....
				/// Currently the code crashes as EIR + solvers are not prepared for negative (....)
		
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart \n";
		}
	}
	:	
		( '(' ws* '-' b_Number_Unsigned   ws*  old_IDENTIFIER ws* ')' ws* )
//		('(' ws* 'Role' ws* ':' ws* b_String (ws* ',' ws* i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter)* ws* ')') // ?
	 		
	 		
	 		{  
	 		
	 		if ($old_IDENTIFIER.text != "" ) {  // Only overrride the Amount change if the user set something
	 		
	 		 	$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Name = $old_IDENTIFIER.text; 
			// DEBUG
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  		std::cout  << "    old_IDENTIFIER.text =   "  << $old_IDENTIFIER.text 
			  		// << " --LineNumber: " <<$ old_IDENTIFIER.line  << " --PositionInLine: " << $ old_IDENTIFIER->get_charPositionInLine()   
			  		<< std::endl   ; 
				}
	 		}
	 		
	 		
	 			 

	 			if ($b_Number_Unsigned.text != "" ) {  // Only overrride the Amount change if the user set something
		 		 	$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_Change_Size = $b_Number_Unsigned.text; 
		 		 	
		 		 	//TODO separate out if statement into independent check for whether propensity was set....
		 // 2017 switch off Lion: avoid bad Propensities!?!		 	$ i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_for_Propensity = $ b_Number_Unsigned.text; 
	 			}
//	 		 	$ i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Role = $ b_String.text; 


					
					
					
					
				// Transfer Rate information to Protobuf overview:
				//	1. Get the Part_ID for the part in this event
				//  2. Add all info to Protobuf, quoting all IDs. 
					
				//	1. Get the Part_ID for the part in this event from the Interface or create a new one if none already exists
	        	$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Current_Part_ID 
	        		= static_cast <Evolvix::Part_ID> (
		        		Quest_Input->Get_Part_ID(	static_cast <long> ( 	
		        			$c_QuestFile::Current_Namespace_ID	),    // provide namespace context
		                    $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Name , 	// currently used name of the Part
		                    "" , // UserIndex (of the Part); should remain empty, as this information is not available here.
	                        "" , 		// SubCategory_Name   
	                        0 )  		// SubCategory_ID
	                ) ;
					
				//  2. Add all info to Protobuf, quoting all IDs. 
				// TODO The following function should be called something like
				// 				Action_Does_Transform___Add_Part_Transforming_Event
				// and it should take all the other info that describes an event.
        		Quest_Input->	Add_Part_Transformation (	
        				static_cast <Evolvix::Item_ID>   ( 	$c_QuestFile::Current_Namespace_ID	),    				//  essential bigger namespace context
        				static_cast <Evolvix::Action_ID> ( 	$c_Action_Statement::Currently_Parsed_Action_ID	),    	//  essential smaller actioncontext
        				$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Name ,							//  we could also give the Part_ID since we have it here...
  						$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Change_Sign  ,	// "1.0", 	  // TODO string								//  increase or decrease in amount by this action?
						$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_Change_Size  ,	// 	"1.0", 	  // TODO string					//  change of Amount; TODO: resolve if this includes the sign or not?
						$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_for_Propensity  	,	//  "1.0",    // TODO string					//  For catalysts the Amount does not change, but they contribute to propensity calculations.
						// The following is needed for Rate Instantiations:  Role as known to Rate Equations:       Dollar   i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Role  ,   Replace leading Dollar with text to avoid screwups...
						$i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Interaction_Type    			// Which is it? ProducedNegative  here, not Consuming, Producing, Modifying, Inhibiting, Stimulating?
								
                                   ,
                                   // For dynamically filtering messages as in parser: Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) 
                                   Debug_Parser_Verbosity_Current, // const long   Debug_Parser_Verbosity_Current__Current_code_number_vpar , 
                                   static_cast<long>(DebugParser__DetailData_Initialization_enum ) // const long  DebugParser__DetailData_Initialization_enum_code_number_vpar
					) ;	
				
				
	 		




				// DEBUG:
        		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Event: Part"
						  << "   Name = "  << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Name  
						  << "   ID = "  << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Current_Part_ID 
						  << "   Sign = " << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Change_Sign  
						  << "   Change = " << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_Change_Size  
						  << "   Propensity = " << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Amount_for_Propensity  
						  << "   Role = " << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Role  
						  << "   Interact = " << $i_Action_Does_Transform_Parts_x_Event_Producing_NegativePart::Part_Interaction_Type  
						  << std::endl; 
			}
		} 
	;

 	
 	
 	
 	
 	
i_Action_Does_Transform_Parts_x_Event_Producing_Part
	scope {       	 
      	Evolvix::Part_ID Current_Part_ID; 
      	std::string Part_Name; 
      	std::string Part_Change_Sign; 
      	std::string Part_Amount_Change_Size; 		
      	std::string Part_Amount_for_Propensity;  // see Protobuf_Special for a justification of this parameter
      	std::string Part_Role; 
      	std::string Part_Interaction_Type; 

        // TODO Future expansions for dealing with delay:
            // Event time                      // can be computed (but only for delayed production...computed at time of action for now...)
            // Event probability               // can be computed at time of action
            // Event pseudo_observations       // can be computed at time of action
            // Event pseudo_nononservations    // can be computed at time of action
    }
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Current_Part_ID = 0;
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Name = "";
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Change_Sign = "1";
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_Change_Size = "1";
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_for_Propensity = "1";  // For Backward Actions, this should be same as Change_Size by default; just do not use for forward actions.
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Role = "";
		$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Interaction_Type = "Produced";
		// DEBUG:   
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Event_Producing_Part \n";
		}
	}
	:	
		( b_Number_Unsigned   ws* )? old_IDENTIFIER ws*
//		('(' ws* 'Role' ws* ':' ws* b_String (ws* ',' ws* i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter)* ws* ')') // ?
					
					
	 		{  
	 		if ($old_IDENTIFIER.text != "" ) {  // Only overrride the Amount change if the user set something
	 		
	 		 	$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Name = $old_IDENTIFIER.text; 
			// DEBUG
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  		std::cout  << "    old_IDENTIFIER.text =   "  << $old_IDENTIFIER.text 
			  		// << " --LineNumber: " <<$ old_IDENTIFIER.line  << " --PositionInLine: " << $ old_IDENTIFIER->get_charPositionInLine()   
			  		<< std::endl   ; 
				}
	 		}
	 			if ($b_Number_Unsigned.text != "" ) {  // Only overrride the Amount change if the user set something
		 		 	$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_Change_Size = $b_Number_Unsigned.text; 
		 		 	
		 		 	//TODO separate out if statement into independent check for whether propensity was set....
		  // 2017 switch off Lion: avoid bad Propensities!?!		 	$ i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_for_Propensity = $ b_Number_Unsigned.text; 
	 			}
//	 		 	$ i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Role = $ b_String.text; 


					
					
					
					
				// Transfer Rate information to Protobuf overview:
				//	1. Get the Part_ID for the part in this event
				//  2. Add all info to Protobuf, quoting all IDs. 
					
				//	1. Get the Part_ID for the part in this event from the Interface or create a new one if none already exists
	        	$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Current_Part_ID 
	        		= static_cast <Evolvix::Part_ID> (
		        		Quest_Input->Get_Part_ID(	static_cast <long> ( 	
		        			$c_QuestFile::Current_Namespace_ID	),    // provide namespace context
		                    $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Name , 	// currently used name of the Part
		                    "" , // UserIndex (of the Part); should remain empty, as this information is not available here.
	                        "" , 		// SubCategory_Name   
	                        0 )  		// SubCategory_ID
	                ) ;
					
				//  2. Add all info to Protobuf, quoting all IDs. 
				// TODO The following function should be called something like
				// 				Action_Does_Transform___Add_Part_Transforming_Event
				// and it should take all the other info that describes an event.
        		Quest_Input->	Add_Part_Transformation (	
        				static_cast <Evolvix::Item_ID>   ( 	$c_QuestFile::Current_Namespace_ID	),    				//  essential bigger namespace context
        				static_cast <Evolvix::Action_ID> ( 	$c_Action_Statement::Currently_Parsed_Action_ID	),    	//  essential smaller actioncontext
        				$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Name ,							//  we could also give the Part_ID since we have it here...
  						$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Change_Sign  ,	// "1.0", 	  // TODO string								//  increase or decrease in amount by this action?
						$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_Change_Size  ,	// 	"1.0", 	  // TODO string					//  change of Amount; TODO: resolve if this includes the sign or not?
						$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_for_Propensity  	,	//  "1.0",    // TODO string					//  For catalysts the Amount does not change, but they contribute to propensity calculations.
						// The following is needed for Rate Instantiations:  Role as known to Rate Equations:       Dollar   i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Role  ,   Replace leading Dollar with text to avoid screwups...
						$i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Interaction_Type    			// Which is it? Consuming, Producing, Modifying, Inhibiting, Stimulating?
								
                                   ,
                                   // For dynamically filtering messages as in parser: Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) 
                                   Debug_Parser_Verbosity_Current, // const long   Debug_Parser_Verbosity_Current__Current_code_number_vpar , 
                                   static_cast<long>(DebugParser__DetailData_Initialization_enum ) // const long  DebugParser__DetailData_Initialization_enum_code_number_vpar

				) ;	
				
				
	 		




				// DEBUG:
        		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Event: Part"
						  << "   Name = "  << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Name  
						  << "   ID = "  << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Current_Part_ID 
						  << "   Sign = " << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Change_Sign  
						  << "   Change = " << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_Change_Size  
						  << "   Propensity = " << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Amount_for_Propensity  
						  << "   Role = " << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Role  
						  << "   Interact = " << $i_Action_Does_Transform_Parts_x_Event_Producing_Part::Part_Interaction_Type  
						  << std::endl; 
			}
		} 
	;


 	
i_Action_Does_Transform_Parts_x_Event_Consuming_Part
	scope {       	 
      	Evolvix::Part_ID Current_Part_ID; 
      	std::string Part_Name; 
      	std::string Part_Change_Sign; 
      	std::string Part_Amount_Change_Size; 		
      	std::string Part_Amount_for_Propensity;  // see Protobuf_Special for a justification of this parameter
      	std::string Part_Role; 
      	std::string Part_Interaction_Type; 

        // TODO Future expansions for dealing with delay:
            // Event time                      // can be computed (but only for delayed production...computed at time of action for now...)
            // Event probability               // can be computed at time of action
            // Event pseudo_observations       // can be computed at time of action
            // Event pseudo_nononservations    // can be computed at time of action
    }
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Current_Part_ID = 0;
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Name = "";
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Change_Sign = "-1";
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_Change_Size = "1.0";
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_for_Propensity = "1";  // should be same as Change_Size by default...
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Role = "";
		$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Interaction_Type = "Consumed";
		// DEBUG:   
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Event_Consuming_Part \n";
		}
	}
	:	
		( b_Number_Unsigned   ws* )? old_IDENTIFIER ws*
//		('(' ws* 'Role' ws* ':' ws* b_String (ws* ',' ws* i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter)* ws* ')')  ?
	 		
	 		
	 		{  
	 		
	 		if ($old_IDENTIFIER.text != "" ) {  // Only overrride the Amount change if the user set something
	 		
	 		 	$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Name = $old_IDENTIFIER.text; 
			// DEBUG
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  		std::cout  << "    old_IDENTIFIER.text =   "  << $old_IDENTIFIER.text 
			  		// << " --LineNumber: " <<$ old_IDENTIFIER.line  << " --PositionInLine: " << $ old_IDENTIFIER->get_charPositionInLine()   
			  		<< std::endl   ; 
				}
	 		}
	 		
	 		 
	 			if ($b_Number_Unsigned.text != "" ) {  // Only overrride the Amount change if the user set something
		 		 	$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_Change_Size = $b_Number_Unsigned.text; 
		 		 			 		 	
		 		 	//TODO separate out if statement into independent check for whether propensity was set....

		 		 	$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_for_Propensity = $b_Number_Unsigned.text; 
	 			}
//	 		 	$ i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Role = $ b_String.text; 


					
					
					
					
				// Transfer Rate information to Protobuf overview:
				//	1. Get the Part_ID for the part in this event
				//  2. Add all info to Protobuf, quoting all IDs. 
					
				//	1. Get the Part_ID for the part in this event from the Interface or create a new one if none already exists
	        	$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Current_Part_ID 
	        		= static_cast <Evolvix::Part_ID> (
		        		Quest_Input->Get_Part_ID(	static_cast <long> ( 	
		        			$c_QuestFile::Current_Namespace_ID	),    // provide namespace context
		                    $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Name , 	// currently used name of the Part
		                    "" , // UserIndex (of the Part); should remain empty, as this information is not available here.
	                        "" , 		// SubCategory_Name   
	                        0 )  		// SubCategory_ID
	                ) ;
					
				//  2. Add all info to Protobuf, quoting all IDs. 
				// TODO The following function should be called something like
				// 				Action_Does_Transform___Add_Part_Transforming_Event
				// and it should take all the other info that describes an event.
        		Quest_Input->	Add_Part_Transformation (	
        				static_cast <Evolvix::Item_ID>   ( 	$c_QuestFile::Current_Namespace_ID	),    				//  essential bigger namespace context
        				static_cast <Evolvix::Action_ID> ( 	$c_Action_Statement::Currently_Parsed_Action_ID	),    	//  essential smaller actioncontext
        				$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Name ,							//  we could also give the Part_ID since we have it here...
 						$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Change_Sign  ,					//     "-1.0",    // TODO string				// increase or decrease in amount by this action?
						$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_Change_Size  ,			//  	"-1.0", 	  // TODO string			change of Amount; TODO: resolve if this includes the sign or not?
						$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_for_Propensity  	,		// 	"1.0", 		  // TODO string	 For catalysts the Amount does not change, but they contribute to propensity calculations.
						// The following is needed for Rate Instantiations:  Role as known to Rate Equations:       Dollar   i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Role  ,   Replace leading Dollar with text to avoid screwups...
						$i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Interaction_Type    			// Which is it? Consuming, Producing, Modifying, Inhibiting, Stimulating?
								
                                   ,
                                   // For dynamically filtering messages as in parser: Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) 
                                   Debug_Parser_Verbosity_Current, // const long   Debug_Parser_Verbosity_Current__Current_code_number_vpar , 
                                   static_cast<long>(DebugParser__DetailData_Initialization_enum ) // const long  DebugParser__DetailData_Initialization_enum_code_number_vpar

				
				) ;	
				
	 		




				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Event: Part"
						  << "   Name = "  << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Name  
						  << "   ID = "  << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Current_Part_ID 
						  << "   Sign = " << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Change_Sign  
						  << "   Change = " << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_Change_Size  
						  << "   Propensity = " << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Amount_for_Propensity  
						  << "   Role = " << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Role  
						  << "   Interact = " << $i_Action_Does_Transform_Parts_x_Event_Consuming_Part::Part_Interaction_Type  
						  << std::endl; 
		}
			} 
	;




 	
i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter
	scope {       	 
      	std::string ParameterRoleType_demanded_by_Rate; 
      	std::string ParameterValue_given_by_Action; 
    }
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterRoleType_demanded_by_Rate = "";
		$i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterValue_given_by_Action = "";
		// DEBUG:   
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter \n";
		}
	}
	:	d_ParameterRoleType_demanded_by_Rate ws* '=' ws* d_ParameterValue_given_by_Action  (ws* b_Units )? 
	 		{   // Do we need this C++ block??
	 		 	$i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterRoleType_demanded_by_Rate = $d_ParameterRoleType_demanded_by_Rate.text; 
	 		 	$i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterValue_given_by_Action = $d_ParameterValue_given_by_Action.text; 
				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Rate Equation Input:"
						  << "    Type = "  << $i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterRoleType_demanded_by_Rate  
						  << "    Value = " << $i_Action_Does_Transform_Parts_x_Rate_Equation_Input_Parameter::ParameterValue_given_by_Action  
						  << std::endl; 
		}
			} 
	;

d_ParameterRoleType_demanded_by_Rate :	old_IDENTIFIER ;
d_ParameterValue_given_by_Action :	b_Number_Unsigned ; // b_String ;  /// b_Number_Unsigned

 	
i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward
	scope {       	 
      	std::string Rate_Equation_Name_Forward; 
    	}
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward::Rate_Equation_Name_Forward = "MassAction";
		// DEBUG:  
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward \n";
		}
	}
	:	b_String //  // old_IDENTIFIER
	 		{   // Do we need this C++ block??
	 		 	$i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward::Rate_Equation_Name_Forward = $b_String.text; 
				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Forward Equation Name = "  << $i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Forward::Rate_Equation_Name_Forward  << std::endl; 
		}
			} 
	;
	
 	
i_Action_Does_Transform_Parts_x_Rate_Equation_Name_Reverse :	b_String   ;

 	
i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward
	scope {       	 
      	std::string Rate_MassAction_Constant_Forward; 
    	}
	@init
	{		 
		$i_Action_Does_Transform_Parts::Rate_MassAction_Constant_Forward = "1";  //  this should have already been initialized
		// was $ i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward::Rate_MassAction_Constant_Forward = "1";
		// DEBUG:   
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward \n";
		}
	}
	:	b_Number_Unsigned // b_Number_Unsigned // b_Float_Unsigned // b_Number_Unsigned // b_String
	 		{  // was  $ i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward::Rate_MassAction_Constant_Forward = $ b_Number_Unsigned.text; 
	 		   
	 		   
	 		   //now: store in action
	 		   $i_Action_Does_Transform_Parts::Rate_MassAction_Constant_Forward = $b_Number_Unsigned.text; 
	 		
	 		
				
				////// below was transfer to protobuff. NOW: do that in action to allow default rate of Zero.
				
								// // Transfer Rate information to Protobuf
								// // TODO : Add Subcategory Info here?
				
								// // TODO The following function should be called 
								// // 				Action_Does_Transform___Add_Mass_Action_Rate_Forward
        						// Quest_Input->	Add_Rate(	
        						// // newish		$ i_Action_Does_Transform_Parts::Rate_MassAction_Constant_Forward   ,    			//  payload rate
        						// // old		$ i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Forward::Rate_MassAction_Constant_Forward   ,    			//  payload rate
        						// 		static_cast <Evolvix::Action_ID> ( 	$ c_Action_Statement::Currently_Parsed_Action_ID	),    	//	essential ID	 
        						// 		static_cast <Evolvix::Item_ID>   ( 	$ c_QuestFile::Current_Namespace_ID	),    				//  essential context
        						// 		$ i_Action_Does_Transform_Parts::RateEquationIdentifier_Forward  ,    			//	Pre-set Mass action TODO: leave the presetting here or where... ? TODO: Check if this goes to UserName
                				//         $ c_Action_Statement::UserIndex , // TODO: This shouldn't be here.. 
                				//         "" , 		// SubCategory_Name   
                				//         0 ) ;		// SubCategory_ID
				
				
	 		
	 		
	 		
	 		
	 		
	 		
				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Forward MassAction Rate = "  << $i_Action_Does_Transform_Parts::Rate_MassAction_Constant_Forward  << std::endl; 
		}
			} 
	;
i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Reverse
	scope {       	 
      	std::string Rate_MassAction_Constant_Reverse; 
    	}
	@init
	{		
		$i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Reverse::Rate_MassAction_Constant_Reverse = "1";
		// DEBUG:  
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			std::cout << "--- Found beginning of:   i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Reverse \n";
		}
	}
	:	b_Number_Unsigned // b_Float_Unsigned// b_Number_Unsigned
	 		{   $i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Reverse::Rate_MassAction_Constant_Reverse = $b_Number_Unsigned.text; 
				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Reverse MassAction Rate = "  << $i_Action_Does_Transform_Parts_x_Rate_MassAction_Constant_Reverse::Rate_MassAction_Constant_Reverse  << std::endl; 
		}
			} 
	;


	
///////////////////////////////// Action Statement End //////////////////////////////////////////


//////// Lion 2017-08-16 Start of redesign eCalc Expression Parser //////////////////


eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint 
	// Unique and (parser-) universal arithmetic expression access point.
	// ALL expressions parsed anywhere in this parser MUST go through this rule
	// ONLY ONE such HIGH-LEVEL expression parsing environment can be active
	// at any point in time for any position in the code. 
	//
	// ===> These expressions MUST NOT contain other syntax that would allow
	//	hiding furtherly nested other epressions inside of this expression.
	//	The idea is to create a unique stand out environment that is easy to 
	//	isolate from the rest of the other Evolvix syntax.
	//
	// Do all Entry-Top-Cleanup-Debug-etc Tasks here
	// Else this is just a pass through to facilitate setting global 
	// expression parsing result variables.
	//
	// Why all this? Make it easier to educate users on how to enter arithmetics.
	//
	scope 
	{ 	// since this should only be active exactly once or less at any given time,
		// the variables listed here are as good as global.
		// In this ANTLR context global variables are used to 
		// make them easier to access elsewhere in the parser.
		
      		 std::string 	ArithmeticExpression_Text_DirectLocal_Parse  ; 
      		 long		ExpressionsParsed_LocalCount_WholeTopOK ; 	// Moving forward, alternatives are clear: it either worked or it didn't
      		 

	}
	@init
	{	
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
			ELOG( STATE_KEY ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint >>>>>"    
			;
		}
	
	
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {

			ELOG( DEBUG_ALL ) << "Log Parser eCalc_ArithmeticExpression: TopEntry PreReset ***** ";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//

			ELOG( STATE_MID ) 
			<< "Log Parser eCalc_ArithmeticExpression: TopEntry PRE-Reset DataDump 1111111 of expression-related parser-wide variable group eParseVar_eCalc_... \n"    // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "..._LatestParse_Count_of_ExprErrors   :  " << eParseVar_eCalc_LatestParse_Count_of_ExprErrors  << "\n" 
			<< "..._LatestParse_FullText_ErrorReport  :  " << eParseVar_eCalc_LatestParse_FullText_ErrorReport << "\n" 
			<< "..._LatestParse_FullText_FromEvolvix  :  " << eParseVar_eCalc_LatestParse_FullText_FromEvolvix << "\n" 
			<< "..._Transformed_FullText_ForMuParser  :  " << eParseVar_eCalc_Transformed_FullText_ForMuParser  << "\n" 
			<< "..._Transformed_FullText_ForVfGenXML  :  " << eParseVar_eCalc_Transformed_FullText_ForVfGenXML << "\n" 
			<< "..._Transformed_FullText_ForLLVMintR  :  " << eParseVar_eCalc_Transformed_FullText_ForLLVMintR << "\n" 
			<< "... State of expression parser:\n" 
			<< "..._LatestParse_is_WaitingForStart    :  " << eParseVar_eCalc_LatestParse_is_WaitingForStart   << "\n" 
			<< "..._LatestParse_is_WorkingOnProgress  :  " << eParseVar_eCalc_LatestParse_is_WorkingOnProgress << "\n" 
			<< "..._LatestParse_is_DoneAddingSymbols  :  " << eParseVar_eCalc_LatestParse_is_DoneAddingSymbols << "\n" 
			<< "..._LatestParse_is_WrappedByMove2EIR  :  " << eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR << "\n" 
			<< "... FullExpressions & Fragments parsed:\n" 
			<< "..._in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK :  " << eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK << "\n" 
			<< "..._in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  :  " << eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK << "\n" 
			<< "..._in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "... Omissions+Violations:\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK           :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionRecommendation         :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionMustExistRule          :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule << "\n" 
            		<< "\n" ;
						
		}
				 			
				 			

							
							        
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
	     	eParseVar_eCalc_LatestParse_is_WaitingForStart    = false ;	// true -> false : LatestParse_is_WaitingForStart  : Starts NOW	True if  WorkingOnProgress = False and WrappedByMove2EIR = True
	     	eParseVar_eCalc_LatestParse_is_WorkingOnProgress  = true; 	// false -> true : LatestParse_is_WorkingOnProgress:  	True while WaitingForStart = False and DoneAddingSymbols = False
	     	eParseVar_eCalc_LatestParse_is_DoneAddingSymbols  = false ;  	// true -> false : LatestParse_is_DoneAddingSymbols:    True while WaitingForStart = False and DoneAddingSymbols = False
	     	eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR  = false ;	// maybe true -> false : LatestParse_is_WrappedByMove2EIR:    False since WaitingForStart, True after FnCall places Parse into EIR
	     	eParseVar_eCalc_LatestParse_Count_of_ExprErrors   = 0;		// LatestParse_Count_of_ExprErrors : >0 only if any problems exist. Details go into next report string 
	     	eParseVar_eCalc_LatestParse_FullText_ErrorReport  = "" ; 	// LatestParse_FullText_ErrorReport: Accumulate all problem related info here.
	        
					
		// eCalc_ArithmeticExpression - Existence management for ErrorReporting and increasing Backwards Compatibility
		eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK    = 0; // as judged by the ANTLR implementation for now
		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK    = 0; //  ANTLR implementation could complete these fractions of the Parse
	
		
		
		
		// Reset all that is needed for parsing a new arithmetic expression
		$eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ArithmeticExpression_Text_DirectLocal_Parse  = "" ; // store here the final result  
      		$eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ExpressionsParsed_LocalCount_WholeTopOK      = 0  ; // Moving forward, alternatives are clear: it either worked or it didn't
      		
      		
      		
      		
		// eCalc_ArithmeticExpression - Existence management for ErrorReporting and increasing Backwards Compatibility
		// These ArithmeticExpressions_ParseTry counters are cumulative, i.e. they include all successful attempts too. 
			eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpressions_ParseTry    =      // To provide overview of futile attempts to interpret calc expressions
			eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpressions_ParseTry + 1; 	//  ANTLR implementation attempted to  Parse
			 
			eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpressions_ParseTry    = 	// To provide overview of futile attempts to interpret calc expressions
			eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpressions_ParseTry + 1; 	//  ANTLR implementation attempted to  Parse
			 
       		
		
	
		// Error Reporting Init Checkpoint. 
		
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
	
		ELOG( DEBUG_ALL ) << "Log Parser eCalc_ArithmeticExpression: TopEntry POST-Reset ***** ";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
	
	
		ELOG( STATE_MID ) 
			<< "Log Parser eCalc_ArithmeticExpression: TopEntry POST-Reset DataDump 2222222 of expression-related parser-wide variable group eParseVar_eCalc_... \n"    // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "..._LatestParse_Count_of_ExprErrors   :  " << eParseVar_eCalc_LatestParse_Count_of_ExprErrors  << "\n" 
			<< "..._LatestParse_FullText_ErrorReport  :  " << eParseVar_eCalc_LatestParse_FullText_ErrorReport << "\n" 
			<< "..._LatestParse_FullText_FromEvolvix  :  " << eParseVar_eCalc_LatestParse_FullText_FromEvolvix << "\n" 
			<< "..._Transformed_FullText_ForMuParser  :  " << eParseVar_eCalc_Transformed_FullText_ForMuParser  << "\n" 
			<< "..._Transformed_FullText_ForVfGenXML  :  " << eParseVar_eCalc_Transformed_FullText_ForVfGenXML << "\n" 
			<< "..._Transformed_FullText_ForLLVMintR  :  " << eParseVar_eCalc_Transformed_FullText_ForLLVMintR << "\n" 
			<< "... State of expression parser:\n" 
			<< "..._LatestParse_is_WaitingForStart    :  " << eParseVar_eCalc_LatestParse_is_WaitingForStart   << "\n" 
			<< "..._LatestParse_is_WorkingOnProgress  :  " << eParseVar_eCalc_LatestParse_is_WorkingOnProgress << "\n" 
			<< "..._LatestParse_is_DoneAddingSymbols  :  " << eParseVar_eCalc_LatestParse_is_DoneAddingSymbols << "\n" 
			<< "..._LatestParse_is_WrappedByMove2EIR  :  " << eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR << "\n" 
			<< "... FullExpressions & Fragments parsed:\n" 
			<< "..._in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK :  " << eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK << "\n" 
			<< "..._in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  :  " << eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK << "\n" 
			<< "..._in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "... Omissions+Violations:\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK           :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionRecommendation         :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionMustExistRule          :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule << "\n" 
            		<< "\n" ;
		}
	
	}	
	
	
	@after
	{
	
	
	if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
	
		ELOG( DEBUG_ALL ) << "Log Parser eCalc_ArithmeticExpression: TopExit PRE-Finalize ***** ";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
	
	
	
		ELOG( STATE_MID ) 
			<< "Log Parser eCalc_ArithmeticExpression: TopExit PRE-Finalize DataDump 3333333 of expression-related parser-wide variable group eParseVar_eCalc_... \n"    // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "..._LatestParse_Count_of_ExprErrors   :  " << eParseVar_eCalc_LatestParse_Count_of_ExprErrors  << "\n" 
			<< "..._LatestParse_FullText_ErrorReport  :  " << eParseVar_eCalc_LatestParse_FullText_ErrorReport << "\n" 
			<< "..._LatestParse_FullText_FromEvolvix  :  " << eParseVar_eCalc_LatestParse_FullText_FromEvolvix << "\n" 
			<< "..._Transformed_FullText_ForMuParser  :  " << eParseVar_eCalc_Transformed_FullText_ForMuParser  << "\n" 
			<< "..._Transformed_FullText_ForVfGenXML  :  " << eParseVar_eCalc_Transformed_FullText_ForVfGenXML << "\n" 
			<< "..._Transformed_FullText_ForLLVMintR  :  " << eParseVar_eCalc_Transformed_FullText_ForLLVMintR << "\n" 
			<< "... State of expression parser:\n" 
			<< "..._LatestParse_is_WaitingForStart    :  " << eParseVar_eCalc_LatestParse_is_WaitingForStart   << "\n" 
			<< "..._LatestParse_is_WorkingOnProgress  :  " << eParseVar_eCalc_LatestParse_is_WorkingOnProgress << "\n" 
			<< "..._LatestParse_is_DoneAddingSymbols  :  " << eParseVar_eCalc_LatestParse_is_DoneAddingSymbols << "\n" 
			<< "..._LatestParse_is_WrappedByMove2EIR  :  " << eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR << "\n" 
			<< "... FullExpressions & Fragments parsed:\n" 
			<< "..._in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK :  " << eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK << "\n" 
			<< "..._in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  :  " << eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK << "\n" 
			<< "..._in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "... Omissions+Violations:\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK           :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionRecommendation         :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionMustExistRule          :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule << "\n" 
            		<< "\n" ;
		}	
	
	
	
	
	
	         // Parsing is done; what follows is wrapping up to save the results.	
	         eParseVar_eCalc_LatestParse_is_WorkingOnProgress = false ; 		
	         	// InProgress  True while WaitingForStart and Completed = False
	         	
	         eParseVar_eCalc_LatestParse_is_DoneAddingSymbols = true ;  		
	         	// Completed:   True while ( WaitingForStart = False , Completed = False)
		
		// The final upload cannot happen here, since this rule could be called 
		// from many places. Thus, the next variable cannot be set appropriately here. 
		// This needs to be done somewhere else (==> and creates a check for 
		// the outside on whether all has been moved properly.) 
		// *** Remains for now : ***   	
		//	eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR  = false ; // later --> true ;   
		//	eParseVar_eCalc_LatestParse_is_WaitingForStart    = false ; // later --> true ;  
		// Both should only be set to   True   after the right FnCall places ParseProduct into EIR

		
		// Save all output in a form that is easy to access by the code that
		// called this rule (e.g. to copy it all back to the EIR). 
	
			if ( 	$eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ExpressionsParsed_LocalCount_WholeTopOK == 0 ) {
			// then parsing this expression was unsuccessful and some serious error needs to be raised 
			// it is hard to say, whether the user (poor typing) or the developers failed 
			// until the parser is tested out fully. Thus both warnings will remain in place for now. 
			
			// Write an Error to Log, usually this is a User error (but only after the parser works):
			ELOG( ERROR_BY_USER ) 
				<< "Log Parser eCalc_ArithmeticExpression: TopExit AfterCompletion of Parse "
				<<"***** Error: There was a problem with parsing this Arithmetic Expression: "
				<< $text ;   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			ELOG( ERROR_BY_CODER ) 
				<< "Log Parser eCalc_ArithmeticExpression: TopExit AfterCompletion of Parse; Could not be parsed, possibly due to a syntax error on part of the user"
				<<"***** Error: In case the error in this Arithmetic Expression is not "
				<<"easily resolved, please send a copy of this message and your "
				<<"offending source code line to http://evolvix.org/contact/bug-report "
				<<" including this attempt to parse the Arithmetic Expression: "
				<< $text ;   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			
			eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule =
			eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule   + (1) ; 


		} else {
			if (  $eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ExpressionsParsed_LocalCount_WholeTopOK      == 1 )  
			{
	
				//  parsing the expression was successful and the result should be saved
	
				//  Dangerous operation, since Dollar text could be anything 
				//  However, we know here that it must contain some successful parse 
				//  ( since ExpressionsParsed_LocalCount_WholeTopOK  is used to keep track )
				//  Using dollar text is a hack here; it can only ever be used once in this ANTLR grammar file....
				//  
				eParseVar_eCalc_LatestParse_FullText_FromEvolvix   = $text  ; // <<<--- The BIG TRANSACTION IS HERE  <<<---  ***************
				
				$eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ArithmeticExpression_Text_DirectLocal_Parse  = 
							eParseVar_eCalc_LatestParse_FullText_FromEvolvix ;
			
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>( DebugParser__Category_Initialization_PrintAfter_enum ) ) {
		
					ELOG( DEBUG_ALL ) 
						<< "Log Parser eCalc_ArithmeticExpression: TopExit AfterCompletion of this Parse: "
						<< eParseVar_eCalc_LatestParse_FullText_FromEvolvix ;
						;   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
				}	
		
				
				// eCalc_ArithmeticExpression - Existence management for ErrorReporting and increasing Backwards Compatibility
				// These ArithmeticExpressions_ParseTry counters are cumulative, i.e. they include all successful attempts too. 
				eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop    =      // To provide overview of futile attempts to interpret calc expressions
				eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop + 1; 	//  ANTLR implementation attempted to  Parse
				 
				eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop    = 	// To provide overview of futile attempts to interpret calc expressions
				eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop + 1; 	//  ANTLR implementation attempted to  Parse
							
				
				
			} else {
			
			// in this case there were too many parses (>1): unclear how such a condition could arise here. => throw programming errors. 

			// HELP
			ELOG( ERROR_BY_CODER ) 
				<<  "Log Parser eCalc_ArithmeticExpression: TopExit AfterCompletion of Parse: " << $text 
				<<  " This came from supposedly osedly " << $eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ExpressionsParsed_LocalCount_WholeTopOK 
				<<   " parsed Expressions (or equivalents).  It is unclear how that could have happened."
				<<  " Please send a copy of this message and related source code to http://evolvix.org/contact/bug-report "
				;;   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			
			
			
			ELOG( ERROR_BY_CODER  ) 
				<< "Log **** This is so wrong it does not even exist. ************ eCalc_ArithmeticExpressionTop  ******** " ;
		} }
							
		// eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK      = 0; // To help with counting various types of implicit calc expressions related syntax use-cases 
		// eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation    = 0; // To help prepare for long-term Evolvix syntax with respect to implicit calc expressions.
		// eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule     = 0; // To help with counting various types of implicit calc expressions related errors 
		
		
		
		
	if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
	
		ELOG( DEBUG_ALL ) << "Log Parser eCalc_ArithmeticExpression: TopExit POST-Finalize ***** ";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
		
		ELOG( STATE_MID ) 
			<< "Log Parser eCalc_ArithmeticExpression: TopExit POST-Finalize DataDump 4444444 of expression-related parser-wide variable group eParseVar_eCalc_... \n"    // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "..._LatestParse_Count_of_ExprErrors   :  " << eParseVar_eCalc_LatestParse_Count_of_ExprErrors  << "\n" 
			<< "..._LatestParse_FullText_ErrorReport  :  " << eParseVar_eCalc_LatestParse_FullText_ErrorReport << "\n" 
			<< "..._LatestParse_FullText_FromEvolvix  :  " << eParseVar_eCalc_LatestParse_FullText_FromEvolvix << "\n" 
			<< "..._Transformed_FullText_ForMuParser  :  " << eParseVar_eCalc_Transformed_FullText_ForMuParser  << "\n" 
			<< "..._Transformed_FullText_ForVfGenXML  :  " << eParseVar_eCalc_Transformed_FullText_ForVfGenXML << "\n" 
			<< "..._Transformed_FullText_ForLLVMintR  :  " << eParseVar_eCalc_Transformed_FullText_ForLLVMintR << "\n" 
			<< "... State of expression parser:\n" 
			<< "..._LatestParse_is_WaitingForStart    :  " << eParseVar_eCalc_LatestParse_is_WaitingForStart   << "\n" 
			<< "..._LatestParse_is_WorkingOnProgress  :  " << eParseVar_eCalc_LatestParse_is_WorkingOnProgress << "\n" 
			<< "..._LatestParse_is_DoneAddingSymbols  :  " << eParseVar_eCalc_LatestParse_is_DoneAddingSymbols << "\n" 
			<< "..._LatestParse_is_WrappedByMove2EIR  :  " << eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR << "\n" 
			<< "... FullExpressions & Fragments parsed:\n" 
			<< "..._in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK :  " << eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK << "\n" 
			<< "..._in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  :  " << eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK << "\n" 
			<< "..._in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
			<< "..._in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
			<< "... Omissions+Violations:\n" 
			<< "..._in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK           :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionRecommendation         :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation << "\n" 
			<< "..._in_AllFiles_CountViolations_of_ExpressionMustExistRule          :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule << "\n" 
            		<< "\n" ;
	}	
	
	
			
		
		
		
		
		
		
	}
	:	
			

		// No parsing here, but all parsing tasks pass through here
		// Expect all before and after Top Parenthesis to be  
		// removed when arriving here (nicer pretty printing).
					
		// Rule above is expected to consume all white space up to here. This rule should not consume whitespace after here.
		// This is to keep the expression well-contained in its bracket (without trailing huge ws) and thus read for easier plotting.
		
		// Do not search for parts in this expression here; these must be identified later by
		// a Transformer, to guarantee all have been read in. Here: focus on reading in the string ready for use in MuParser.
		
		( 	eCalc_ArithmeticExpression_in_Parentheses	
			{ 
				$eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ExpressionsParsed_LocalCount_WholeTopOK = 
				$eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint::ExpressionsParsed_LocalCount_WholeTopOK + 1 ; // detects that parsing occurred!
				
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   =  
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
			} 
		) 	// Counters will only move, when actual rule is recognized. 
		
	{ 	// Execute during parsing --- but rules are less clearly defined. ==> do not use this here for now
	}
	;



eCalc_ArithmeticExpression_in_Parentheses
	:	
		// Lion 2017-08-16  W7: 
		// Do NOT include Sum, Product, Number, 
		// DotPrefix_Identifier, DotPrefixQuoted_Identifier, 
		// or Function_Keyword_LetterInitials THEY ALL increase confusion 
		
		// Fundamentally Arithmetic Expressions are lists of 
		// 		'counts' that exists,
		// Hence the natural entry level of Arithmetic Expressions
		// is the count (and by extensions the Sum).
		// The repetitive operations (Sum, Product) and 
		// simple elements (Number, Name, ...) are
		// excluded from these lists, because they would mislead the parser
		// into too much redundant checking (as they show up every where).
		
		'('
		wsr 		
		(
		  eCalc_Difference
		| eCalc_Quotient
		| eCalc_ExponentOperatorResult
		| eCalc_RootOperatorResult
		| eCalc_LogarithmOperatorResult
		) 
		// wsr 
		')'
		
			{ 
				
				eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK   = 
		 		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  + 1 ; 	//  fragments of this expression that are parse OK.

				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   =  
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
			} 		
	;

eCalc_Difference
	:  (  
		(  	eCalc_Sum) ? 
		// eCalc_ArithmeticExpression_in_Parentheses 
		
		( 	'-' wsr
			
			(	(	eCalc_Product
			
			//	|	eCalc_Number				   // equivalent to anonymous content 	 = fill in lambda calculus
			//	|	eCalc_DotPrefix_Identifier		   // equivalent to label that could point to content elsewhere = wildcard in lambda calculus	
			//	|	eCalc_ArithmeticExpression_in_Parentheses  // equivalent to anonymous identifier = form in lambda calculus
				)
			
				{ 
				eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK   = 
		 		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  + 1 ; 	//  fragments of this expression that are parse OK.

				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   =  
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				} 	
			)	
			wsr
			
		)?
		
	     ) 	//  
	{
	}
	;
	
	
	

eCalc_Quotient
	:  (  
		(  	 eCalc_Product wsr )
		// eCalc_ArithmeticExpression_in_Parentheses 
		
		( 	 '/' wsr
			
			(	(	// eCalc_Product  would be confusing here; thus insert all what a Product could be: 
			
			 		eCalc_Number				   // equivalent to anonymous content 	 = fill in lambda calculus
				|	eCalc_DotPrefix_Identifier		   // equivalent to label that could point to content elsewhere = wildcard in lambda calculus	
				|	eCalc_ArithmeticExpression_in_Parentheses  // equivalent to anonymous identifier = form in lambda calculus
				|	eCalc_Keyword_Function_Call		   // named function
				)
			
				{ 
				eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK   = 
		 		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  + 1 ; 	//  fragments of this expression that are parse OK.

				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   =  
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				} 	
			)	
			wsr
		)?
		
	     ) 	//  
	{
	}
	;	

eCalc_ExponentOperatorResult
	:	
			'^' 

	{
	}
	; 
eCalc_RootOperatorResult
	:				'^/' 

	{
	}
	;
eCalc_LogarithmOperatorResult
	:				'^_' 

	{
	}
	;

eCalc_Number 	// Signs and Spaces are processed elsewhere 
		// Integers, FloatingPoints with or without exponent, 
		// Zeros, but no FlexiIndexes
	:	( b_Number_Unsigned )	//  
	{
	}
	;

	
// eCalc_DotPrefixQuoted_Identifier // Single DoubleQuotes ."x y z"
//	:	( eCalc_ArithmeticExpression_in_Parentheses )	//  
//	{ } ;	
	
eCalc_DotPrefix_Identifier	// From now on all Item Names start with '.'
	scope {
	      	std::string 	FinalString_old_IDENTIFIER; 
	      	std::string 	FinalString_eCalc_DotPrefix_Identifier; 
		long 		LineNumber; 
		long 		PositionInLine; 
		
    	}
	@init
	{		
		$eCalc_DotPrefix_Identifier::FinalString_old_IDENTIFIER 			= "NothingHere";  // is not anonymous and there is no guarantee what is here is an ID (which implying any existence)
		$eCalc_DotPrefix_Identifier::FinalString_eCalc_DotPrefix_Identifier 	= "NothingHere";  // is not anonymous (which implies existence)
		$eCalc_DotPrefix_Identifier::LineNumber 	= 0; 
		$eCalc_DotPrefix_Identifier::PositionInLine 	= 0; 
		// DEBUG:
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
		
			ELOG( DEBUG_ALL ) 
				<< "Log Parser DotPrefix_Identifier: TopEntry  >>>>> ";
					//		std::cout << "\n--- Found beginning of:   Basic Data for     eCalc_DotPrefix_Identifier \n";
		}
	}
	@after
	{	// DEBUG:
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			//std::cout 	<< "    Complete Content of:   Basic Data for     eCalc_DotPrefix_Identifier at Line "  << $ eCalc_DotPrefix_Identifier::LineNumber 
			//		<< " Position "  << $ eCalc_DotPrefix_Identifier::PositionInLine << " ==  "<< $ eCalc_DotPrefix_Identifier::FinalString_old_IDENTIFIER << std::endl;
		
						
			if ($eCalc_DotPrefix_Identifier::FinalString_old_IDENTIFIER 	== "NothingHere") 
			{
					$eCalc_DotPrefix_Identifier::FinalString_old_IDENTIFIER 		= "";
				ELOG( DEBUG_ALL ) 
					<< "Log Parser DotPrefix_Identifier: TopExit Found:   NothingHere <<<<<";
					
			} else {
				ELOG( DEBUG_ALL ) 
					<< "Log Parser DotPrefix_Identifier: TopExit Found:   " 
					<< $eCalc_DotPrefix_Identifier::FinalString_eCalc_DotPrefix_Identifier 
					<< " (at line "  << $eCalc_DotPrefix_Identifier::LineNumber 
					<< ", pos "  << $eCalc_DotPrefix_Identifier::PositionInLine 				 
					<< ") <<<<< ";
			}
		
		}
					
	}	
	:	( PUNCT_DOT    old_IDENTIFIER )
	{   	
		$eCalc_DotPrefix_Identifier::FinalString_eCalc_DotPrefix_Identifier 		= $eCalc_DotPrefix_Identifier.text  ; // ->getText()  ; 
		$eCalc_DotPrefix_Identifier::FinalString_old_IDENTIFIER 		= $old_IDENTIFIER.text  ; 
	//	$ eCalc_DotPrefix_Identifier::LineNumber 		= $ old_IDENTIFIER.line ; 
	//	$ eCalc_DotPrefix_Identifier::PositionInLine 		= $ old_IDENTIFIER->get_charPositionInLine() ; 
		
		// DEBUG
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(  DebugParser__BasicData_Level_4_enum  ) ) 
		{   
  			std::cout  
  			<< "  eCalc_DotPrefix_Identifier  old_IDENTIFIER =   "  << $old_IDENTIFIER.text  << std::endl  
  			<< "  eCalc_DotPrefix_Identifier  old_IDENTIFIER =   "  
  			<< $eCalc_DotPrefix_Identifier::FinalString_old_IDENTIFIER  << std::endl  
  			<< "  eCalc_DotPrefix_Identifier  FinalString_eCalc_DotPrefix_Identifier =   "  
  			<< $eCalc_DotPrefix_Identifier::FinalString_eCalc_DotPrefix_Identifier  << std::endl  
  			
  			 ; 
		}
	}	
	



  ;
  




	

		
eCalc_Sum // AdditionOpResult
	:	( 	( '+' wsr )?
	
			(	eCalc_Product
			// |	eCalc_DotPrefix_Identifier
			// |	eCalc_Number
			// |	eCalc_ArithmeticExpression_in_Parentheses
			)
			
		)
		(
			(  wsr '+' wsr  )
			
			(	
				(	eCalc_Product
				// |	eCalc_DotPrefix_Identifier
				// |	eCalc_Number
				// |	eCalc_ArithmeticExpression_in_Parentheses
				)

				{ 
				eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK   = 
		 		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  + 1 ; 	//  fragments of this expression that are parse OK.

				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   =  
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				} 	
			)	
			// wsr

		)*
	{
	}
	;
	

		
eCalc_Product 
// MultiplicationOpResult
	:	( 	
	
			(	eCalc_Number				   // equivalent to anonymous content 	 = fill in lambda calculus
			|	eCalc_DotPrefix_Identifier		   // equivalent to label that could point to content elsewhere = wildcard in lambda calculus	
			|	eCalc_ArithmeticExpression_in_Parentheses  // equivalent to anonymous identifier = anonymous form = function in lambda calculus
			|	eCalc_Keyword_Function_Call		   // named function
			)
			
		)
		(
			( wsr '*' wsr  )
			
			(	(	eCalc_Number				   // equivalent to anonymous content 	 = fill in lambda calculus
				|	eCalc_DotPrefix_Identifier		   // equivalent to label that could point to content elsewhere = wildcard in lambda calculus	
				|	eCalc_ArithmeticExpression_in_Parentheses  // equivalent to anonymous identifier = form in lambda calculus
				|	eCalc_Keyword_Function_Call		   // named function
				)
			
				{ 
				eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK   = 
		 		eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  + 1 ; 	//  fragments of this expression that are parse OK.

				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts   = 
				eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts   =  
				eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts + 1; 	// To provide overview of calc expression complexity by counting all fragments in all parsed expressions
				} 	
			)	

		)*
	{
	}
	;
	
		

eCalc_Keyword_Function_Call		// all start with a letter from now on
	:   (	( 
			'log10' 
		| 	'log2'
		| 	'LogE'
		| 	'Log2'
		| 	'Log10'
		
		)
		wso '(' eCalc_Product   ')')	//  
	{
	}
	;
	
	
	/*
eCalc_Term 	// Single Element of Sum as needed for Addition 
	:	( eCalc_ArithmeticExpression_in_Parentheses )	//  
	{
	}
	;
eCalc_Factor 	// Single Element of Product as needed for Multiplication 
	:	( eCalc_ArithmeticExpression_in_Parentheses )	//  
	{
	}
	;


	*/
	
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
	:	( 	ws_single	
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
	:	( 	ws_single	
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
	:	( 	ws_single	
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
	:	( 	ws_single	
			{ 
				$wso::WhitespaceCounter_Local = 
				$wso::WhitespaceCounter_Local + 1 ; 
				
				// std::cout << "WSMcount++";
			} 
		)*	// Counter will only move, when actual ws is recognized. 
		
	
	;	


ws_single
	
		// @ after
		// see DEBUG output below for indicating positions of recognized whitespaces
		// 
		// Higher level Functions will : Output a warning to log and screen 
		// IFF there was NO whitespace where one was expected.  
		// ==> Goal: Train users to work with Evolvix Whitespace
		
		
	:
			// Later: Todo integrate Comments ...
			// COMMENT_MULTI_LINE_NESTED_Unimportant   
			// Must follow after Multi line comment to avoid allowing Single line comments to mask multi-line comments in "//  !!/ " 
			// old_COMMENT_SINGLE_LINE 

	 	(	// should be equivalent to ws
			( 	old_LINE_ENDING 
			{
				// Execute for live visualization of Whitespace positions
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
					
					// Remember the last potential whitespace single position, that may not have been parsed	
					ELOG( STATE_ALL ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
						<< "WS-le: "    // Indicate to users that any whitespace was recognized, where "w" stands for old_SPACE_TAB and "W" for old_LINE_ENDING etc.
					//	<< "line"    <<  ( 0 + $ old_LINE_ENDING.line  ) // ANTLR line 1 = 1st line in TextWrangler too
					//	<< ", pos"   <<  ( 1 + $ old_LINE_ENDING.pos ) //ANTLR pos0 = 1st char in line
					//	<< "line"    <<  ( 0 + $ old_LINE_ENDING->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
					//	<< ", pos"   <<  ( 1 + $ old_LINE_ENDING->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
						; 
					// std::cout << "Wle" ; // << std::endl
					// << " line ending  LineNumber = "  << ( 0 + $ old_LINE_ENDING->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
					// << " line ending  Position = "   <<  ( 1 + $ old_LINE_ENDING->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
					// << " parsed   ->"  << $ old_LINE_ENDING->getText() << "<-" << std::endl   
					
					//   Both of the following work in C++:  getCharPositionInLine  get_charPositionInLine
					//   TEST : see if they also work for missing parse text... (i.e. nothing there...)
					 	 			
				}	
	
				// to help tell user where spaces are missing:
				
			//	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   = 
			//	( 0 + $ old_LINE_ENDING.line ) ; // ANTLR line 1 = 1st line in TextWrangler too ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
			//	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   = 
			//	( 1 + $ old_LINE_ENDING.pos ) ;//ANTLR pos0 = 1st char in line ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;
	
					
			}
			)
		| 	
			(	old_SPACE_TAB
			{
				// Execute for live visualization of Whitespace positions
				if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__WhitespaceAndComments_Tracking_enum ) ) {
					
					// Remember the last potential whitespace single position, that may not have been parsed	
					ELOG( STATE_ALL ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
						<< "ws-st: "    // Indicate to users that any whitespace was recognized, where "w" stands for old_SPACE_TAB and "W" for old_LINE_ENDING etc.
					//	<< "line"    <<  ( 0 + $ old_SPACE_TAB->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
					//	<< ", pos"   <<  ( 1 + $ old_SPACE_TAB->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
						; 
					// std::cout << "Wst" ; // << std::endl
					// << " line ending  LineNumber = "  << ( 0 + $ old_SPACE_TAB->get_line() ) // ANTLR line 1 = 1st line in TextWrangler too
					// << " line ending  Position = "   <<  ( 1 + $ old_SPACE_TAB->get_charPositionInLine() ) //ANTLR pos0 = 1st char in line
					// << " parsed   ->"  << $ old_SPACE_TAB->getText() << "<-" << std::endl   
					
					//   Both of the following work in C++:  getCharPositionInLine  get_charPositionInLine
					//   TEST : see if they also work for missing parse text... (i.e. nothing there...)
					 				
				}	
	
				// to help tell user where spaces are missing:
			//	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_LineInFile   = 
			//	( 0 + $ old_SPACE_TAB->get_line() ) ; // ANTLR line 1 = 1st line in TextWrangler too ; // not specified if it worked or not; 0 = invalid; 1 = 1st line;
			//	eParseVar_Whitespace_in_ThisFile_LastAttemptToReadWhitespace_was_at_CharInLine   = 
			//	( 1 + $ old_SPACE_TAB->get_charPositionInLine() ) ;//ANTLR pos0 = 1st char in line ; // not specified if it worked or not; 0 = invalid; 1 = 1st char;
	
			}
			)
		)  
	;
			
			
		
	
		 		
//////// Lion 2017-08-16 End of redesign eCalc Expression Parser //////////////////

/* 

c_Calc_Evolvix_ElementaryArithmeticExpression_ExplicitCalc___WhiteSpaceTailMin1_ProcessedBelow  // elementary Calculation is already in brackets outside of here! 
// consuming all white space up to here. 
// in brackets, do not search for parts here; 
// must be identified later by Transformer, to guarantee all have been read in. Just read in the string to be used in MuParser.
	:	  ( ( 'calc' wsr ) | ( 'Calc'  wsr )   )
		  (  c_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere   ws* )
	;


c_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere 
	scope {       	 
      		//  declaring this here clashes with ANTLRs auto generated code - std::string Evolvix_ ElementaryArithmeticExpression_Returned;
      		 std::string Evolvix_ElementaryArithmeticExpression; 
    	}
	@init
	{	
	
		
		// DEBUG: 
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
			std::cout << "\n--- Found beginning of:   c_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc \n"
			<< "   Reset Global State of    Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt et al. (was: " 
			<< Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt << " )" << std::endl;
		}
	 			
 		     if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
					std::cout 	<< "     PRE_RESET --- Evolvix_CalcExpression_CurrentlyParsing State  = \n" 
							 <<  "      __Latest_CalcExpr_AsParsedInEvx_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4MuParser_Txt = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4vfGen_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt 	<<   " |\n"
							 <<  "      __NotYetStarted     = "  << Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted 		<<   " |\n"
							 <<  "      __InProgress        = "  << Evolvix_CalcExpression_CurrentlyParsing__InProgress 		<<   " |\n"
							 <<  "      __Completed         = "  << Evolvix_CalcExpression_CurrentlyParsing__Completed 			<<   " |\n"
							 <<  "      __UsedByMovingToEIR = "  << Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR 		<<   " |\n"
							 <<  "      __ErrorCount        = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorCount 		<<   " |\n"
							 <<  "      __ErrorMessages     = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages 		<<   "  |\n"
							 << std::endl
								; 
			}	

		
		$c_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere::Evolvix_ElementaryArithmeticExpression = ""; 
		//   Evolvix_ ElementaryArithmetic Expression_Returned = "( 0 )"; 
		
		
		
		// TURN ON the global bool FSM that tracks the current status of Evolvix_CalcExpression_CurrentlyParsing
        
	        // 2017-08-08 Global string for handing back Math Arithmetic expressions as a whole for further processing elsewhere. 
	        // Approach: make  one uniquely entered parser rule for expressions that will populate the global string for the last implicit Calc Expression parsed.
	        // So it is always easily accessible, like the verbosity settings. This is possible, because the parser is NOT parallel.  
	         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt = "" ;   // Latest_CalcExpr_AsParsedInEvx_Txt: The payload expr text as rceived from Evolvix. Others are Status variables for FSM keeping states safe: 
	         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt = "" ;   // Latest_CalcExpr_AsBuilt4MuParser_Txt: The payload expr text, as constructed by THIS ANTLR Parser for MuParser  
	         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt = "" ;   // Latest_CalcExpr_AsBuilt4vfGen_Txt: Construct as you go Translation for vfGen (vector-field Generator... xml syntax...)  
	         Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted = false  ; 	// NotYetStarted: True if InProgress = False and Used = True
	         Evolvix_CalcExpression_CurrentlyParsing__InProgress = true ; 		// InProgress  True while NotYetStarted and Completed = False
	         Evolvix_CalcExpression_CurrentlyParsing__Completed = false ;  		// Completed:   True while NotYetStarted = False , Completed = False
	         Evolvix_CalcExpression_CurrentlyParsing__ErrorCount  = 0 ;  		// ErrorCount: True only if there are any problems:  place msgs in string:
	         Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages = "" ; 		// ErrorMesages: accumulate all problem info here.
	         Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR = false;    // UsedByMovingToEIR: = False initially, untill calling it all to place it into EIR
	         

		// Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt was reset above
		
 			
 		     if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
					std::cout 	<< "     POST-RESET --- Evolvix_CalcExpression_CurrentlyParsing State  = \n" 
							 <<  "      __Latest_CalcExpr_AsParsedInEvx_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4MuParser_Txt = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4vfGen_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt 	<<   " |\n"
							 <<  "      __NotYetStarted     = "  << Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted 		<<   " |\n"
							 <<  "      __InProgress        = "  << Evolvix_CalcExpression_CurrentlyParsing__InProgress 		<<   " |\n"
							 <<  "      __Completed         = "  << Evolvix_CalcExpression_CurrentlyParsing__Completed 			<<   " |\n"
							 <<  "      __UsedByMovingToEIR = "  << Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR 		<<   " |\n"
							 <<  "      __ErrorCount        = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorCount 		<<   " |\n"
							 <<  "      __ErrorMessages     = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages 		<<   "  |\n"
							 << std::endl
								; 
			}	
		
		
 	}	@after
	{	
	
	 			
 		     if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
					std::cout 	<< "     AFTER-PARSING-BEFORE-CHANGE --- Evolvix_CalcExpression_CurrentlyParsing State  = \n" 
							 <<  "      __Latest_CalcExpr_AsParsedInEvx_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4MuParser_Txt = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4vfGen_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt 	<<   " |\n"
							 <<  "      __NotYetStarted     = "  << Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted 		<<   " |\n"
							 <<  "      __InProgress        = "  << Evolvix_CalcExpression_CurrentlyParsing__InProgress 		<<   " |\n"
							 <<  "      __Completed         = "  << Evolvix_CalcExpression_CurrentlyParsing__Completed 			<<   " |\n"
							 <<  "      __UsedByMovingToEIR = "  << Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR 		<<   " |\n"
							 <<  "      __ErrorCount        = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorCount 		<<   " |\n"
							 <<  "      __ErrorMessages     = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages 		<<   "  |\n"
							 << std::endl
								; 
			}	

	
	
	   // *************************** Dangerous operation, since Dollar text could be anything:
			Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt   = $text  ; 
			$c_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere::Evolvix_ElementaryArithmeticExpression = Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt; 

		if (  Debug_Parser_Verbosity_Current >= static_cast<long>( DebugParser__Category_Initialization_PrintAfter_enum ) ) {
			std::cout  << "    Complete   Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc   after parsing =    "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt <<  std::endl ; 
		}



		// TURN OFF the global bool FSM that tracks the current status of Evolvix_CalcExpression_CurrentlyParsing
        
	        // 2017-08-08 Global string for handing back Math Arithmetic expressions as a whole for further processing elsewhere. 
	        // Approach: make  one uniquely entered parser rule for expressions that will populate the global string for the last implicit Calc Expression parsed.
	        // So it is always easily accessible, like the verbosity settings. This is possible, because the parser is NOT parallel.  
	 //         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt = "" ;   // Latest_CalcExpr_AsParsedInEvx_Txt: The payload expr text as rceived from Evolvix. Others are Status variables for FSM keeping states safe: 
	 //         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt = "" ;   // Latest_CalcExpr_AsBuilt4MuParser_Txt: The payload expr text, as constructed by THIS ANTLR Parser for MuParser  
	 //         Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt = "" ;   // Latest_CalcExpr_AsBuilt4vfGen_Txt: Construct as you go Translation for vfGen (vector-field Generator... xml syntax...)  
	 //         Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted = true ; 	// NotYetStarted: True if InProgress = False and Used = True
	         Evolvix_CalcExpression_CurrentlyParsing__InProgress = false ; 		// InProgress  True while NotYetStarted and Completed = False
	         Evolvix_CalcExpression_CurrentlyParsing__Completed = true ;  		// Completed:   True while NotYetStarted = False , Completed = False
	   //       Evolvix_CalcExpression_CurrentlyParsing__ErrorCount  = 0 ;  		// ErrorCount: True only if there are any problems:  place msgs in string:
	  //        Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages = "" ; 		// ErrorMesages: accumulate all problem info here.
	   //       Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR = false;    // UsedByMovingToEIR: = False initially, untill calling it all to place it into EIR
	         
         	
		// DEBUG:
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Field_Summary_enum ) ) {
		  std::cout 	<< "    Complete Count of CalcExpression Errors:  " << Evolvix_CalcExpression_CurrentlyParsing__ErrorCount 
		  		<< " Errors:   " << Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages  << std::endl;
		}
		
		// DEBUG:
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Field_Summary_enum ) ) {
		  std::cout 	<< "    Complete Content of:   Basic Data for    Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt as set by Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc Dollar Text ==  "
		  			<< Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt << std::endl;
		}
		
		
 			
 		     if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
					std::cout 	<< "     AFTER-PARSING-POST-CHANGE --- Evolvix_CalcExpression_CurrentlyParsing State  = \n" 
							 <<  "      __Latest_CalcExpr_AsParsedInEvx_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4MuParser_Txt = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4MuParser_Txt 	<<   " |\n"
							 <<  "      __Latest_CalcExpr_AsBuilt4vfGen_Txt    = "  << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsBuilt4vfGen_Txt 	<<   " |\n"
							 <<  "      __NotYetStarted     = "  << Evolvix_CalcExpression_CurrentlyParsing__NotYetStarted 		<<   " |\n"
							 <<  "      __InProgress        = "  << Evolvix_CalcExpression_CurrentlyParsing__InProgress 		<<   " |\n"
							 <<  "      __Completed         = "  << Evolvix_CalcExpression_CurrentlyParsing__Completed 			<<   " |\n"
							 <<  "      __UsedByMovingToEIR = "  << Evolvix_CalcExpression_CurrentlyParsing__UsedByMovingToEIR 		<<   " |\n"
							 <<  "      __ErrorCount        = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorCount 		<<   " |\n"
							 <<  "      __ErrorMessages     = "  << Evolvix_CalcExpression_CurrentlyParsing__ErrorMessages 		<<   "  |\n"
							 << std::endl
								; 
			}	
		
		
	}	

// consuming all white space up to here, but none after here, to keep the expression well-contained in its bracket (without trailing huge ws).
// in brackets, do not search for parts here; 
// must be identified later by Transformer, to guarantee all have been read in. Just read in the string to be used in MuParser.
	:	  ( '(' ws+ c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow                                ')'  )   
 	{
		// Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt = $ c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow.text.c_str() ;
	// 	if ( $  c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow.text != "") {
		// 	Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt = $ c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow.text ;
			std::cout<< "Was here to set: Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt to " << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt << std::endl;
		// }
	}
	;

*/

/*
c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow
	:( 
		(      ('+' ws+ )?    c_Calc_Evolvix_AdditionToSum___WhiteSpaceTailMin1_ProcessedHere  ( '+' ws+  c_Calc_Evolvix_AdditionToSum___WhiteSpaceTailMin1_ProcessedHere  )*  )
	    // |  (  '(' ws+ '-' ws+  c_Calc_Evolvix_AdditionToSum___WhiteSpaceTailMin1_ProcessedHere  ')' ws+ ) 
	 )	
	//     |  ( '(' ws+  c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow  ')' ws+ )	
	;

c_Calc_Evolvix_AdditionToSum___WhiteSpaceTailMin1_ProcessedHere 
	:	
	
	 	( '('   '-' ws+ c_Calc_Evolvix_AdditionToSum___WhiteSpaceTailMin1_ProcessedHere     ')' ws+ )
	|	( '(' ws+  '+' ws+ c_Calc_Evolvix_AdditionToSum___WhiteSpaceTailMin1_ProcessedHere     ')' ws+ )
		
	|	(                  c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow        )
	|	( '(' ws+  '-' ws+ c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow    ')' ws+  )
	|	( '(' ws+  '+' ws+ c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow    ')' ws+ )
	
	// |	(            '-' ws+      c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow       )     // was c_Calc_ Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere
	|	( '(' ws+          c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow  ')' ws+ )     // was c_Calc_ Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere
	|	( '(' ws+  '+' ws+ c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow  ')' ws+ )  // was c_Calc_ Evolvix_ElementaryArithmeticExpression_ImplicitCalc___WhiteSpaceTailMin1_ProcessedHere
	
	;
	
c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow 
	:	c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere  ( '*' ws+  c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   )*
	;
c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere 
	:	
	                      (           c_Calc_Evolvix_Number_Unsigned___WhiteSpaceTailAll_ProcessedAbove          ws+ )
	|	( '(' ws+         '-' ws+ c_Calc_Evolvix_Number_Unsigned___WhiteSpaceTailAll_ProcessedAbove  ws+ ')' ws+ )
//	|	( '(' ws* '1' ws* '/' ws+ c_Calc_Evolvix_Number_Unsigned___ WhiteSpaceTailAll_ProcessedAbove ws* ')' ws+ )
	|	( '(' ws+         '+' ws+ c_Calc_Evolvix_Number_Unsigned___WhiteSpaceTailAll_ProcessedAbove  ws+ ')' ws+ )

	|	(                          c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove          ws+ )
	|	( '(' ws+  	   '-' ws+ c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove  ws+ ')' ws+ )
//	|	( '(' ws+  '1' ws* '/' ws+ c_Calc_Evolvix_IdentifierName___ WhiteSpaceTailAll_ProcessedAbove  ws+ ')' ws+ )
	|	( '(' ws+  	   '+' ws+ c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove  ws+ ')' ws+ )

	
	|	( '(' ws+  	   '-' ws+ c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow   	   ')' ws+ )
	|	( '(' ws+  '1' ws* '/' ws+ c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow   	   ')' ws+ )
	|	( '(' ws+          '+' ws+ c_Calc_Evolvix_Product___WhiteSpaceTailMin1_ProcessedBelow   	   ')' ws+ )
	
	|	( '(' ws+  '+' ws+ c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow		           ')' ws+ )
	|	( '('           c_Calc_Evolvix_Sum___WhiteSpaceTailMin1_ProcessedBelow		 	   ')' ws+ )
	
	|	( '(' ws+  '-' ws+ c_Calc_Evolvix_Factor_PowersRootsLogs___WhiteSpaceTailMin1_ProcessedHereOrBelow  ')' ws+  )
	|	( '(' ws+  '+' ws+ c_Calc_Evolvix_Factor_PowersRootsLogs___WhiteSpaceTailMin1_ProcessedHereOrBelow  ')' ws+  )
	|	( '(' ws+          c_Calc_Evolvix_Factor_PowersRootsLogs___WhiteSpaceTailMin1_ProcessedHereOrBelow  ')' ws+  )
	;
	
c_Calc_Evolvix_Factor_PowersRootsLogs___WhiteSpaceTailMin1_ProcessedHereOrBelow :

		(      c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere  '^' ws+ c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere      )


	|	(        c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   '^/' ws+ c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere     )


	|	(       c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   '^_' ws+ c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere     )


	|	(  'Exp' ws* '('           c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   ')' ws+  )
	
	|	( 'Log10' ws* '(' ws+          c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   ')' ws+  )
	
	|	(  'Log2' ws* '(' ws+          c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   ')'   )
	

	|	(  'LogE' ws* '(' ws+          c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   ')' ws+  )
	

	|	(  'Log' ws* '(' ws+  	'..Fill:' ws+ ('+' ws+)? c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere   
					'..Base:' ws+ ('+' ws+)? c_Calc_Evolvix_FactorInProduct___WhiteSpaceTailMin1_ProcessedHere ')' ws+  )
	



	;
	


c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove  			

    scope {
	      	std::string FinalString; 
		    long 		LineNumber; 
		    long 		PositionInLine; 
    }
	@init
	{		
		$c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::FinalString 		= "NoNameHere"; 
		$c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::LineNumber 		= 0; 
		$c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::PositionInLine 	= 0; 
		// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout << "\n--- Found beginning of:   Basic Data for     c_Calc_Evolvix_IdentifierName \n";
					}
	}
	@after
	{	// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout 	<< "    Complete Content of:   Basic Data for     c_Calc_Evolvix_IdentifierName at Line "  << $c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::LineNumber 
										<< " Position "  << $c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::PositionInLine << " ==  "<< $c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::FinalString << std::endl;
					}
					
			if ($c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::FinalString 	== "NoNameHere") {$c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::FinalString 		= "";}		
					
	}	
	:	old_IDENTIFIER
			{   	$ c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::FinalString 		= $ old_IDENTIFIER.text  ; 
				$ c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::LineNumber 			= $ old_IDENTIFIER.line ; 
				$ c_Calc_Evolvix_IdentifierName___WhiteSpaceTailAll_ProcessedAbove::PositionInLine 		= $ old_IDENTIFIER->get_charPositionInLine() ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  			std::cout  << "    old_IDENTIFIER =   "  << $old_IDENTIFIER.text  << std::endl   ; 
					}
			}	
	



  ;
  
  
  
c_Calc_Evolvix_Number_Unsigned___WhiteSpaceTailAll_ProcessedAbove 			:	b_Number_Unsigned ;


*/


/*

///////////////////////////////// Rate Statement Start //////////////////////////////////////////
	
c_Rate_Statement
	scope {       	 
      	std::string UserName; 
      	std::string UserIndex; 
      	long  		Currently_Parsed_Rate_ID ;
    	}
	@init
	{		
		$c_Rate_Statement::UserName = ""; 
		$c_Rate_Statement::UserIndex = "";
		$c_Rate_Statement::Currently_Parsed_Rate_ID = 0;
		
		
		
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Rate_Statement"    
			;
		}
		
 	}
	:
	
		KC_Rate ws* 
	
		/// TODO: debug the following....
		
		///////////////////////////////////////////////////////////////////////////////////////////////////
		(	// This block of code reads in UserName and UserIndex in any sequence, where both are optional. 
			// The UIUN and UNUI forms are necessary to be able to extract the strings out of both.
			// TODO: In the Code below: Adjust the base class (here      c_Rate_Statement    ) to its rightful identity...
			( b_UserIndex_UIUN ws*  (b_UserName_UIUN ws* )?			// if both are given, then an alternative sequence is allowed too.
				{
					$ c_Rate_Statement::UserIndex = $ b_UserIndex_UIUN.text; 
					$ c_Rate_Statement::UserName = $ b_UserName_UIUN.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
								std::cout  << "    UserIndex = "  << $c_Rate_Statement::UserIndex  << "   UserName = "  << $c_Rate_Statement::UserName << std::endl   ;
					}
				}
			 )
			 |
			 (  b_UserName_UNUI ws* ( b_UserIndex_UNUI ws* )? 			// if both are given, then an alternative sequence is allowed too.
				{
					$ c_Rate_Statement::UserIndex = $ b_UserIndex_UNUI.text; 
					$ c_Rate_Statement::UserName = $ b_UserName_UNUI.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
								std::cout  << "    UserName = "  << $ c_Rate_Statement::UserName    << "   UserIndex = "  << $ c_Rate_Statement::UserIndex << std::endl   ;
					}
				}
			 )   |   ( )       // Nothing is a valid option too.
		)  	 // End of reading in UserIndex and UserName 
		///////////////////////////////////////////////////////////////////////////////////////////////////
		
		 PUNCT_BRACKET_ROUND_OPENING   ws*
 			{   // 	$ c_Rate_Statement::UserIndex = $ b_UserIndex.text; 
				//	$ c_Rate_Statement::UserName = $ b_UserName.text; 
					// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
						 	std::cout << "    Rate UserIndex = "  << $ c_Rate_Statement::UserIndex << "   UserName = "  << $ c_Rate_Statement::UserName << "   Currently_Parsed_Rate_ID = "  << $c_Rate_Statement::Currently_Parsed_Rate_ID  << std::endl; 
					}
 			} 
		// Branch to the various sections in order for now:
		( // start of sections
		
			( KS_Is ws* '(' ws* s_Rate_Is_Section ws* ')' ws*)?
		|	( KS_Has ws* '(' ws* s_Rate_Has_Section ws* ')' ws*)?
		|	( KS_Does ws* '(' ws* s_Rate_Does_Section ws* ')' ws*)?
		
		
		) // end of sections
		
 
    	PUNCT_BRACKET_ROUND_CLOSING
		ws*
	
	;	
	
s_Rate_Is_Section  		:	's_Rate_Is_Section' ;	
s_Rate_Has_Section  		:	's_Rate_Has_Section' ;	
s_Rate_Does_Section   		:	i_Rate_Does_Field_Rate_Equation_ExponentialWaitingTime  | f_Fields_General ;

f_Fields_General	:	 'f_Fields_General not yet implemented for Rate...' ;


i_Rate_Does_Field_Rate_Equation_ExponentialWaitingTime
	@init
	{	 
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			ELOG( STATE_KEY ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Rate_Does_Field_Rate_Equation_ExponentialWaitingTime >>>>>"    
			;
		}
	 
	}
	:	'Compute' ws+ 'Rate' ws+ 'assuming' ws+ 'exponential' ws+ 'waiting' ws+ 'times' ws+ 'between' ws+  'occurrences' ws+ 
		PUNCT_BRACKET_ROUND_OPENING ws* 

		(		( d_Rate_Does_Compute_Exponential_Parameter_Input ws*)
			|	( d_Rate_Does_Compute_Exponential_Parameter_Output ws*)
			|	( d_Rate_Does_Compute_Exponential_Computation ws*)
		)*
		
    	PUNCT_BRACKET_ROUND_CLOSING
			{   //  Is possible to remember variables that were defined in the rule that called this rule... // DEBUG: 
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Rate Does ExpWait Field   UserIndex = "  << $ c_Rate_Statement::UserIndex << "   UserName = "  << $ c_Rate_Statement::UserName << "   Currently_Parsed_Rate_ID = "  << $c_Rate_Statement::Currently_Parsed_Rate_ID  << std::endl; 
		}
			}  
;	
	
	
d_Rate_Does_Compute_Exponential_Parameter_Input
	scope {       	 
      	std::string Input_Parameter_Type; 
      	std::string Input_Parameter_Name_Short; 
      	std::string Input_Parameter_Name_Speaking ;
    	}
	@init
	{		
		$d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Type = ""; 
		$d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Name_Short = "";
		$d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Name_Speaking = "";
		
		
		
		// DEBUG:   
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			std::cout << "--- Found beginning of:   d_Rate_Does_Compute_Exponential_Parameter_Input \n";
		}
	}
	:	'Input' ws+ b_Parameter_Type ws+ b_Parameter_Name_Short ws+ b_Parameter_Name_Speaking
	 		{    	$ d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Type = $ b_Parameter_Type.text; 
					$ d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Name_Short = $ b_Parameter_Name_Short.text; 
					$ d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Name_Speaking = $ b_Parameter_Name_Speaking.text; 
				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Input Parameter"  
					<< "   Type = "  				<< $ d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Type 
					<< "   Name_Short = "  			<< $ d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Name_Short 
					<< "   Name_Speaking = "  		<< $ d_Rate_Does_Compute_Exponential_Parameter_Input::Input_Parameter_Name_Speaking 
					<< std::endl; 
		}
			} 
	;
	
d_Rate_Does_Compute_Exponential_Parameter_Output
	scope {       	 
      	std::string Output_Parameter_Type; 
      	std::string Output_Parameter_Name_Short; 
      	std::string Output_Parameter_Name_Speaking ;
    	}
	@init
	{		
		$d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Type = ""; 
		$d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Name_Short = "";
		$d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Name_Speaking = "";
		// DEBUG:  
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			std::cout << "--- Found beginning of:   d_Rate_Does_Compute_Exponential_Parameter_Output \n";
		}
	}
	:	'Output' ws+ b_Parameter_Type ws+ b_Parameter_Name_Short ws+ b_Parameter_Name_Speaking
	 		{    	$ d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Type = $ b_Parameter_Type.text; 
					$ d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Name_Short = $ b_Parameter_Name_Short.text; 
					$ d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Name_Speaking = $ b_Parameter_Name_Speaking.text; 
				// DEBUG:
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "    Output Parameter"  
					<< "   Type = "  				<< $ d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Type 
					<< "   Name_Short = "  			<< $ d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Name_Short 
					<< "   Name_Speaking = "  		<< $ d_Rate_Does_Compute_Exponential_Parameter_Output::Output_Parameter_Name_Speaking 
					<< std::endl; 
		}
			} 
	;
	
d_Rate_Does_Compute_Exponential_Computation
	scope {       	 
      	std::string Computation_SubEquation; 
    	}
	@init
	{		
		$d_Rate_Does_Compute_Exponential_Computation::Computation_SubEquation = "";
		// DEBUG:  
        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout << "--- Found beginning of:   d_Rate_Does_Compute_Exponential_Computation \n";
		}
	}
	:	'Computation' ws+ b_Equation
	 		{    	$ d_Rate_Does_Compute_Exponential_Computation::Computation_SubEquation = $ b_Equation.text; 
				// DEBUG:
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout << "    Computation"   << "   Equation = "  << $ d_Rate_Does_Compute_Exponential_Computation::Computation_SubEquation  << std::endl; 
				}
			} 
	;
	
	
b_Parameter_Type  			:	old_IDENTIFIER		;
b_Parameter_Name_Short  		:	old_IDENTIFIER		;
b_Parameter_Name_Speaking  		:	old_IDENTIFIER		;
b_Equation  				:	b_String		;
	


	

///////////////////////////////// Rate Statement End //////////////////////////////////////////

*/

///////////////////////////////// TimeSeries Statement Start //////////////////////////////////////////
	
	c_TimeSeries_Statement
	scope {       	 
      	std::string UserName; 
      	std::string UserIndex; 
      	std::string Currently_Parsed_Observed_Item_Category_Source; 
      	std::string Currently_Parsed_Observed_Item_Name_Source; 
	    Evolvix::TimeSeries_ID  	Currently_Parsed_TimeSeries_ID ;
      	Evolvix::Part_ID  			Last_Parsed_Part_ID ;
      	
      	std::string  			Parts_Identifier_List ;
      	std::string  			DerivativeOrder ; 			/// more than bool  					RecordFlux   +  Amount + FluxChange + higher derivatives?;
      	std::string  			CombinationType; 			/// more than bool  					PhaseDiagram + Separately + Adding up;
      	std::string  			Crossing_Times_List ;
      	std::string  			Crossing_Value_List ;
      	
      	std::string  		Start_Time ;
      	std::string  		Stop_Time ;
      	std::string  		Lower_Limit ;
      	std::string  		Upper_Limit ;
      	std::string  		AccuracyMethod ;
      	std::string  		Accuracy  ;
      	std::string  		Accuracy2  ;
      	std::string  		ReportingTime_Interval ;
      	std::string  		Results_File_Name ;
    	}
	@init
	{		
		$c_TimeSeries_Statement::UserName = ""; 
		$c_TimeSeries_Statement::UserIndex = "";
		$c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Category_Source = "";
		$c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Name_Source = "";
		$c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID = 0;
		$c_TimeSeries_Statement::Last_Parsed_Part_ID = 0;
		
		$c_TimeSeries_Statement::Start_Time = "";
		$c_TimeSeries_Statement::Stop_Time = "";
		$c_TimeSeries_Statement::Lower_Limit ="";
		$c_TimeSeries_Statement::Upper_Limit ="";
		$c_TimeSeries_Statement::AccuracyMethod ="";
		$c_TimeSeries_Statement::Accuracy  ="";
		$c_TimeSeries_Statement::Accuracy2  ="";
		$c_TimeSeries_Statement::ReportingTime_Interval ="";
		$c_TimeSeries_Statement::Results_File_Name ="";
			
			
		$c_TimeSeries_Statement::Parts_Identifier_List = "";
		$c_TimeSeries_Statement::Crossing_Times_List = "";
		$c_TimeSeries_Statement::Crossing_Value_List = "";
		$c_TimeSeries_Statement::DerivativeOrder = "Amount" ;  	// = false ;  // record amounts, not "Flux"
		$c_TimeSeries_Statement::CombinationType = "Separately" ; 	// = false;	 // = not a PhaseDiagram = not "Simultaneously" and not "Adding"
			
			
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: TimeSeries_Statement"    
			;
		}
	}
	:	
		KC_TimeSeries ws+ 
		///////////////////////////////////////////////////////////////////////////////////////////////////
		(	// This block of code reads in UserName and UserIndex in any sequence, where both are optional. 
			// The UIUN and UNUI forms are necessary to be able to extract the strings out of both.
			// TODO: In the Code below: Adjust the base class (here      c_TimeSeries_Statement    ) to its rightful identity...
			( b_UserIndex_UIUN ws*  (b_UserName_UIUN ws* )?			// if both are given, then an alternative sequence is allowed too.
				{
					$c_TimeSeries_Statement::UserIndex = $b_UserIndex_UIUN.text; 
					$c_TimeSeries_Statement::UserName = $b_UserName_UIUN.text; 
					// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
								std::cout  << "    UserIndex = "  << $c_TimeSeries_Statement::UserIndex  << "   UserName = "  << $c_TimeSeries_Statement::UserName << std::endl   ;
					}
 				}
			 )
			 |
			 (  b_UserName_UNUI ws* ( b_UserIndex_UNUI ws* )? 			// if both are given, then an alternative sequence is allowed too.
				{
					$c_TimeSeries_Statement::UserIndex = $b_UserIndex_UNUI.text; 
					$c_TimeSeries_Statement::UserName = $b_UserName_UNUI.text; 
					// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
							std::cout  << "    UserName = "  << $c_TimeSeries_Statement::UserName    << "   UserIndex = "  << $c_TimeSeries_Statement::UserIndex << std::endl   ;
					}
				}
			 )   |   ( )       // Nothing is a valid option too.
		)  	 // End of reading in UserIndex and UserName 
		///////////////////////////////////////////////////////////////////////////////////////////////////
		
		PUNCT_BRACKET_ROUND_OPENING   ws*
 			{   // 	$ c_TimeSeries_Statement::UserIndex = $ b_UserIndex.text; 
				//	$ c_TimeSeries_Statement::UserName = $ b_UserName.text; 
					
					
 			// Get a new timeseries from the Interface ... TODO redesign so we can access existing time series...
        	$c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID = static_cast <Evolvix::TimeSeries_ID> (  
        		 Quest_Input->Add_TimeSeries() 
        		) ; 
					// TODO: Timeseries should get all the same info as other Categories...
        			//(	static_cast <Evolvix::Item_ID> ( 	$ c_QuestFile::Current_Namespace_ID	),    //		const Evolvix::Item_ID,
                    //            									$ c_Action_Statement::UserName , 	// const std::string&,
                    //            									$  c_Action_Statement::UserIndex , // const std::string&,
                    //            "" , 		// const std::string&,    
                    //            0 ) 		// const Evolvix::Item_ID)  
                	//  ) ;
					
					
				// DEBUG:
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries UserIndex = "  << $c_TimeSeries_Statement::UserIndex << "   UserName = "  << $c_TimeSeries_Statement::UserName 
									<< "   Currently_Parsed_TimeSeries_ID = "  << $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID  << std::endl; 
				}
			} 
		// Branch to the various sections in order for now:
		( // start of sections
		(
				( KS_Is ws* '(' ws* s_TimeSeries_Is_Section ws* ')' ws*)?
			|	( KS_Has ws* '(' ws* s_TimeSeries_Has_Section ws* ')' ws*)?
			|	( KS_Does ws* '(' ws* s_TimeSeries_Does_Section ws* ')' ws*)?
			|	( i_TimeSeries_Does_Field_TimeSeries_Amount_Details ws* )?     // direct option for 
		)
		// | 	 // TODO: DEBUG: This code does not currently work!
		// |   ( i_TimeSeries_Does_Field_TimeSeries_Amount_Details ws*)?  
		
		
 
		
		
		) // end of sections
		
 
    	PUNCT_BRACKET_ROUND_CLOSING
		ws*
	
	;
	
s_TimeSeries_Is_Section  			:	's_TimeSeries_Is_Section' ;	
s_TimeSeries_Has_Section  			:	's_TimeSeries_Has_Section' ;	
s_TimeSeries_Does_Section   		:	i_TimeSeries_Does_Field_TimeSeries_Amount_Details  ; //  | f_Fields_General ;


i_TimeSeries_Does_Field_TimeSeries_Amount_Details
	:	
	
		'Report' ws+  								//('the' ws+ )?
		
		 // Default = "Separately"
		( s_TimeSeries_Is_CombinationType    ws+)?   	// "Separately" (for very compact files)   or "Simultaneously" (for phase diagrams)   or "Adding" (for sums)   /// rejected ("Summing"/" the Sum of ")
													// 'Separately' ws+  

													// TODO read in:  d_TimeSeries_Does_SumCategory
													// TODO later: Insert additional options: "the? Phase Diagram of the " or "the? Sum of the"; 
													// Default if missing:  "Separately the" i.e. using only essential data, if multiple Parts/Actions etc are listed...
		
		// Default = "Amount"
		( 
			'the' ws+  ('values' ws+ 'of' ws+ 'the' ws+ )? 
			 // TODO
			s_TimeSeries_Is_DerivativeOrder   ws+       // "Amount" = 0.derivative  or     "Flux" =1.derivative     or     "FluxChange" = 2.derivative..., ... Derivative 3, ....
			( b_Units ws*)? 							// Timeseries demand that all reported values are in the SAME UNITS, which are specified HERE ONLY. DRY: Do not repeat yourself.
			'of' ws+   
			{    
					$c_TimeSeries_Statement::DerivativeOrder = $s_TimeSeries_Is_DerivativeOrder.text ;
					// DEBUG: 
			        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
							std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
										<< " ) Does     DerivativeOrder = "  << $c_TimeSeries_Statement::DerivativeOrder  
										 << std::endl; 
					}
			}
		
		)?
		 
		(
		 	  							// TODO later:  Could be Amount / Flux / etc
													// TODO later: replace these specific choices by the SubCategory_Source... of Timeseries...
													
													
			(		( 'Part' ws+ {  $c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Category_Source = "Part" ;    // later : Action or Group too...
							 }  
					   
					    // TODO 					   d_TimeSeries_Does_Observe_Parts_Identifier_List ws*  // was d_TimeSeries_Does_Observe_Part

						( d_TimeSeries_Does_Observe_Parts_Identifier_List    // comma separated value list
									 	// ws* and assignment of string is in lower list...
										
						)?
					   
					) 
					   
					   // New : pass list of parts, separated by comma and whitespace, but not by comments on to the interface as 1 string. The string is parsed there.
					   // Old:  TODO later, once the Interface can handle it( (',' ws*)? d_TimeSeries_Does_Observe_Part ws*)* )  // a list of parts, possibly separated by a comma 
					   
					   
					   
			// 	|	( 'Action' d_TimeSeries_Does_Observe_Action+ ws*)
			// 	|	( 'Group' d_TimeSeries_Does_Observe_Group+ ws*)
			// 	|	( d_TimeSeries_Does_Observe_Unknown+ ws*)
			// 	|	( 'all Parts' ws*)
			)+    // If none are given here, the default is to record all Parts, using the parameters set below
		)?
		
		
		( 'From'  	ws+   d_TimeSeries_Does_Start_Time    			ws*	  (b_Units ws*)?    )?
		( 'Until' 	ws+   d_TimeSeries_Does_Stop_Time  				ws*	  (b_Units ws*)?    )?
// 			( 'From'  	ws+   d_TimeSeries_Does_Start_Condition    			ws*		  (b_Units ws*)?     )?
// 			( 'Until' 	ws+   d_TimeSeries_Does_Stop_Condition  			ws*		  (b_Units ws*)?     )?
		( 'Ignore' 	ws+  'values' ws+  'below' ws+      d_TimeSeries_Does_Lower_Limit		ws*		  (b_Units ws*)?      )?    // TODO expand to : some mParser computable expression exclusion criterion 
		( 'Ignore' ws+  'values' ws+  'above' ws+      	d_TimeSeries_Does_Upper_Limit		ws* 	  (b_Units ws*)?     )?     // TODO expand to : some mParser computable expression exclusion criterion 
//		( 'Ignore' ws+  'values' ws+  'if' ws+      	d_TimeSeries_Does_ContinuouslyMonitored_ExclusionCriterion		ws*	  )?


			
		/// Final sentences           
		/// (see Confluence https://evosysbio.atlassian.net/wiki/display/ELANG/TimeSeries    for design decision): 
			
		/// Report whenever (Condition)   // this is the real structure: Condition can be "values change by..." or "time changes by..."
		/// Report  whenever values change by  5 [ % Relative Difference   ]  // extend later: default: "to linearly interpolated values using the last x observations"(or similar) | "to the last value"
		/// Report  whenever times change by 5 [min  ]   // no need to have Intervall there ==> no need to say "changes by *a* 5 min Intervall"... 


		( 'Report' ws+  'whenever' ws+ 
		
		  (
		 	(	// times change
		 		//
				// Scheme for all options:
				// Option-code in EPB   |  Option-string submitted to interface |  Syntax in Evolvix
				//  																Report whenever times change by ...  
				// (option  = 4)       |  Time                                 |   1      [   "anytimeunit" ]
				
				 'times'  ws+  'change' ws+  'by' ws+ 
		 		 d_TimeSeries_Does_ReportingTime_Interval 				// TODO: merge this with "Accuracy"?
		 		 ws*	  (b_Units ws*)?     							//== the same as: '[' ws*  string   ws*   ']'	ws*  
		 		 
		 		 {  // must set d_TimeSeries_Does_AccuracyMethod   to "Time"  
		 		 	// and set both Accuracy and ReportingTime_Interval.
		 		 	$c_TimeSeries_Statement::AccuracyMethod = "Time" ;
		 		 	// DEBUG: 
			        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
							std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
										<< " ) Does     AccuracyMethod = "  << $c_TimeSeries_Statement::AccuracyMethod   << std::endl; 
					}
		 		 }
		 	
		 	)  	// end times change...
		 	|
			(  	// values change...
		 		'values' ws+ 'change' ws+ 'by' ws+ 
		 		 d_TimeSeries_Does_Accuracy ( 	ws+ d_TimeSeries_Does_Accuracy2 )? 	ws*
		 		 '[' ws*  d_TimeSeries_Does_AccuracyMethod   ws*   ']'	ws*  
		 		 
		 		// parsing details and printing is done in the more specific rules...
		 		//
				// Scheme for all options:
				// Option-code in EPB   |  Option-string submitted to interface |  Syntax in Evolvix
				//                                                                 Report whenever values change by ...
				// (option  = 0):       |  Relative                             |   1      [ % Relative Difference ]
				// (option  = 1):       |  Absolute                             |   1      [   Absolute Difference ]
				// (option  = 2):       |  Magnitudinal                         |   1      [   Magnitudinal Difference ]
				// (option  = 3):       |  RelAbsMix                            |   1 0.5  [   RelAbsMix WRMS Difference ]   /// TODO: Is the relative part here in % or not? Which comes first?
				//  																Report whenever times change by ...      /// see below
				// (option  = 4):       |  Time                                 |   1      [   "anytimeunit" ]
				

		 	)  	// end values change...
	
		  )
		  
		)?   // end of reporting whenever...
		
				
						// OLD LEGACY CODE:
						// ( 'Report' ws+  'changes' ws+ ('over' ws+ 'time'  ws+)? 'exceeding' ws+  d_TimeSeries_Does_Accuracy ( 	ws+ d_TimeSeries_Does_Accuracy2 )? 	
						//				ws* '[' ws*  d_TimeSeries_Does_AccuracyMethod ws*  	  (b_Units ws*)?    ']'	ws*   )?   // Options: are: "% Relative" "Absolute" "Magnitudinal" "RelAbsMix WRMS" "Difference"
						// ( 'Report' ws+  'one' ws+  'value' ws+ 'every' ws+  d_TimeSeries_Does_ReportingTime_Interval 	ws*  (b_Units ws*)?  )?
							
		
		
		
		// TODO
		( 'Report' ws+  'times' ws+  'when' ws+  'crossing' ws+  'values' ws+  
						d_TimeSeries_Does_Record_Time_When_Crossing_Value_List    // comma separated value list
						 // only define units for values above... (b_Units ws*)?  
															// Old --- d_TimeSeries_Does_Record_Time_When_Crossing_Amounts ( (',' ws*)? d_TimeSeries_Does_Record_Time_When_Crossing_Amounts )*  	ws+ b_Units?  	ws* )?
		)?
		
						
		( 'Report' ws+  'values' ws+  'when' ws+  'crossing' ws+  'times' ws+  
						d_TimeSeries_Does_Record_Value_When_Crossing_Times_List   // comma separated value list
						 (b_Units ws*)?  
															// Old --- d_TimeSeries_Does_Record_Value_When_Crossing_Times ( (',' ws*)? d_TimeSeries_Does_Record_Value_When_Crossing_Times )*  	ws+ b_Units?  	ws* )?
		)?
		


		// not  yet used by TimeSeriesManager
		( 'Write' ws+  'results' ws+  'to' ws+  'new' ws+  'text' ws+  'file' ws+  d_TimeSeries_Does_Results_File_Name  	ws* )?
		
		
		
			{   //  
			
			
			
			
			
			

				Quest_Input->Set_EIR__TimeSeries_Details(
                            $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID,   // TS_ID,
                            
                            $c_TimeSeries_Statement::Parts_Identifier_List,   // Iratxo wants comma separated list that is further parsed in c++. 
                            
                            $c_TimeSeries_Statement::DerivativeOrder,  //       	std::string  			DerivativeOrder ; 			/// more than bool  	Amount + Flux   ( +  FluxChange + derivative3 + higher derivatives?) ;
                            $c_TimeSeries_Statement::CombinationType,  // 			std::string  			CombinationType; 			/// more than bool  	"Separately" (for very compact files)   or "Simultaneously" (for phase diagrams)   or "Adding" 
                            
      						
                            
                            $c_TimeSeries_Statement::Start_Time ,        // Time_Start
                            $c_TimeSeries_Statement::Stop_Time ,       // EndTime
                            $c_TimeSeries_Statement::Lower_Limit ,         // LowerLimit_Value
                            $c_TimeSeries_Statement::Upper_Limit ,         // UpperLimit_Value
                            $c_TimeSeries_Statement::AccuracyMethod,         // Error_ComputationMethod_Name
                            $c_TimeSeries_Statement::Accuracy,         // AcurracyTolerance
                            $c_TimeSeries_Statement::Accuracy2 ,         // AcurracyTolerance_2
                            $c_TimeSeries_Statement::ReportingTime_Interval ,         // ReportingTime_Interval   // TODO : clean up : no longer used.
                            
                            $c_TimeSeries_Statement::Crossing_Times_List,         // Crossing_Times
                            $c_TimeSeries_Statement::Crossing_Value_List,         // Crossing_values
                            
                            $c_TimeSeries_Statement::Results_File_Name );        // File_Name
                            
                            
				

								
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout << "    TimeSeries:   UserIndex = "  << $c_TimeSeries_Statement::UserIndex 
						<< "   UserName = "  << $c_TimeSeries_Statement::UserName 
						<< "   Currently_Parsed_TimeSeries_ID = "  << $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID  
				//		<< "   Last_Parsed_Part_ID = "  << $ c_TimeSeries_Statement::Last_Parsed_Part_ID  
						<< std::endl; 
				}
			}  
;	

///// TODO: Timeseries --- implement parsing etc for the following constructs...
///d_TimeSeries_Does_SumCategory // string "Flux, Amount, Separately, PhaseDiagram, Sum"
///d_TimeSeries_Does_Start_Condition 
///d_TimeSeries_Does_Stop_Condition 
///d_TimeSeries_Does_ContinuouslyMonitored_ExclusionCriterion

// Iratxo Sept 2013 done:
// Flux + Phase diagram  (but not sum)
///d_TimeSeries_Does_Record_Value_When_Crossing_Times
///d_TimeSeries_Does_Record_Time_When_Crossing_Amounts

 // DONE
//  d_TimeSeries_Does_Start_Time  
// d_TimeSeries_Does_Stop_Time
// d_TimeSeries_Does_Lower_Limit
// d_TimeSeries_Does_Upper_Limit
// d_TimeSeries_Does_AccuracyMethod 
// d_TimeSeries_Does_Accuracy 
// d_TimeSeries_Does_Accuracy2 
// d_TimeSeries_Does_ReportingTime_Interval
// d_TimeSeries_Does_Results_File_Name
	
 
 
 
 
 // todo define the following rules: 
 
s_TimeSeries_Is_CombinationType   
		// "Separately" (for very compact files)   or "Simultaneously" (for phase diagrams)   or "Adding "    (= much better than "Summing" or " the Sum of ")
	:	   old_IDENTIFIER  
			{    
				$c_TimeSeries_Statement::CombinationType = $old_IDENTIFIER.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     CombinationType = "  << $c_TimeSeries_Statement::CombinationType   << std::endl; 
				}
			}
	;

  	
s_TimeSeries_Is_DerivativeOrder     		
		// "Amount" = 0.derivative  or     "Flux" =1.derivative     or     "FluxChange" = 2.derivative..., ... Derivative 3, .....
	:	   (Keyword_Amount) | (Keyword_Flux) // old_IDENTIFIER  
		
 		;

 
 
d_TimeSeries_Does_Observe_Parts_Identifier_List   			// list of parts with commas...
 	@after{     // Maybe this an make the code crash in the b_UserName it the text variable is called twice (see top of file) 
				{    
					$c_TimeSeries_Statement::Parts_Identifier_List = $text ;
					// DEBUG: 
			        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
							std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
										<< " ) Does     Parts_Identifier_List = "  << $c_TimeSeries_Statement::Parts_Identifier_List   << std::endl; 
					}
				}		
 	}  
 	:
			b_UserName ws*  (   ','		  ws*	b_UserName 	 ws* 		 )*
	;


 
d_TimeSeries_Does_Record_Time_When_Crossing_Value_List   			// comma separated value list
 	@after{     // Maybe this an make the code crash in the b_UserName it the text variable is called twice (see top of file) 
				{    
					$c_TimeSeries_Statement::Crossing_Value_List = $text ;
					// DEBUG: 
			        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
							std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
										<< " ) Does     Crossing_Value_List = "  << $c_TimeSeries_Statement::Crossing_Value_List   << std::endl; 
					}
				}		
 	}  
 	:
			b_Number_Unsigned ws*  (   ','		  ws*	b_Number_Unsigned 	 ws* 		 )*
	;



 
d_TimeSeries_Does_Record_Value_When_Crossing_Times_List   			// comma separated times list
 	@after{     // Maybe this an make the code crash in the b_UserName it the text variable is called twice (see top of file) 
				{    
					$c_TimeSeries_Statement::Crossing_Times_List = $text ;
					// DEBUG: 
			        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
							std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
										<< " ) Does     Crossing_Times_List = "  << $c_TimeSeries_Statement::Crossing_Times_List   << std::endl; 
					}
				}		
 	}  
 	:
			b_Number_Unsigned ws*  (   ','		  ws*	b_Number_Unsigned 	 ws* 		 )*
	;





	 











					   	
		
d_TimeSeries_Does_Start_Time
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Start_Time = $b_Number_Unsigned.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Start_Time = "  << $c_TimeSeries_Statement::Start_Time   << std::endl; 
				}
			}  
	;	
d_TimeSeries_Does_Stop_Time
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Stop_Time = $b_Number_Unsigned.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Stop_Time = "  << $c_TimeSeries_Statement::Stop_Time   << std::endl; 
				}
			}  
	;
d_TimeSeries_Does_Lower_Limit
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Lower_Limit = $b_Number_Unsigned.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Lower_Limit = "  << $c_TimeSeries_Statement::Lower_Limit   << std::endl; 
				}
			}  
	;
d_TimeSeries_Does_Upper_Limit
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Upper_Limit = $b_Number_Unsigned.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Upper_Limit = "  << $c_TimeSeries_Statement::Upper_Limit   << std::endl; 
				}
			}  
	;
	
	
// TODO  adjust here and in iratxo's code   to 	     Options: are: "% Relative" "Absolute" "Magnitudinal" "RelAbsMix WRMS" "Difference"
d_TimeSeries_Does_AccuracyMethod
	:	
		 		//
				// Scheme for all options:
				// Option-code in EPB   |  Option-string submitted to interface |  Syntax in Evolvix
				//  All here:                                                      Report whenever values change by ...
				// (option  = 0):       |  Relative                             |   1      [ % Relative Difference ]
				// (option  = 1):       |  Absolute                             |   1      [   Absolute Difference ]
				// (option  = 2):       |  Magnitudinal                         |   1      [   Magnitudinal Difference ]
				// (option  = 3):       |  RelAbsMix                            |   1 0.5  [   RelAbsMix WRMS Difference ]   /// TODO: Is the relative part here in % or not? Which comes first?
				// Not here: 													   Report whenever times change by ...      /// see below
				// (option  = 4):       |  Time                                 |   1      [   "anytimeunit" ]
					
	
	
		('%')? ws* old_IDENTIFIER ws* ('WRMS')? ws* ('Difference')?  
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::AccuracyMethod = $old_IDENTIFIER.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     AccuracyMethod = "  << $c_TimeSeries_Statement::AccuracyMethod   << std::endl; 
				}
			}  
	;
d_TimeSeries_Does_Accuracy 
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Accuracy  = $b_Number_Unsigned.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Accuracy  = "  << $c_TimeSeries_Statement::Accuracy    << std::endl; 
				}
			}  
	;
d_TimeSeries_Does_Accuracy2 
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Accuracy2  = $b_Number_Unsigned.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Accuracy2  = "  << $c_TimeSeries_Statement::Accuracy2    << std::endl; 
				}
			}  
	;
d_TimeSeries_Does_ReportingTime_Interval
	:	 b_Number_Unsigned 
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Accuracy   = $b_Number_Unsigned.text ;
				$c_TimeSeries_Statement::ReportingTime_Interval  = $c_TimeSeries_Statement::Accuracy  ;						// TODO: Remove the transient need to submit through 2 chanels.
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     ReportingTime_Interval = "  << $c_TimeSeries_Statement::ReportingTime_Interval   << std::endl; 
				}
			}  
	;
d_TimeSeries_Does_Results_File_Name
	:	    b_String
			{   //  Record these items for observations and store in Protobuf structures
				$c_TimeSeries_Statement::Results_File_Name = $b_String.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "    TimeSeries (ID = "<< $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID 
									<< " ) Does     Results_File_Name = "  << $c_TimeSeries_Statement::Results_File_Name   << std::endl; 
				}
			}  
	;



b_Units  	:	':['   ws*  b_String ws*  ']' ;



	
d_TimeSeries_Does_Observe_Part
	:	 old_IDENTIFIER 
	
			{   //  Record these items for observations and store in Protobuf structures: 	Item_Name_Source  Item_Category_Source
				// $ c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Category_Source  was already set in the calling rule
				$c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Name_Source = $old_IDENTIFIER.text ;
				// DEBUG: 
		        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout << "    TimeSeries Does Record:    Category = "  << $c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Category_Source
						<< "   Observed_Item_Name = "  << $c_TimeSeries_Statement::Currently_Parsed_Observed_Item_Name_Source << "   Currently_Parsed_TimeSeries_ID = " 
						 << $c_TimeSeries_Statement::Currently_Parsed_TimeSeries_ID  << std::endl; 
				}
			}  
	
	;

///////////////////////////////// TimeSeries Statement End //////////////////////////////////////////









///////////////////////////////// *** implicit *** Part_Initialize_Amount Statement Start //////////////////////////////////////////
	
	
	
	
	
i_Part_Initialize_Amount
	scope {
      	std::string 		Part_Initialize_Amount_Part_IdentifierName ; 
      	std::string 		Part_Initialize_Amount_Amount ; 
      	
      	//std::string 		Part_Initialize_Amount_EvolvixCalc_InitialAmount ;
      	std::string 		Part_Initialize_Amount_to_InitialAmount__eCalc_LatestParse_FullText_FromEvolvix ;
      	std::string 		Part_Initialize_Amount_to_InitialAmount__eCalc_Transformed_FullText_ForMuParser ;
      	
      	
      	Evolvix::Part_ID 	Part_Initialize_Amount_Part_ID; 
    	}
	@init
	{		
		$i_Part_Initialize_Amount::Part_Initialize_Amount_Part_IdentifierName = ""; 
		$i_Part_Initialize_Amount::Part_Initialize_Amount_Amount = "0";
		

 		$i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_LatestParse_FullText_FromEvolvix = "( 0 )";
 		$i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_Transformed_FullText_ForMuParser = "( 0 )";
 		// $ i_Part_Initialize_Amount::Part_Initialize_Amount_EvolvixCalc_InitialAmount = "( 0 )";

		$i_Part_Initialize_Amount::Part_Initialize_Amount_Part_ID = -1;  // -1 indicates a deliberately invalid value
		
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Part_Initialize_Amount"    
			;
		}
		
		
		
		
		
		
		
 	}
	:	( 	KI_Initial wsm Keyword_Amount wsm
			('of' wsm) 
			(          b_Part_Initialize_Amount_Part_IdentifierName 
				   wsm	  	
			 {   if ( $b_Part_Initialize_Amount_Part_IdentifierName.text != "") {
			     
				$i_Part_Initialize_Amount::Part_Initialize_Amount_Part_IdentifierName 	= 
					$b_Part_Initialize_Amount_Part_IdentifierName.text;  
				
				// DEBUG:  
		        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				   ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
					<< "Log ParserDetail Part_Initialize rule: IdentifierName == "
					<< $i_Part_Initialize_Amount::Part_Initialize_Amount_Part_IdentifierName << " ";
			          }
 				
 			     }
			 }
			 )	
			 (('is' wsm ) ) // was also ('=' wsm) | 
			 ( 	
			 	( b_Part_Initialize_Amount_Amount  
			 	{   
			 		 $i_Part_Initialize_Amount::Part_Initialize_Amount_Amount  = $b_Part_Initialize_Amount_Amount.text;   
			 	} 
			 	) 
			 | 	
			 	(  
			 		(('calc' wso) | ('Calc' wso ) ) 
			 			 eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint 
			 			 
			 			 
			         ) 
			 ) (wso b_Units )? 		
			wsm  // expect anything here, not only old_SPACE_TAB* old_LINE_ENDING 	;  // I actually put in a comment and was surprised ANTLR complained...
 			{   //Export parsing results here   
 			
 	 			{ 
			 			 
			 			 
			 			 
			 		eParseVar_eCalc_Transformed_FullText_ForMuParser = eParseVar_eCalc_LatestParse_FullText_FromEvolvix    ;
			 			   

			 			 
			 			 
			 			 
			 		$i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_LatestParse_FullText_FromEvolvix = 
			 						eParseVar_eCalc_LatestParse_FullText_FromEvolvix ;
			 		$i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_Transformed_FullText_ForMuParser = 
			 						eParseVar_eCalc_Transformed_FullText_ForMuParser ;
			 						
			 			
			 		// was: 	Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt;
			 		// std::cout << "PRE-IF: Debug Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt was here" << std::endl; 

							/*			
								if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Summary_enum ) ) { 
								
								
									
									
							 		if ( 	Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt !=  "" ) 	
							 		{ 
							 	      		
							 	      		 // std::cout << "THEN: Debug Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt 
							 	      		 was NOT EMPTY: " 
							 	      		 std::cout << "    Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt == " 
							 	      		 << Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt << std::endl; 
							 			}    else { std::cout << "    Evolvix_CalcExpression_CurrentlyParsing__Latest_CalcExpr_AsParsedInEvx_Txt 
							 			== EMPTY" << std::endl; }
							 		}
							 		
							*/
				}
	
			//	1. Get the Part_ID for the part in this timeseries  from the Interface      or create a new one if none already exists  (
				//     TODO: Check if creating a new part should happen here?? It probably should not matter if parts are created here...
	        		$i_Part_Initialize_Amount::Part_Initialize_Amount_Part_ID = static_cast <Evolvix::Part_ID> 
	        		(  // startcast of Part_ID
		        		Quest_Input->Get_Part_ID(	
		        			static_cast <long> ( $c_QuestFile::Current_Namespace_ID	),    				// provide namespace context
		                    		$i_Part_Initialize_Amount::Part_Initialize_Amount_Part_IdentifierName ,  	// currently used name of the Part
		                    		"" , 		// UserIndex (of the Part)	; should remain empty, as this information is not available here.
	                        		"" , 		// SubCategory_Name   		; should remain empty, as this information is not available here.
	                        		0 )  		// SubCategory_ID			; should remain empty, as this information is not available here.
	                        
	            		) ; 	// end cast Part_ID of Part to be initialized.
						/*
						 if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
								std::cout 	 	<< "    Quest_Input->Set_EIR__Part__Amount_Initial WILL  be set to   Part_Initialize_Amount:  
								 Part_IdentifierName = "  << $ i_Part_Initialize_Amount::Part_Initialize_Amount_Part_IdentifierName 
											<< "    Amount = "  << $ i_Part_Initialize_Amount::Part_Initialize_Amount_Amount  
											<< "    EvolvixCalc = "  << $ i_Part_Initialize_Amount::P
											art_Initialize_Amount_EvolvixCalc_InitialAmount  
										<< std::endl
											; 
						}	*/		 			
 			// 	2. Set the initial Amount for this Part
 			
		        	Quest_Input->Set_EIR__Part__Amount_Initial (	
		        			
		        	    $i_Part_Initialize_Amount::Part_Initialize_Amount_Part_ID ,  	// currently used name of the Part
		                    $i_Part_Initialize_Amount::Part_Initialize_Amount_Amount   , 	// Inititial Amount for simulation
		                    $i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_Transformed_FullText_ForMuParser

	                        
	            		) ; 	 
 			
 			
 			//////////////// Upldate the Last Expression Parsed FSM as   it gets transferred into the EIR
 			
		     	eParseVar_eCalc_LatestParse_is_WaitingForStart    = true ;	// LatestParse_is_WaitingForStart  : 	True if  WorkingOnProgress = False and WrappedByMove2EIR = True
		     	eParseVar_eCalc_LatestParse_is_WorkingOnProgress  = false; 	// LatestParse_is_WorkingOnProgress:  	True while WaitingForStart = False and DoneAddingSymbols = False
		     	eParseVar_eCalc_LatestParse_is_DoneAddingSymbols  = true ;  	// LatestParse_is_DoneAddingSymbols:    True while WaitingForStart = False and WrappedByMove2EIR = False
		     	eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR  = true ;	// LatestParse_is_WrappedByMove2EIR:    False since WaitingForStart, True after FnCall places Parse into EIR
		     	
		     	// store these beyond this expression in case some larger context wants to bring them up:
		     	// eParseVar_eCalc_LatestParse_Count_of_ExprErrors   = 0;		// LatestParse_Count_of_ExprErrors : >0 only if any problems exist. Details go into next report string 
		     	// eParseVar_eCalc_LatestParse_FullText_ErrorReport  = "" ; 		// LatestParse_FullText_ErrorReport: Accumulate all problem related info here.
		        
		
		// eCalc_ArithmeticExpression - Existence management for ErrorReporting and increasing Backwards Compatibility
			eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK    = 0; // as judged by the ANTLR implementation for now
			eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK    = 0; //  ANTLR implementation could not complete the Parse
			
		
			         		 			
		
			if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__EvolvixCalcExpression_Details_enum ) ) {
		
				ELOG( DEBUG_ALL ) << "Log Parser eCalc_ArithmeticExpression: TopEntry POST-Submission ***** ";   
				// Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
		
				ELOG( STATE_MID ) 
					<< "Log Parser eCalc_ArithmeticExpression: POST-Submission DataDump 5555555 of expression-related parser-wide variable group eParseVar_eCalc_... \n"    // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
					<< "..._LatestParse_Count_of_ExprErrors   :  " << eParseVar_eCalc_LatestParse_Count_of_ExprErrors  << "\n" 
					<< "..._LatestParse_FullText_ErrorReport  :  " << eParseVar_eCalc_LatestParse_FullText_ErrorReport << "\n" 
					<< "..._LatestParse_FullText_FromEvolvix  :  " << eParseVar_eCalc_LatestParse_FullText_FromEvolvix << "\n" 
					<< "..._Transformed_FullText_ForMuParser  :  " << eParseVar_eCalc_Transformed_FullText_ForMuParser  << "\n" 
					<< "..._Transformed_FullText_ForVfGenXML  :  " << eParseVar_eCalc_Transformed_FullText_ForVfGenXML << "\n" 
					<< "..._Transformed_FullText_ForLLVMintR  :  " << eParseVar_eCalc_Transformed_FullText_ForLLVMintR << "\n" 
					<< "... State of expression parser:\n" 
					<< "..._LatestParse_is_WaitingForStart    :  " << eParseVar_eCalc_LatestParse_is_WaitingForStart   << "\n" 
					<< "..._LatestParse_is_WorkingOnProgress  :  " << eParseVar_eCalc_LatestParse_is_WorkingOnProgress << "\n" 
					<< "..._LatestParse_is_DoneAddingSymbols  :  " << eParseVar_eCalc_LatestParse_is_DoneAddingSymbols << "\n" 
					<< "..._LatestParse_is_WrappedByMove2EIR  :  " << eParseVar_eCalc_LatestParse_is_WrappedByMove2EIR << "\n" 
					<< "... FullExpressions & Fragments parsed:\n" 
					<< "..._in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK :  " << eParseVar_eCalc_in_ThisExpr_CountOccurrence_of_ArithmeticExpressions_WholeTopOK << "\n" 
					<< "..._in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK  :  " << eParseVar_eCalc_in_ThisExpr_CountFragments_of_ArithmeticExpressions_AnyPartsOK << "\n" 
					<< "..._in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_ThisFile_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
					<< "..._in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_ThisFile_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
					<< "..._in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop    :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ArithmeticExpression_WholeTop << "\n" 
					<< "..._in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts    :  " << eParseVar_eCalc_in_AllFiles_CountFragments_of_ArithmeticExpressions_AnyParts << "\n" 
					<< "... Omissions+Violations:\n" 
					<< "..._in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK           :  " << eParseVar_eCalc_in_AllFiles_CountOccurrence_of_ExpressionOmissionIsOK << "\n" 
					<< "..._in_AllFiles_CountViolations_of_ExpressionRecommendation         :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionRecommendation << "\n" 
					<< "..._in_AllFiles_CountViolations_of_ExpressionMustExistRule          :  " << eParseVar_eCalc_in_AllFiles_CountViolations_of_ExpressionMustExistRule << "\n" 
		            		<< "\n" ;
								
				}
						 			
	
			         		 						         		 			
				// DEBUG:  
		        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
					ELOG( DEBUG_KEY ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
					<< "Log Parser Initial Amount statement was sent to Quest_Input->Set_EIR__Part__Amount_Initial using     Name = "
					<<  $i_Part_Initialize_Amount::Part_Initialize_Amount_Part_IdentifierName 
					<< ",    Amount = "  << $i_Part_Initialize_Amount::Part_Initialize_Amount_Amount  
			 		<< ",    eCalc ForMuParser = "  << $i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_Transformed_FullText_ForMuParser   
			 		<< ",    FromEvolvix = "  << $i_Part_Initialize_Amount::Part_Initialize_Amount_to_InitialAmount__eCalc_LatestParse_FullText_FromEvolvix  
					<< "<<<<<";
					 
				}
			} 
		)
		
	;
		
	 
	 
 b_Part_Initialize_Amount_Part_IdentifierName  		:	eCalc_DotPrefix_Identifier ;
 b_Part_Initialize_Amount_Amount  			:	b_Number_Unsigned ;
 
 
 
 b_Part_Initialize_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc  
 	scope {
      	 std::string 		Part_Initialize_Amount_EvolvixCalc_InitialAmount_AsParsed ;      
      	
    	}
	@init
	{		$b_Part_Initialize_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc::Part_Initialize_Amount_EvolvixCalc_InitialAmount_AsParsed = "";
		 
		// DEBUG:  
        	if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				  std::cout << "\n--- Found beginning of:   b_Part_Initialize_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc \n" << std::endl;
		}
 	}
 	:	( eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint
 		)
 		

 	{    	
 			$b_Part_Initialize_Calc_Evolvix_ElementaryArithmeticExpression_ImplicitCalc::Part_Initialize_Amount_EvolvixCalc_InitialAmount_AsParsed =  
 		 		eParseVar_eCalc_Transformed_FullText_ForMuParser;   // should have been set in previous rule
 	
 		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				  std::cout << "\n--- Parsed   eCalc_ArithmeticExpression_in_TopParentheses_EntryExitPoint and set\n" 
				  << " eParseVar_eCalc_Transformed_FullText_ForMuParser = \n" 
				  << eParseVar_eCalc_Transformed_FullText_ForMuParser ; 
		}					
 	}
 	;
		
/////////////////////////////////  *** implicit *** Part_Initialize_Amount Statement End //////////////////////////////////////////

/////////////////////////////////  *** implicit *** Simulate_Easy_Start Statement Start //////////////////////////////////////////
		
i_Simulate_Easy_Start
	scope {

      	Evolvix::Simulation_ID 	Current_Simulation_ID; 
      	std::string Simulation_Time_Start ; 
      	std::string Simulation_Time_Stop; 
//      	std::string Simulator_Name;
      	std::string Simulation_SubCagetory;
      	std::string Simulation_Repeats;
       	std::string Relative_Tolerance;		// Default tolerance for the solver 
      	std::string Initial_Stepsize;		 // Initial stepsize for the solver 	
      	
             EIR_2014::SimulationTask* CurrentSimulationTask  ;  // 2014 addition
     	
     	
			std::string 			Number_Of_Single_Run_Repeats_Planned     	   ;	// 2014 addition		
			std::string				Method_of_Simulation                           ;    // 2014 addition
			std::string				Simulation_Type_Stochastic_Deterministic       ;    // 2014 addition
			std::string				Simulation_Type_Precise_Approximation          ;    // 2014 addition
      	
      	

				
     	
      	
    	}
	@init
	{		
        	$i_Simulate_Easy_Start::CurrentSimulationTask  = new   EIR_2014::SimulationTask (myQuest);  
		$i_Simulate_Easy_Start::Current_Simulation_ID = $i_Simulate_Easy_Start::CurrentSimulationTask -> Get_Simulation_ID () ; // 2014: Auto Initialize... => allow multiple simulations in one quest.... // 2013: -1 ;  // not yet initialized
		
		$i_Simulate_Easy_Start::Simulation_Time_Start = "0"; 
		$i_Simulate_Easy_Start::Simulation_Time_Stop = "1000";
		$i_Simulate_Easy_Start::Simulation_SubCagetory = "SSA_SDM";  			// 2013 code: this will disappear 2014: Wrong use of "Category"...
		$i_Simulate_Easy_Start::Simulation_Repeats = "1";
		$i_Simulate_Easy_Start::Relative_Tolerance = "1e-8";
		$i_Simulate_Easy_Start::Initial_Stepsize = "0.001";
		
	     	
		
		
		$i_Simulate_Easy_Start::Number_Of_Single_Run_Repeats_Planned     	= "3" 	   			;	// 2014 addition		
		$i_Simulate_Easy_Start::Method_of_Simulation                  		= "SSA_SDM" 	    ;    // 2014 addition
		$i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic    = "Stochastic"      ;    // 2014 addition
		$i_Simulate_Easy_Start::Simulation_Type_Precise_Approximation       = ""      	;    // 2014 addition
		
			
		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Simulate_Easy_Start"    
			;
		}
		
	}
		/// C++ left over 	//	$ i_Simulate_Easy_Start::Simulator_Name = "SSA_SDM";
		/// WARNING: If comments like these are left in the init c++ code above or elsewhere, they will mess up things: ANTLR will replace the $i variables and c++ will not be happy....
		 

	:	KI_Simulate ws+ 
		(
			( b_Integer_Unsigned ws* 'times' ws* { 
				$i_Simulate_Easy_Start::Simulation_Repeats = $b_Integer_Unsigned.text;  
				$i_Simulate_Easy_Start::Number_Of_Single_Run_Repeats_Planned = $b_Integer_Unsigned.text;  
			
			
			} )
		)?
		(
			( 'deterministically' ws* { $i_Simulate_Easy_Start::Simulation_SubCagetory = "DAE_IDAS_Dense"; 
										$i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic    = "Deterministic" 	;
									    $i_Simulate_Easy_Start::Simulation_Type_Precise_Approximation       = "Approximate"      	;    

			} )
			|
			( 'stochastically' ws* { $i_Simulate_Easy_Start::Simulation_SubCagetory = "SSA_SDM";  
								     $i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic    = "Stochastic" 		;
									    $i_Simulate_Easy_Start::Simulation_Type_Precise_Approximation       = ""      	;    

			} )
			|
			( 'stochastically' ws* ('and' | ',') ws* 'deterministically' ws* { 
					$i_Simulate_Easy_Start::Simulation_SubCagetory = "SSA_SDM, DAE_IDAS_Dense"; 
					$i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic    = "Stochastic, Deterministic" 	;
			
			} )
		)?
		(
			'from'  ws+ b_Simulation_Time_Start ws* {   $i_Simulate_Easy_Start::Simulation_Time_Start = $b_Simulation_Time_Start.text;   } 
		)?
		(	( 'until')  ws* b_Simulation_Time_Stop ws* (	  b_Units? ws* )?	
				{    $i_Simulate_Easy_Start::Simulation_Time_Stop = $b_Simulation_Time_Stop.text;   } 
	 			{    // DEBUG: std::cout << "Simulation_Time_Start = "  << $ i_Simulate_Easy_Start::Simulation_Time_Start << "   Stop = "  << $ i_Simulate_Easy_Start::Simulation_Time_Stop  << std::endl; 
				} 
		)?
		
		(	( 'using' ws* 'method')  ws* b_Simulator_Name ws*  
					{    	$i_Simulate_Easy_Start::Simulation_SubCagetory = $b_Simulator_Name.text;   
						   	$i_Simulate_Easy_Start::Method_of_Simulation = $b_Simulator_Name.text;   
					
					} 
		 			{   // This is a hack to get SSA_NRM to work without having more EPB work to do... 
		 				// DEBUG: std::cout << "Simulator_Name = "  << $ i_Simulate_Easy_Start::Simulator_Name  << std::endl; 
					} 
		)?
		
		(  'with'  ws* '('  ws*  
			(
			(    'relative'  ws* 'tolerance'   ws* '='  ws* b_Relative_Tolerance  ws* (  ';' ws*)? {   $i_Simulate_Easy_Start::Relative_Tolerance = $b_Relative_Tolerance.text;   }   ) 
			|
			(	 'initial'  ws* 'stepsize'   ws* '='   ws* b_Initial_Stepsize  ws* ( ';' ws*)? {   $i_Simulate_Easy_Start::Initial_Stepsize = $b_Initial_Stepsize.text;   }  ) 
			)*   ws* ')' 
		)?
		

	 	{   //Export parsing results here  
	 	
	 		//	$ i_Simulate_Easy_Start::Simulation_Time_Start = $ b_Simulation_Time_Start.text;   
	 		//	$ i_Simulate_Easy_Start::Simulation_Time_Stop = $ b_Simulation_Time_Stop.text; 
	 			
	 			
	 			
	 			
	 			// 1. Get the ID for the current simulation (and generate the Simulation Item if necessary)
	 			//    no longer needed to:   $i_Simulate_Easy_Start::Current_Simulation_ID	= Quest_Input->Add_Simulation();
	 			//    This is now done at Simulation statement init time above : Current_Simulation_ID = CurrentSimulationTask -> Get_Simulation_ID ()
				//    Current_Simulation_ID   is set in the process, so the old interface can still be used..... 
				//    The new one is available at :   CurrentSimulationTask -> method...
				
				
				// 2. Add simulation time.
        		Quest_Input->Set_EIR__Simulation__Time (	
        			
        			$i_Simulate_Easy_Start::Current_Simulation_ID  ,     // provide context by pointing to Simulation Item
                    $i_Simulate_Easy_Start::Simulation_Time_Start ,  	 // Default = 0
                    $i_Simulate_Easy_Start::Simulation_Time_Stop    	 // Forced global end of simulation (even if TimeSeries would record longer). 
                ) ; 
                
                
				// 3. Add Stochastic repeats if necessary
				if ( $i_Simulate_Easy_Start::Simulation_SubCagetory == "SSA_SDM") {
	        		Quest_Input->Set_EIR__Simulation__SSA_SDM_Details  (	
	        			$i_Simulate_Easy_Start::Current_Simulation_ID  ,     // provide context by pointing to Simulation Item
	                  1 // TODO later, once interface is changed to string... $ i_Simulate_Easy_Start::Simulation_Repeats    	 	 // how many stochastic repeats are scheduled
	                ) ; 

				 	$i_Simulate_Easy_Start::CurrentSimulationTask->Put_Simulation_Type_Stochastic_Deterministic	( 
						$i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic 			// std::string Simulation_Type_Stochastic_Deterministic_vpar 
					) ;
			
				
				}
				
			 	$i_Simulate_Easy_Start::CurrentSimulationTask->Put_Method_of_Simulation	( 
						$i_Simulate_Easy_Start::Method_of_Simulation  // std::string Method_of_Simulation_vpar 
				) ;

				
			 	$i_Simulate_Easy_Start::CurrentSimulationTask->Put_Simulation_Single_Run_Repeats_Planned	( 
						$i_Simulate_Easy_Start::Number_Of_Single_Run_Repeats_Planned   
				) ;

				
				
			
			
    

				
				
				
				// 4. Add DAE Details if necessary				
				if ( $i_Simulate_Easy_Start::Simulation_SubCagetory == "DAE_IDAS_Dense") {
	        		 Quest_Input->Set_EIR__Simulation__DAE_IDAS_Details  (	// TODO rename to DAE_IDAS_dense
	        			
	        			 $i_Simulate_Easy_Start::Current_Simulation_ID  ,     // Provide context by pointing to Simulation Item
	                     $i_Simulate_Easy_Start::Relative_Tolerance    ,	 	 // Default tolerance for the solver
	                     $i_Simulate_Easy_Start::Initial_Stepsize     	 	 // Initial stepsize for the solver
	                  ) ; 
					$i_Simulate_Easy_Start::CurrentSimulationTask->Put_Simulation_Type_Stochastic_Deterministic	( 
						$i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic 			// std::string Simulation_Type_Stochastic_Deterministic_vpar 
					) ;
				}
				
				
	 			
	 			
	 			
	 		 // DEBUG:
	        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
						std::cout 	<< "   Simulation Simple:"
									<< "   Simulation_Type_Precise_Approximation 	= "  	<< $i_Simulate_Easy_Start::Simulation_Type_Precise_Approximation  
									<< "   Simulation_Type_Stochastic_Deterministic	= "  	<< $i_Simulate_Easy_Start::Simulation_Type_Stochastic_Deterministic  
									<< "   Method_of_Simulation 					= "  	<< $i_Simulate_Easy_Start::Method_of_Simulation  
							
									<< "   Time Start = "  	<< $i_Simulate_Easy_Start::Simulation_Time_Start 
									<< "   Stop = "  		<< $i_Simulate_Easy_Start::Simulation_Time_Stop  
									
									<< "   DAE RelTol = "  	<< $i_Simulate_Easy_Start::Relative_Tolerance  
									<< "   InitStep = "  	<< $i_Simulate_Easy_Start::Initial_Stepsize  
	
									<< "   Number_Of_Single_Run_Repeats_Planned 	= "  	<< $i_Simulate_Easy_Start::Number_Of_Single_Run_Repeats_Planned  

									<< "   Repeats 			(old EIR 2013)	= "  	<< $i_Simulate_Easy_Start::Simulation_Repeats 
									<< "   Simulation_SubCagetory 	(old EIR 2013)	= "  	<< $i_Simulate_Easy_Start::Simulation_SubCagetory 
									<< std::endl; 
			}
		} 
		///          C++ code   	//	<< "   Simulator_Name = "  	<< $i_Simulate_Easy_Start::Simulator_Name 
		/// C++ left over 	         //	$i_Simulate_Easy_Start::Simulator_Name = "SSA_SDM";
		/// WARNING: If comments like these are left in the init c++ code above or elsewhere, they will mess up things: ANTLR will replace the $i variables and c++ will not be happy....
		
		

	;
		

 b_Simulator_Name  :		b_Identifier ;
 b_Simulation_Time_Start  :	b_Number_Unsigned ;
 b_Simulation_Time_Stop  :	b_Number_Unsigned ;
 b_Relative_Tolerance  :	b_Number_Unsigned ;
 b_Initial_Stepsize  :		b_Number_Unsigned ;
 
 
 
 
 
 
 
 
 
 c_Limit_CPUtime_statement
 	
	scope {

      		Evolvix::Simulation_ID 	Current_Simulation_ID; 
             	EIR_2014::SimulationTask* CurrentSimulationTask  ;   
     	
			std::string			    Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive        ;    
			std::string			    Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer        ;    
			std::string			    Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer        ;    
			
			std::string 				Compute_Environment_ToWhich_Limit_Applies     	   ;	 
			std::string 				Compute_TaskType_ToWhich_Limit_Applies     	   ;	 
      	
      	

				
				
      	
    	}
	@init
	{		
	
			// Get Simulation ID from current Quest, BUT There should not be any new Simulation task generated
			// Limits should be independent of task and thus be stored outside else weird links get generated.
	
        	$c_Limit_CPUtime_statement::CurrentSimulationTask  = new   EIR_2014::SimulationTask (myQuest);  
		$c_Limit_CPUtime_statement::Current_Simulation_ID = $c_Limit_CPUtime_statement::CurrentSimulationTask -> Get_Simulation_ID () ; 
			// 2014: Auto Initialize... => allow multiple simulations in one quest.... // 2013: -1 ;  // not yet initialized
		
		$c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive  	= "60"       		;    // 2017 addition
		$c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer  	= "1000"       		;    // 2017 addition
		$c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer  	= "72000"       	;    // 2017 addition
		
		
		$c_Limit_CPUtime_statement::Compute_Environment_ToWhich_Limit_Applies     	= "watch" 	   	 ;	// default	
		$c_Limit_CPUtime_statement::Compute_TaskType_ToWhich_Limit_Applies    		= "SimulationSingleRun"      ;          // 
		

		      ///   "Limit interactive       CPU_time  to  " ( TimeInSeconds            :["sec/sim"]   )?
		      ///   "Limit batch   CPU_time  to  " ( TimeInSeconds                      :["sec/sim"]   )?
		      ///   "Limit cloud   CPU_time  to  " ( TimeInSeconds                      :["sec/sim"]   )?


		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: Limit_CPUtime_statement"    
			;
		}
			
	}
		/// C++ left over 	//	$ i_Simulate_Easy_Start::Simulator_Name = "SSA_SDM";
		/// WARNING: If comments like these are left in the init c++ code above or elsewhere, they will mess up things: 
		/// ANTLR will replace the $ i variables and c++ will not be happy....
		 

	:	
			
				
    // Reviewed syntax to level of OOv1  2017-08-10 Lion + Jocy OK with the following:
    //    "Limit watch      CPUtime  to  max " ( TimeInSeconds            		:["sec/sim"]   )?
    //    "Limit batch      CPUtime  to  max " ( TimeInSeconds                      :["sec/sim"]   )?
    //    "Limit cloud      CPUtime  to  max " ( TimeInSeconds                      :["sec/sim"]   )?
		
		
		'Limit' ws+ 
		(
			( b_Compute_Environment_ToWhich_Limit_Applies_KeywordIdentifier ws+ { 
				$c_Limit_CPUtime_statement::Compute_Environment_ToWhich_Limit_Applies = $b_Compute_Environment_ToWhich_Limit_Applies_KeywordIdentifier.text;  
			} )
		)
		
		'CPUtime' ws+  'to' ws+ 'max' ws+ 
		
		(
			( b_Limit_CPU_time  ws+ { 
			
			if ($c_Limit_CPUtime_statement::Compute_Environment_ToWhich_Limit_Applies == "watch" ) {
			   $c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive = $b_Limit_CPU_time.text;  
			}
				
			if ($c_Limit_CPUtime_statement::Compute_Environment_ToWhich_Limit_Applies == "batch" ) {
			   $c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer = $b_Limit_CPU_time.text;  
			}
				
			if ($c_Limit_CPUtime_statement::Compute_Environment_ToWhich_Limit_Applies == "cloud" ) {
			   $c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer = $b_Limit_CPU_time.text;  
			}
				
			// If none of the above apply, then the default remains what was put there at initialization time above (= watch)
			
			} )
			
		)
		(
			':["sec/sim"]'  ws+   {   $c_Limit_CPUtime_statement::Compute_TaskType_ToWhich_Limit_Applies    	= "SimulationSingleRun"  ;
						// capture time unit separately some time later	SingleSimulation_RunTime_Seconds
			  } 
		) 
		
		

	 	{   //Export parsing results here  
	 	
	//TODO   - May need to initialize the simulation ID here ....   			
	 			
	 			
	 			// 1. Get the ID for the current simulation (and generate the Simulation Item if necessary)
	 			//    no longer needed to:   $i_Simulate_Easy_Start::Current_Simulation_ID	= Quest_Input->Add_Simulation();
	 			//    This is now done at Simulation statement init time above : Current_Simulation_ID = CurrentSimulationTask -> Get_Simulation_ID ()
				//    Current_Simulation_ID   is set in the process, so the old interface can still be used..... 
				//    The new one is available at :   CurrentSimulationTask -> method...
				
			
		//   			 GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive  	= "60"       		;    // 2017 addition
		//    GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer  	= "1000"       		;    // 2017 addition
		//    GlobalCurrentLimit__Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer  = "72000"       		;    // 2017 addition




        
        Quest_Input-> Put_EIR_Limitation_CPUtime_SingleRunRepeat_Enforceable  (
        
        		$c_Limit_CPUtime_statement::Compute_Environment_ToWhich_Limit_Applies, //   const std::string& Compute_Environment_vrpar ,
                	$b_Limit_CPU_time.text , // const std::string& Limit_CPUtime_statement_vrpar ,
                	$c_Limit_CPUtime_statement::Compute_TaskType_ToWhich_Limit_Applies   //  const std::string&  Compute_TaskType_ToWhich_Limit_Applies_vrpar
                
                // Reviewed syntax to level of OOv1  2017-08-10 Lion + Jocy OK with the following:
                //    "Limit watch      CPUtime  to  max " ( TimeInSeconds            		    :["sec/sim"]   )?
                //    "Limit batch      CPUtime  to  max " ( TimeInSeconds                      :["sec/sim"]   )?
                //    "Limit cloud      CPUtime  to  max " ( TimeInSeconds                      :["sec/sim"]   )?
                
                );
				
					
					/*
					
										// 2. Add simulation time.
						        		Quest_Input->Set_EIR__Simulation__Time (	
						        			
						        			$ c_Limit_CPUtime_statement::Current_Simulation_ID  ,     // provide context by pointing to Simulation Item
						                    $ c_Limit_CPUtime_statement::Simulation_Time_Start ,  	 // Default = 0
						                    $ c_Limit_CPUtime_statement::Simulation_Time_Stop    	 // Forced global end of simulation (even if TimeSeries would record longer). 
						                ) ; 
						                
                
				 

				
			 	$ c_Limit_CPUtime_statement::CurrentSimulationTask->Put_Simulation_Single_Run_Repeat_CPU_Time_Limit__LiveRuns_Interactive	( 
						$ c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive   
				) ;
			 	$ c_Limit_CPUtime_statement::CurrentSimulationTask->Put_Simulation_Single_Run_Repeat_CPU_Time_Limit__BatchRuns_MyComputer	( 
						$ c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer   
				) ;
			 	$ c_Limit_CPUtime_statement::CurrentSimulationTask->Put_Simulation_Single_Run_Repeat_CPU_Time_Limit__BatchRuns_CloudServer	( 
						$ c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer   
				) ;

				
			
			
    */

				
	 			
	 			
	 			
	 		 // DEBUG:
	        if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
			std::cout 	<< "   Limiting CPUtime of Simulation Simple:"
			
			<< "   Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive 	= "  	<< $c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__LiveRuns_Interactive  
			<< "   Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer 	= "  	<< $c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_MyComputer  
			<< "   Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer   = "  	<< $c_Limit_CPUtime_statement::Computing_Time_Maxmum_Expression_in_Sec__BatchRuns_CloudServer     
			
			<< std::endl; 
		}
		} 
		
 		
 	;
 
 
 
 
 
 
 
 
 
 b_Compute_Environment_ToWhich_Limit_Applies_KeywordIdentifier
 	:	 b_Identifier
 	;
  
 
 b_Limit_CPU_time :		b_Number_Unsigned ;



		
						   	
 
///////////////////////////////// *** implicit *** Simulate_Easy_Start Statement End //////////////////////////////////////////



///////////////////////////////// Info Block Start //////////////////////////////////////////
	
d_InfoBlock 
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
       	///    ( MyMatchedElement { $ MyContextRuleOfMyMatchedElement::MyVariableAsDefinedInScopeOfMyContextRule =  $ MyMatchedElement.text ; } )*
       	/// which repatedly assigns the text of MyMatchedElement element to the variable available.
       	/// While this is not very useful in itself, the same trick can send the info to more useful destinations.
       	 
      	std::string InfoBlockReference; 
      	std::string InfoBlockType; 
      	std::string UserName; 
      	std::string UserIndex; 
      	std::string OneLineSummary; 
      	std::string DetailsText; 
      	std::string AuthorLine; 
    	}
	@init
	{		
		$d_InfoBlock::InfoBlockReference = ""; // TODO implement this...   InfoBlockReference27???
		$d_InfoBlock::InfoBlockType = ""; 
		$d_InfoBlock::UserName = ""; 
		$d_InfoBlock::UserIndex = "";
		$d_InfoBlock::OneLineSummary = "";
		$d_InfoBlock::DetailsText = "";
		$d_InfoBlock::AuthorLine = ""; // TODO: This is potentially many, so need to make an array; maybe store elsewhere...


		// DEBUG:  
        	if (  	Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Category_Initialization_enum ) ) {
			ELOG( STATE_MID ) // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
			<< "Log Parser STARTED interpretation of rule: InfoBlock"    
			;
		}
			
	}
	@after
	{		
		
		// DEBUG:
	 	// std::cout << "\n*** Complete Content of:   d_InfoBlock begin --------- \n"<< $text ;
		// std::cout << "\n*** Complete Content of:   d_InfoBlock end   --------- "<< std::endl;
	}
	:	b_InfoBlockType	ws*							// obligatry
		 			{ $d_InfoBlock::InfoBlockType 	= $b_InfoBlockType.text;    }
	
/*		///////////////////////////////////////////////////////////////////////////////////////////////////
		(	// This block of code reads in UserName and UserIndex in any sequence, where both are optional. 
			// The UIUN and UNUI forms are necessary to be able to extract the strings out of both.
			// TODO: In the Code below: Adjust the base class (here      d_InfoBlock    ) to its rightful identity...
			( b_UserIndex_UIUN ws*  (b_UserName_UIUN ws* )?			// if both are given, then an alternative sequence is allowed too.
				{
					$ d_InfoBlock::UserIndex = $ b_UserIndex_UIUN.text; 
					$ d_InfoBlock::UserName = $ b_UserName_UIUN.text; 
					//DEBUG
					std::cout  << "    UserIndex = "  << $ d_InfoBlock::UserIndex  << "   UserName = "  << $ d_InfoBlock::UserName << std::endl   ;
				}
			 )
			 |
			 (  b_UserName_UNUI ws* ( b_UserIndex_UNUI ws* )? 			// if both are given, then an alternative sequence is allowed too.
				{
					$ d_InfoBlock::UserIndex = $ b_UserIndex_UNUI.text; 
					$ d_InfoBlock::UserName = $ b_UserName_UNUI.text; 
					//DEBUG
					std::cout  << "    UserName = "  << $ d_InfoBlock::UserName    << "   UserIndex = "  << $ d_InfoBlock::UserIndex << std::endl   ;
				}
			 )   |   ( )       // Nothing is a valid option too.
		)  	 // End of reading in UserIndex and UserName 
*/		///////////////////////////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////////////////////////
		(	// This block of code reads in UserName and UserIndex in any sequence, where both are optional. 
			// The UIUN and UNUI forms are necessary to be able to extract the strings out of both.
			// TODO: In the Code below: Adjust the base class (here      d_InfoBlock    ) to its rightful identity...
		//	( b_UserIndex_UIUN ws*  (b_UserName_UIUN ws* )?			// Lookup the version before 2013-07-18 in the repository to see the old version...
		//  TODO: properly clean all this up... (also in other rules...)
		
			 ( Label_UserIndex=b_UserIndex  ws*  (Label_UserName=b_UserName  ws* )?			// if both are given, then an alternative sequence is allowed too.
				{
					$d_InfoBlock::UserIndex = $Label_UserIndex.text; 
					$d_InfoBlock::UserName = $Label_UserName.text; 
					//DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Section_Initialization_enum ) ) {
								std::cout  << "    UserIndex = "  << $d_InfoBlock::UserIndex  << "   UserName = "  << $d_InfoBlock::UserName << std::endl   ;
					}	 
				}
			 )
			 |
			 (  Label_UserName=b_UserName ws* ( Label_UserIndex=b_UserIndex ws* )? 			// if both are given, then an alternative sequence is allowed too.
				{
					$d_InfoBlock::UserIndex = $Label_UserIndex.text; 
					$d_InfoBlock::UserName = $Label_UserName.text; 
					//DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Section_Initialization_enum ) ) {
							std::cout  << "    UserIndex = "  << $d_InfoBlock::UserIndex  << "   UserName = "  << $d_InfoBlock::UserName << std::endl   ;
					}
				}
			 )   
			 |   
			 ( )       // Nothing is a valid option too.
)  	 // End of reading in UserIndex and UserName 
		///////////////////////////////////////////////////////////////////////////////////////////////////
		 ':'	ws* b_OneLineSummary  ws* 						// obligatory
		 			{ $d_InfoBlock::OneLineSummary 	= $b_OneLineSummary.text;   }
		 ( 	 // anything beyond OneLineSummary?
			 (
					( 	b_AuthorLine 	ws* )+			// there was at least one authorline before the details. 	
					(
						(	( 	Label_DetailsText=b_DetailsText   ws* 	// Details follow on AuthorLine
		 					// { $ d_InfoBlock::DetailsText 		= $ Label_DetailsText.text;    }  
		 					// works without problem http://stackoverflow.com/questions/16389578/init-declarator-is-a-non-unique-reference-antlr
							) 			
							(  	b_AuthorLine  	ws* )*	 		// optional
						)
						|
						(	// Only AuthorLines, no details. 
						)
					)	// end of options after one AuthorLine		 
			 )  // End of option: Authorline after OneLineSummary
			 |
			 (	// Details first
					( 	Label_DetailsText=b_DetailsText   		// details text is given directly
		 					// { $ d_InfoBlock::DetailsText 		= $ Label_DetailsText.text;    }  
		 					// works without problem http://stackoverflow.com/questions/16389578/init-declarator-is-a-non-unique-reference-antlr
						ws* 
					) 			
					(  	b_AuthorLine  	ws* )*	 		// optional
			 )	
		 )?  // end of anything beyond OneLineSummary (all is optional)
		 
 			{     
				
		 		$d_InfoBlock::DetailsText 		= $Label_DetailsText.text;    
		 		// works without a problem. http://stackoverflow.com/questions/16389578/init-declarator-is-a-non-unique-reference-antlr
				
				
				// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__Section_Summary_enum ) ) {
						std::cout   << "    InfoBlockType = "  	<< $d_InfoBlock::InfoBlockType  
									<< "   UserIndex = "  		<< $d_InfoBlock::UserIndex  
									<< "   UserName = "  		<< $d_InfoBlock::UserName 		<< std::endl 
									<< "    OneLineSummary = "  << $d_InfoBlock::OneLineSummary << std::endl  
									<< "    DetailsText = "  	<< $d_InfoBlock::DetailsText 	<< "\n";  
					}
			} 
		 
		 (  '(' ws* ( d_InfoBlock ws* )*  ')' ws* )? 					// optional
		 
	;

b_InfoBlockType
	:	K_INFOTYPE_QUEST_DOCU | K_INFOTYPE
	;
b_OneLineSummary
	:	b_String
	;	
b_AuthorLine
	scope 
	{
      	std::string AuthorLineType; // Created, Modified, Reviewed, where Modified is the default.
      	std::string ResearcherID; 
      	std::string Date; 
      	std::string Version; 
    }
	@init
	{		
		// TODO link this Author line back to the infoblock... somehow... $ d_InfoBlock::InfoBlockReference = "InfoRef27???"; 
		$b_AuthorLine::AuthorLineType = "";  
		$b_AuthorLine::ResearcherID = ""; 
		$b_AuthorLine::Date = "";
		$b_AuthorLine::Version = ""; 
		
		// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Initialization_enum ) ) {
							std::cout << "\n--- Found beginning of:   Basic Data for     AuthorLine \n";
					}
	}	
	@after
	{		
		// DEBUG:
		if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) ) {
				std::cout 	<< "    Complete Content of:   Basic Data for     AuthorLine"
							<< "  Type:  " << $b_AuthorLine::AuthorLineType
							<< "  Researcher:  " << $b_AuthorLine::ResearcherID
							<< "  old_DATE:  " << $b_AuthorLine::Date
							<< "  Version:  " << $b_AuthorLine::Version
							<< std::endl;
		}
	}

	:		
	
	
	
	
			( b_AuthorLineType ws*	
					(
						( b_ResearcherID 	ws*
									( 		( b_Date   	 ws*		( b_Version ws* )?  		) 
										|	( b_Version  ws* 		( b_Date ws* )?  			)
									)?
						) 
						|
						( b_Date 	ws*
									( 		( b_ResearcherID  ws* 	( b_Version ws* )?  		) 
										|	( b_Version   	  ws*   ( b_ResearcherID ws* )?  	)
									)?
						) 
						|
						( b_Version ws*	
									( 		( b_Date   		  ws*	( b_ResearcherID ws* )?  	)
										|	( b_ResearcherID  ws* 	( b_Date ws* )?  			)
									)?
						) 
						|
						() // nothing
					)
			)
			|
			( b_ResearcherID  ws*	
					(
						( b_AuthorLineType 	ws*
									( 		( b_Date   	 ws*		( b_Version ws* )?  		) 
										|	( b_Version  ws* 		( b_Date ws* )?  			)
									)?
						) 
						|
						( b_Date 	ws*
									( 		( b_AuthorLineType  ws* 	( b_Version ws* )?  		) 
										|	( b_Version   	    ws*   	( b_AuthorLineType ws* )?  	)
									)?
						) 
						|
						( b_Version ws*	
									( 		( b_Date   		  	ws*		( b_AuthorLineType ws* )?  	)
										|	( b_AuthorLineType  ws* 	( b_Date ws* )?  			)
									)?
						) 
						|
						() // nothing
					)
			)
			|
			( b_Date  ws*	
					(
						( b_ResearcherID 	ws*
									( 		( b_AuthorLineType    	ws*		( b_Version ws* )?  		) 
										|	( b_Version  			ws*     ( b_AuthorLineType ws* )?  			)
									)?
						) 
						|
						( b_AuthorLineType 	ws*
									( 		( b_ResearcherID  ws* 	( b_Version ws* )?  		) 
										|	( b_Version   	  ws*   ( b_ResearcherID ws* )?  	)
									)?
						) 
						|
						( b_Version ws*	
									( 		( b_AuthorLineType    	ws*		( b_ResearcherID ws* )?  	)
										|	( b_ResearcherID  		ws* 	( b_AuthorLineType ws* )?  			)
									)?
						) 
						|
						() // nothing
					)
			)
			|
			( b_Version  ws*	
					(
						( b_ResearcherID 	ws*
									( 		( b_Date   	 		ws*		( b_AuthorLineType ws* )?  		) 
										|	( b_AuthorLineType  ws* 		( b_Date ws* )?  			)
									)?
						) 
						|
						( b_Date 	ws*
									( 		( b_ResearcherID  	ws*   ( b_AuthorLineType ws* )?  		) 
										|	( b_AuthorLineType  ws*   ( b_ResearcherID ws* )?  	)
									)?
						) 
						|
						( b_AuthorLineType ws*	
									( 		( b_Date   		  ws*	( b_ResearcherID ws* )?  	)
										|	( b_ResearcherID  ws* 	( b_Date ws* )?  			)
									)?
						) 
						|
						() // nothing
					)
			)
			 
			
		 
    ;    

   	
b_AuthorLineType
	@init
	{			
		$b_AuthorLine::AuthorLineType = "Modified"; // TODO: turn this into an enum/int...
	}
	:		   	   	
		(		( K_Created | K_created ) 		
					{ $b_AuthorLine::AuthorLineType = "cr" ;
					} 
			| 	( K_Modified | K_modified ) 	
					{ $b_AuthorLine::AuthorLineType = "mo" ;
					}  
			| 	( K_Reviewed | K_reviewed ) 	
					{ $b_AuthorLine::AuthorLineType = "re" ;
					}  
		) 	ws*
		{
		// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_2_enum ) ) {
							std::cout   << "    AuthorLineType = "  << $b_AuthorLine::AuthorLineType << "\n";  
					}
		}
   	 ;
	   	   	
b_DetailsText
	:	b_String // Up to the user if this is double quoted or triple double quoted.
	;
b_ResearcherID
	:	( 	K_By  | K_by	)  ws* 
			// maybe crash causing??	(	old_IDENTIFIER  ws* { $ b_AuthorLine::ResearcherID = $ b_ResearcherID.text   ; }   // Alternative: $ old_IDENTIFIER.text; 
 	 	(	b_UserName ws*
 	 	
   	 	    // TODO: eventually introduce replace here....  b_Identifier_or_String_or_ReplaceStatement   ws* 
 	 	 	{ $b_AuthorLine::ResearcherID = $b_UserName.text  ;  }
		)  
		{
			//DEBUG:   
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_2_enum ) ) {
							std::cout   << "    ResearcherID = "  << $b_AuthorLine::ResearcherID << "\n";  
					}
		}

	;
			 


b_Date
	:	( 	K_On  | K_on	)  ws* 
		(	old_DATE   ws* { $b_AuthorLine::Date = $old_DATE.text  ;  } )   // Alternative: $ old_IDENTIFIER.text;  
// 	 	| 	b_String    ws* 
// 	 	| 	b_ReplaceStatement ws* 
		 
		{
			//DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_2_enum ) ) {
							std::cout   << "    old_DATE = "  << $b_AuthorLine::Date << "\n";   
					}
		}
	;

b_Version
	:	( 	K_Version  | K_version	)  ws* 
		(	
 	 	 	// TODO eventually introduce Replace here.... b_Identifier_or_String_or_ReplaceStatement
 	 	 	
 	 	 	( b_UserName   ws* 		 			{ $b_AuthorLine::Version = $b_UserName.text  ;  } )
        |  (  b_UserIndex  ws* 					{ $b_AuthorLine::Version = $b_UserIndex.text  ;  } )
        
//		|	b_Version_v0r0c0   ws* // No longer needed as Identifier captures this case...
// 	 	| 	b_ReplaceStatement ws* 
		) 
		{
			//DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_2_enum ) ) {
							std::cout   << "    Version = "  << $b_AuthorLine::Version << "\n";     
					}
			 
		} 
	;
	
// Problem: the v0r0c0 is recognized by the lexer as an identifier. 
//          ==> No point in trying to teach the lexer; It would lead to an ugly grammar, similar to the Float/Int/UserIndex solution.
//              And all we would gain would be a restriction at the version level. If versions can be strings, why not identifiers?
//              If versions can be Replaced by "...", why not do the whole consistency cecking for version in some transformer...
//			b_Version_v0r0c0	
//				:	 '!'	old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL // 'r' DIGIT+ 'c' DIGIT+  )  // v#r#c# (= version # release # change #)
//				;	


///////////////////////////////// InfoBlock Statements End //////////////////////////////////////////


///////////////////////////////// General Basic Parser Rules for Basic Building Blocks  //////////////////////////////////////////

/*
b_UserIndex
	:		DIGITS//  ( DIGITS | '.' )+ 
			 
	 	   //INTEGER ('0'..'9' | '.')*  )   // DIGIT*  // ( PUNCT_DOT | DIGIT)*
	;
	
	*/
b_UserName
    scope {
	      	std::string FinalString; 
		    long 		LineNumber; 
		    long 		PositionInLine; 
    }
	@init
	{		
		$b_UserName::FinalString 		= ""; 
		$b_UserName::LineNumber 		= 0; 
		$b_UserName::PositionInLine 	= 0; 
		// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_3_enum ) ) {
							std::cout << "\n--- Found beginning of:   Basic Data for     UserName \n";
					}
	}
	@after
	{	// DEBUG: 
	
		// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_3_enum ) ) {
							std::cout 	<< "    Complete Content of:   Basic Data for     UserName at Line "  
							<< $b_UserName::LineNumber  << " Position "  
							<< $b_UserName::PositionInLine << " ==  "
							<< $b_UserName::FinalString << std::endl;
					}
	
	}	
	:	
		// TODO Later: do allow UserName to be replaced. 
		// this allows easy switching of attributes in certain Item definitions from one Item to another
 		
 		// b_Identifier_or_String_or_ReplaceStatement
 		
 		 // 	( K_Replace ws* K_by ws*  ) =>   b_ReplaceStatement   	| 

	
	
	    old_STRING
			{   $b_UserName::FinalString 		= $old_STRING.text  ; 
		//		$ b_UserName::LineNumber 		= $ old_STRING.line ;  // ->get_line()
		//		$ b_UserName::PositionInLine 	= $ old_STRING.pos ; //->get_charPositionInLine()
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout  << "    old_STRING =   "  << $old_STRING.text  << std::endl   ; 
					}
			}	
	|	old_IDENTIFIER
			{   $b_UserName::FinalString 		= $old_IDENTIFIER.text  ; 
			//	$ b_UserName::LineNumber 		= $ old_IDENTIFIER.line ; 
			//	$ b_UserName::PositionInLine 	= $ old_IDENTIFIER.pos ; //->get_charPositionInLine()
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
						 std::cout  << "    old_IDENTIFIER =   "  << $old_IDENTIFIER.text  << std::endl   ; 
					}
			}	
	;
	 
	

b_UserName_UNUI  :	b_UserName ;
b_UserName_UIUN  :	b_UserName ;

b_UserIndex_UNUI  :	b_UserIndex ;
b_UserIndex_UIUN  :	b_UserIndex ;

	
b_UserIndex
    scope {
	      	std::string FinalString; 
		    long 		LineNumber; 
		    long 		PositionInLine; 
    }
	@init
	{		
		$b_UserIndex::FinalString 		= ""; 
		$b_UserIndex::LineNumber 		= 0; 
		$b_UserIndex::PositionInLine 	= 0; 
		// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout << "\n--- Found beginning of:   Basic Data for     UserIndex \n";
					}
		
	}
	@after
	{	// DEBUG: 
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout 	<< "    Complete Content of:   Basic Data for     UserIndex "  
						//	<< "at Line "   << $ b _UserIndex::LineNumber  << " Position "  << $ b_UserIndex::PositionInLine << " ==  "
						<< $b_UserIndex::FinalString << std::endl;
					}
	
	}	
	:	old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL
			{   	
			//	$ b_UserIndex::FinalString 		= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL->getText()  ; 
			//	$ b_UserIndex::LineNumber 		= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL->get_line() ; 
			//	$ b_UserIndex::PositionInLine 	= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL->get_charPositionInLine() ; 
				$b_UserIndex::FinalString 		= $old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL.text  ; 
		//			$ b_UserIndex::LineNumber 		= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL.line ; 
		//			$ b_UserIndex::PositionInLine 		= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL.pos ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
						 std::cout  << "    old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL =   "  << $b_UserIndex::FinalString  << std::endl   ; 
					}
			}	
	|	old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL
			{   $b_UserIndex::FinalString 		= $old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL.text  ; 
			//		$ b_UserIndex::LineNumber 	= $ old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL.line ; 
			//		$ b_UserIndex::PositionInLine 	= $ old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL.pos ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			 			std::cout  << "    old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL =   "  << $b_UserIndex::FinalString  << std::endl   ; 
					}
			}	
	|	old_USERINDEX_3LEVEL_OR_MORE
			{   $b_UserIndex::FinalString 		= $old_USERINDEX_3LEVEL_OR_MORE.text  ; 
			//		$ b_UserIndex::LineNumber 	= $ old_USERINDEX_3LEVEL_OR_MORE.line ; 
			//		$ b_UserIndex::PositionInLine 	= $ old_USERINDEX_3LEVEL_OR_MORE.pos ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			 				std::cout  << "    old_USERINDEX_3LEVEL_OR_MORE =   "  << $b_UserIndex::FinalString  << std::endl   ; 
					}
			}	
	;
	
b_Number_Unsigned
    scope {
	      	std::string FinalString; 
		    long 		LineNumber; 
		    long 		PositionInLine; 
    }
	@init
	{		
		$b_Number_Unsigned::FinalString 		= "NoNumberHere"; 
		$b_Number_Unsigned::LineNumber 		= 0; 
		$b_Number_Unsigned::PositionInLine 	= 0; 
		// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout << "\n--- Found beginning of:   Basic Data for     Number_Unsigned \n";
					}
	}
	@after
	{	// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout 	<< "    Complete Content of:   Basic Data for     Number_Unsigned  " << $b_Number_Unsigned::FinalString << std::endl;
						//  << "at Line" << $ b_Number_Unsigned::LineNumber  << " Position "  << $ b_Number_Unsigned::PositionInLine << " ==  "
					}
					
			if ($b_Number_Unsigned::FinalString 	== "NoNumberHere") {$b_Number_Unsigned::FinalString 		= "";}		
					
	}	
	:	old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL
			{   $b_Number_Unsigned::FinalString 		= $old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL.text; // ->getText()  ; 
			//	$ b_Number_Unsigned::LineNumber 		= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL->get_line() ; 
			//	$ b_Number_Unsigned::PositionInLine 	= $ old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL->get_charPositionInLine() ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  			std::cout  << "    old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL =   "  << $old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL.text  // ->getText()  
			  			<< std::endl   ; 
					}
			}	
	|	old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL
			{   $b_Number_Unsigned::FinalString 		= $old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL.text; // ->getText()  ; 
			//	$ b_Number_Unsigned::LineNumber 		= $ old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL->get_line() ; 
			//	$ b_Number_Unsigned::PositionInLine 	= $ old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL->get_charPositionInLine() ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  				std::cout  << "    UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL =   "  
			  				<< $old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL.text  // ->getText()  
			  				<< std::endl   ; 
					}
			}	
	|	old_UNSIGNED_FLOAT_WITH_EXPONENT
			{   $b_Number_Unsigned::FinalString 		= $old_UNSIGNED_FLOAT_WITH_EXPONENT.text; // ->getText()  ; 
			//	$ b_Number_Unsigned::LineNumber 		= $ old_UNSIGNED_FLOAT_WITH_EXPONENT->get_line() ; 
			//	$ b_Number_Unsigned::PositionInLine 	= $ old_UNSIGNED_FLOAT_WITH_EXPONENT->get_charPositionInLine() ; 
			// DEBUG
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			  				std::cout  << "    old_UNSIGNED_FLOAT_WITH_EXPONENT =   "  << $old_UNSIGNED_FLOAT_WITH_EXPONENT.text  // ->getText()  
			  				<< std::endl   ; 
					}
			}	
	;
	
	
	
b_Integer_Unsigned
	:	old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL
	;


b_String
	:
		old_STRING
			{ 	// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
			 				std::cout  << 
			 				// "    old_STRING LineNumber = "  << $ old_STRING->get_line()  << "   Position = "  
			 				//<<  $ old_STRING->get_charPositionInLine() << "     "  << 
			 				$old_STRING.text // ->getText()  
			 				<< std::endl   ; 
					}
			}	
    ;    
    
b_Identifier
	:	old_IDENTIFIER     //  TODO '.' leading PUNCT_DOT here....
	   	{
			// DEBUG:
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
				std::cout  
				// << "    old_IDENTIFIER LineNumber = "  << $ old_IDENTIFIER.line  << "   Position = "   <<  $ old_IDENTIFIER->get_charPositionInLine() 
				<< "     "  << $old_IDENTIFIER.text  << std::endl   ; 
							//   Both of the following work in C++:  getCharPositionInLine  get_charPositionInLine
					}
		}
	;



//  Replace or  Adjust  / Process / Compute ...
 b_ReplaceStatement 	
 	 //  	@after{  	std::cout  << "   b_ReplaceStatement @after = " << $ text <<  std::endl ; }  // Makes the code crash in the b_Identifier_or_String_or_ReplaceStatement @ after $ text...
 	 //	    @after{  	std::string a = $ text   ; }  // same as the cout statement above...
  	:	( K_Replace ws* K_by ws* 
 	
	( 
 			b_Identifier 
				{   if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
 					std::cout  << "    b_ReplaceStatement = "  << $b_Identifier.text   << std::endl   ; } 
 			    } 			
 			|  b_String   
		 		{ 	
		 		
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
							std::cout  << "    b_ReplaceStatement = "   << $b_String.text    << std::endl   ;					
					}
		 		
		 		}
		 )
	)
 ;	

b_Identifier_or_String_or_ReplaceStatement 
// TODO: resolve the following: how should be best document the parser activity?
// Activating the following line makes the code crash if any other rule wants to print a statement including the results of this rule...   
// @after{  	std::cout  << "    b_Identifier_or_String_or_ReplaceStatement @after = " << $text<<  std::endl ; }  // Makes the code crash in the b_ReplaceStatement @after $text...
	: 
	
 		( 
 			( K_Replace ws* K_by ws*  ) =>   b_ReplaceStatement   
		 		//	{  std::cout  << "    b_Identifier_or_String_or_ReplaceStatement = "   << $ b_ReplaceStatement.text << std::endl   ;  }  //  this print... leads to CRASH with ugly seg fault in low level fragment.. 
		 		// 	{  std::string a = $ b_ReplaceStatement.text    ;  }  //  this assignment also ... leads to CRASH with ugly seg fault in low level fragment.. 
 			|  ( ~K_Replace   ) => b_Identifier   
		 		 	{  
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
		 		 			std::cout  << "    b_Identifier_or_String_or_ReplaceStatement = "   << $b_Identifier.text << std::endl   ;  
					}
		 		 	}  // works
 			|  b_String   
		 		 	{  
					if (  Debug_Parser_Verbosity_Current >= static_cast<long>(DebugParser__BasicData_Level_4_enum ) ) {
		 		 			std::cout  << "    b_Identifier_or_String_or_ReplaceStatement = "   << $b_String.text << std::endl   ;  
					}
		 		 	}   // works 
		 )
	;

	
	
	
///////////////////////////////////////////////////////
//
//	WHITESPACE
//	

// 	a more flexible statement will be attempted above
//	in the context of expressions to encourage users
//	to use more whitespace around symbols (but not
//	force users right now; this is to keep Evolvix 
//	formalism options open).
//	see: eCalc_WhitespaceFlexiEdu
	
// Make all Whitespace and comments explicit...; Usually, where WS is allowed, Comments are too, but not always.... 
// TODO: What about comments in equations??

// do n for new lines and s for spaces...?

			
// TODO: Cleanup: the following is not needed at the moment. 
w		// whitespace without comments
	:	(	old_LINE_ENDING 
		| 	old_SPACE_TAB
		)  
	;

// TODO: Cleanup: remove comments from here; 	
ws		// whitespace with comments
	:	(	//   old_COMMENT_SINGLE_LINE  |  	COMMENT_MULTI_LINE_NESTED   | 	// It does not work to deal with comments in the parser. ==> hide comments => no need to deal with it in parser...
			old_LINE_ENDING 
		| 	old_SPACE_TAB 
	//	|   b_DebugStatement   // this makes antlr - java crash...
		)  
	;
	
	
c_DebugStatement
	:	     	K_Debug		
	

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
		( 	(K_On | K_on) // Turn Debugger on in principle by setting Debug_Verbosity_Max to the highest possible value allowed here (long = 1e9)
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
		( 	(K_Off | K_off) 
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

	 
	 
	 

	/*
b_Integer
	:	  DIGITS
	; 

// b_Integer_Unsigned :	('0'..'9')+ ;

b_Number_Seth_or_Digits 
	:	( NUMBER_SETH | DIGITS ) ;

b_Integer_Signed :	('+'|'-') DIGITS
    ;

b_Number_Unsigned 
 	:	 b_Float_Unsigned |  b_Integer // b_Integer_Unsigned�'.'? b_Integer_Unsigned? b_Exponent?
;
b_Float_Signed
	:	('+'|'-')? b_Float_Unsigned
	;
	
b_Float_Unsigned
    :   DIGITS '.' DIGITS b_Exponent?
    |    '.' DIGITS b_Exponent?
    |   DIGITS b_Exponent
    ;
b_Exponent
	:	('e'|'E') ('+'|'-')? DIGITS ;
	
	*/

////////////////////////////////////////////////////////////////////////////////////////
/// Tokens for Keywords
/// In the future, implement these with the tokens command or some clever token dictionary.
///  	
///  	tokens {
///  		KC_QUEST='Quest';
///  	} // end of list of tokens
///  
/// For now just implement very high priority (i.e. early in list) Lexer Rules to generat the keyword tokens. 
///  	
///  	

// KC_QUEST :	'Quest' ;
//


		
    
 
 
 
 
 

old_IDENTIFIER  
		// can match multiple alternatives (ends both ways...):  (LETTER ) ( LETTER | DIGIT |'_')*   ( LETTER | DIGIT )?
	:	(any_Letter_English_Evolvix_Core ) 
		(
			(	( any_Letter_English_Evolvix_Core | any_Digit_Decimal_Evolvix_Core | PUNCT_UNDERSCORE )+   ( any_Letter_English_Evolvix_Core | any_Digit_Decimal_Evolvix_Core ) 
			) 
			| 
			(	( any_Letter_English_Evolvix_Core | any_Digit_Decimal_Evolvix_Core ) 
			)
		)?
		
    ;




// MINUS   :			 '-' ;




// DIGITS		:  DIGIT+ ; // ('0'..'9')+ 	;	

// NUMBER_SETH	: 	DIGIT+('.'DIGIT+)?   ;


num_Unsigned_Integer
	:	any_Digit_Decimal_Evolvix_Core+
	;
name_Flexi_Index_Element
	:	PUNCT_DOT (any_Digit_Decimal_Evolvix_Core )+
	;	
old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL
	:	any_Digit_Decimal_Evolvix_Core+
	;
	 
	
	// DANGER_DEACTIVATE_2017_08_Lion_FIX_THIS_HACK
			old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL
					:	( any_Digit_Decimal_Evolvix_Core+ PUNCT_DOT any_Digit_Decimal_Evolvix_Core+ )   // 1.2 can be UserIndex or Float without exponent
					// no longer allowed in puncutation syntax, where leading PUNCT_DOT is an item; Maybe allow later, but not for now!      |	(        PUNCT_DOT DIGIT+ )	// .05 is short for 0.05  // leading PUNCT_DOT is allowed in UserIndex
					|	( any_Digit_Decimal_Evolvix_Core+ PUNCT_DOT        )	// 1.   is short for 1.0 and should not be a syntax error for float or UserIndex, even if unusual
					;
				
			old_UNSIGNED_FLOAT_WITH_EXPONENT
					:	
							( old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL 	old_EXPONENT  )  // 2.2e5 etc
						| 	( old_UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL  				old_EXPONENT  )	 // 1e5  is a valid float too
					;
				
			
			old_USERINDEX_3LEVEL_OR_MORE
					:	old_UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL PUNCT_DOT ( PUNCT_DOT | any_Digit_Decimal_Evolvix_Core )*   // allow PUNCT_DOT at the end.
					;
				
			old_DATE
					:	any_Digit_Decimal_Evolvix_Core any_Digit_Decimal_Evolvix_Core any_Digit_Decimal_Evolvix_Core any_Digit_Decimal_Evolvix_Core
						 '-' any_Digit_Decimal_Evolvix_Core any_Digit_Decimal_Evolvix_Core '-' any_Digit_Decimal_Evolvix_Core any_Digit_Decimal_Evolvix_Core
						    // YYYY-MM-DD is easier to parse, internationally compatible and Y2.1K proof
					;
				
			// fragment DIGIT	 		: ('0'..'9')  ;
				old_EXPONENT	 	: ( Lowercase_e | UPPERCASE_E ) ( PUNCT_PLUS_SIGN | PUNCT_HYPHEN_MINUS_SIGN)? any_Digit_Decimal_Evolvix_Core+ ;
	

/*´

b_Date
	:	  DIGITS '-' DIGITS '-' DIGITS  // TODO to make it more specific...//  	'0'..'9' '0'..'9' '0'..'9' '0'..'9'  '-' '0'..'9' '0'..'9'   '-' '0'..'9' '0'..'9'
// 	 	 	b_String   
// 	 	| 	b_ReplaceStatement


	
b_Integer
	:	  DIGITS
	; 

// b_Integer_Unsigned :	('0'..'9')+ ;

b_Number_Seth_or_Digits 
	:	( NUMBER_SETH | DIGITS ) ;

b_Integer_Signed :	('+'|'-') DIGITS
    ;

b_Number_Unsigned 
 	:	 b_Float_Unsigned |  b_Integer // b_Integer_Unsigned�'.'? b_Integer_Unsigned? b_Exponent?
;
b_Float_Signed
	:	('+'|'-')? b_Float_Unsigned
	;
	
b_Float_Unsigned
    :   DIGITS '.' DIGITS b_Exponent?
    |    '.' DIGITS b_Exponent?
    |   DIGITS b_Exponent
    ;
b_Exponent
	:	('e'|'E') ('+'|'-')? DIGITS ;


*/





old_LINE_ENDING  : ( ASCII_Control_CARRIAGE_RETURN_in_C? ASCII_Control_LINE_FEED_in_C ) 
	; // {$channel=HIDDEN;}  // careful, this clashes with Whitespace assumptions (i.e. all whitespace is hidden...)

old_SPACE_TAB
	:	 ( PUNCT_SPACE | ASCII_Control_HORIZONTAL_TAB_in_C )
	;

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

// STRING_TRIPLE_QUOTE
//    :  '"""'('"')* ( ESC_SEQ | ~('\\'|'"""') )* '"""'('"')*
//    ;
// Needs more work: ANTLR complains about being able to match multiple """ alternatives.... 


// STRING_TRIPLE_QUOTE
//    :  '\'\'\''('"\'')* ( ESC_SEQ | ~('\\'|'\'\'\'') )* '\'\'\''('\'')*
//    ;

// STRING_TRIPLE_QUOTE :  '\'\'\''  ( ESC_SEQ | ~('\\') )* '\'\'\''// ('\'')*  ;
    
//CHAR or  STRING_SINGLE_QUOTED  :  '\'' ( ESC_SEQ | ~('\''|'\\') ) '\''  ;


/*

STRING_DOUBLE_QUOTED 
    :  '"' ( ESC_SEQ | ~( '\\' | '"' ) )* '"'   
    ;
    
    
STRING_TRIPLE_QUOTED 
    options { k = 4;    } :
        	'\'\'\'' ( ESC_SEQ | ~( '\\'  ) )*  '\'\'\'' 
    ;    
    
  */  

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
        |   '"' (ESC_SEQ|~('\\'|'\n'|'"'))* '"'        // TODO: Should the \n be in here? Why can't that be in a String??  . Also, handle EOF better...
        )
	;



























any_Letter_or_Digit_English_Evolvix_Core  
: (
		any_UPPERCASE_LETTER_English_Evolvix_Core 
	|	any_Lowercase_Letter_English_Evolvix_Core
	|	any_Digit_Decimal_Evolvix_Core
) ;


any_Letter_English_Evolvix_Core  
: (
		any_UPPERCASE_LETTER_English_Evolvix_Core 
	|	any_Lowercase_Letter_English_Evolvix_Core
) ;

any_Digit_Decimal_Evolvix_Core  
: (
            DIGIT_0  
      |     DIGIT_1  
      |     DIGIT_2  
      |     DIGIT_3  
      |     DIGIT_4  
      |     DIGIT_5  
      |     DIGIT_6  
      |     DIGIT_7  
      |     DIGIT_8  
      |     DIGIT_9 
)  ; 

any_Lowercase_Letter_English_Evolvix_Core  
: (
            Lowercase_a  
      |     Lowercase_b  
      |     Lowercase_c  
      |     Lowercase_d  
      |     Lowercase_e  
      |     Lowercase_f  
      |     Lowercase_g  
      |     Lowercase_h  
      |     Lowercase_i  
      |     Lowercase_j  
      |     Lowercase_k  
      |     Lowercase_l  
      |     Lowercase_m  
      |     Lowercase_n  
      |     Lowercase_o  
      |     Lowercase_p  
      |     Lowercase_q  
      |     Lowercase_r  
      |     Lowercase_s  
      |     Lowercase_t  
      |     Lowercase_u  
      |     Lowercase_v  
      |     Lowercase_w  
      |     Lowercase_x  
      |     Lowercase_y  
      |     Lowercase_z  
)  ;

any_UPPERCASE_LETTER_English_Evolvix_Core  
: (
            UPPERCASE_A  
      |     UPPERCASE_B  
      |     UPPERCASE_C  
      |     UPPERCASE_D  
      |     UPPERCASE_E  
      |     UPPERCASE_F  
      |     UPPERCASE_G  
      |     UPPERCASE_H  
      |     UPPERCASE_I  
      |     UPPERCASE_J  
      |     UPPERCASE_K  
      |     UPPERCASE_L  
      |     UPPERCASE_M  
      |     UPPERCASE_N  
      |     UPPERCASE_O  
      |     UPPERCASE_P  
      |     UPPERCASE_Q  
      |     UPPERCASE_R  
      |     UPPERCASE_S  
      |     UPPERCASE_T  
      |     UPPERCASE_U  
      |     UPPERCASE_V  
      |     UPPERCASE_W  
      |     UPPERCASE_X  
      |     UPPERCASE_Y  
      |     UPPERCASE_Z 
) ;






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




DIGIT_0 :  FRAGMENT_DIGIT_0    ;
DIGIT_1 :  FRAGMENT_DIGIT_1    ;
DIGIT_2 :  FRAGMENT_DIGIT_2    ;
DIGIT_3 :  FRAGMENT_DIGIT_3    ;
DIGIT_4 :  FRAGMENT_DIGIT_4    ;
DIGIT_5 :  FRAGMENT_DIGIT_5    ;
DIGIT_6 :  FRAGMENT_DIGIT_6    ;
DIGIT_7 :  FRAGMENT_DIGIT_7    ;
DIGIT_8 :  FRAGMENT_DIGIT_8    ;
DIGIT_9 :  FRAGMENT_DIGIT_9    ;


Lowercase_a :  FRAGMENT_LETTER_Lowercase_a      ;
Lowercase_b :  FRAGMENT_LETTER_Lowercase_b      ;
Lowercase_c :  FRAGMENT_LETTER_Lowercase_c      ;
Lowercase_d :  FRAGMENT_LETTER_Lowercase_d      ;
Lowercase_e :  FRAGMENT_LETTER_Lowercase_e      ;
Lowercase_f :  FRAGMENT_LETTER_Lowercase_f      ;
Lowercase_g :  FRAGMENT_LETTER_Lowercase_g      ;
Lowercase_h :  FRAGMENT_LETTER_Lowercase_h      ;
Lowercase_i :  FRAGMENT_LETTER_Lowercase_i      ;
Lowercase_j :  FRAGMENT_LETTER_Lowercase_j      ;
Lowercase_k :  FRAGMENT_LETTER_Lowercase_k      ;
Lowercase_l :  FRAGMENT_LETTER_Lowercase_l      ;
Lowercase_m :  FRAGMENT_LETTER_Lowercase_m      ;
Lowercase_n :  FRAGMENT_LETTER_Lowercase_n      ;
Lowercase_o :  FRAGMENT_LETTER_Lowercase_o      ;
Lowercase_p :  FRAGMENT_LETTER_Lowercase_p      ;
Lowercase_q :  FRAGMENT_LETTER_Lowercase_q      ;
Lowercase_r :  FRAGMENT_LETTER_Lowercase_r      ;
Lowercase_s :  FRAGMENT_LETTER_Lowercase_s      ;
Lowercase_t :  FRAGMENT_LETTER_Lowercase_t      ;
Lowercase_u :  FRAGMENT_LETTER_Lowercase_u      ;
Lowercase_v :  FRAGMENT_LETTER_Lowercase_v      ;
Lowercase_w :  FRAGMENT_LETTER_Lowercase_w      ;
Lowercase_x :  FRAGMENT_LETTER_Lowercase_x      ;
Lowercase_y :  FRAGMENT_LETTER_Lowercase_y      ;
Lowercase_z :  FRAGMENT_LETTER_Lowercase_z      ;


UPPERCASE_A :  FRAGMENT_LETTER_UPPERCASE_A      ;
UPPERCASE_B :  FRAGMENT_LETTER_UPPERCASE_B      ;
UPPERCASE_C :  FRAGMENT_LETTER_UPPERCASE_C      ;
UPPERCASE_D :  FRAGMENT_LETTER_UPPERCASE_D      ;
UPPERCASE_E :  FRAGMENT_LETTER_UPPERCASE_E      ;
UPPERCASE_F :  FRAGMENT_LETTER_UPPERCASE_F      ;
UPPERCASE_G :  FRAGMENT_LETTER_UPPERCASE_G      ;
UPPERCASE_H :  FRAGMENT_LETTER_UPPERCASE_H      ;
UPPERCASE_I :  FRAGMENT_LETTER_UPPERCASE_I      ;
UPPERCASE_J :  FRAGMENT_LETTER_UPPERCASE_J      ;
UPPERCASE_K :  FRAGMENT_LETTER_UPPERCASE_K      ;
UPPERCASE_L :  FRAGMENT_LETTER_UPPERCASE_L      ;
UPPERCASE_M :  FRAGMENT_LETTER_UPPERCASE_M      ;
UPPERCASE_N :  FRAGMENT_LETTER_UPPERCASE_N      ;
UPPERCASE_O :  FRAGMENT_LETTER_UPPERCASE_O      ;
UPPERCASE_P :  FRAGMENT_LETTER_UPPERCASE_P      ;
UPPERCASE_Q :  FRAGMENT_LETTER_UPPERCASE_Q      ;
UPPERCASE_R :  FRAGMENT_LETTER_UPPERCASE_R      ;
UPPERCASE_S :  FRAGMENT_LETTER_UPPERCASE_S      ;
UPPERCASE_T :  FRAGMENT_LETTER_UPPERCASE_T      ;
UPPERCASE_U :  FRAGMENT_LETTER_UPPERCASE_U      ;
UPPERCASE_V :  FRAGMENT_LETTER_UPPERCASE_V      ;
UPPERCASE_W :  FRAGMENT_LETTER_UPPERCASE_W      ;
UPPERCASE_X :  FRAGMENT_LETTER_UPPERCASE_X      ;
UPPERCASE_Y :  FRAGMENT_LETTER_UPPERCASE_Y      ;
UPPERCASE_Z :  FRAGMENT_LETTER_UPPERCASE_Z      ;







ASCII_C_Control_BELL_ALERT_HUMANS               :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_C_CHARACTER   ;
ASCII_C_Control_BACKSPACE_DELETE_PREVIOUS_CHAR  :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_C_CHARACTER   ;

ASCII_C_Control_HORIZONTAL_TAB                  :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_C_CHARACTER   ;
ASCII_C_Control_LINE_FEED                       :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_LINE_FEED_ASCII_C_CHARACTER   ;
ASCII_C_Control_VERTICAL_TAB                    :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_C_CHARACTER   ;
ASCII_C_Control_FORM_FEED                       :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_FORM_FEED_ASCII_C_CHARACTER   ;
ASCII_C_Control_CARRIAGE_RETURN                 :   FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS   FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_C_CHARACTER   ;
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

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


 
 

    
    fragment FRAGMENT_C99_PREFIX_FOR_COMMON_ASCII_CONTROLS     
        : '\\'     //  e.g. prefix for the t in: \t tab etc. 
        
        ;


    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_SYMBOL_NAME :      'BEL'       ; //   
    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_UNICODE_HEX :      '07'        ; //  
    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_UNICODE_DEC :      '07'        ; //  
    fragment FRAGMENT_CONTROL_BELL_ALERT_HUMANS_ASCII_C_CHARACTER :      'a'         ; //  

    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_SYMBOL_NAME :      'BS'        ; //   
    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_UNICODE_HEX :      '08'        ; //  
    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_UNICODE_DEC :      '08'        ; //  
    fragment FRAGMENT_CONTROL_BACKSPACE_DELETE_PREVIOUS_CHAR_ASCII_C_CHARACTER :      'b'         ; //  

    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_SYMBOL_NAME :      'HT'        ; //   
    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_UNICODE_HEX :      '09'        ; //  
    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_UNICODE_DEC :      '09'        ; //  
    fragment FRAGMENT_CONTROL_HORIZONTAL_TAB_ASCII_C_CHARACTER :      't'         ; // 

    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_SYMBOL_NAME :      'LF'         ; //   
    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_UNICODE_HEX :     ('0A' | '0a') ; //  
    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_UNICODE_DEC :      '10'         ; //  
    fragment FRAGMENT_CONTROL_LINE_FEED_ASCII_C_CHARACTER :      'n'          ; //  

    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_SYMBOL_NAME :      'VT'         ; //   
    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_UNICODE_HEX :     ('0B' | '0b') ; //  
    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_UNICODE_DEC :      '11'         ; //  
    fragment FRAGMENT_CONTROL_VERTICAL_TAB_ASCII_C_CHARACTER :      'v'          ; // 

    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_SYMBOL_NAME :      'FF'         ; //   
    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_UNICODE_HEX :     ('0C' | '0c') ; //  
    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_UNICODE_DEC :      '12'         ; //  
    fragment FRAGMENT_CONTROL_FORM_FEED_ASCII_C_CHARACTER :      'f'          ; // 

    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_SYMBOL_NAME :      'CR'         ; //   
    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_UNICODE_HEX :     ('0D' | '0d') ; //  
    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_UNICODE_DEC :      '13'         ; //  
    fragment FRAGMENT_CONTROL_CARRIAGE_RETURN_ASCII_C_CHARACTER :      'r'          ; // 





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

         
        
        
        
        
      
        
////////////////////////////////////////////////////// UTF8 char parsing here /////////////////////////    
        

// fragment 						// Allow all these inside of selected strings and InfoBlocks. No Need to compose UTF8 in parser (for now...)
UTF8_CodePoint_Above7bit_OK			// All higher code points allowed in Unicode UTF8 ==> (go to ASCII of core Evolvix for lower 7 bits above)
									//    fragment    UTF8_CodePoint_Above7bit_OK
        :
                 (  
                 
                 //		fragment    UTF8_CodePoint_Sequence_OK__WithoutQuotes
                 //		( UTF8_Byte_1of1  )   |    // The first 7 bits of Unicode and/or ASCII ==> are combined above in other ways.
                 	
                 
                 	( OCTAL_ESC_UTF8_Byte_1of2  OCTAL_ESC_UTF8_Byte_2ofN  )
                 |	( OCTAL_ESC_UTF8_Byte_1of3  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )
                 |	( OCTAL_ESC_UTF8_Byte_1of4  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )
                 |	( OCTAL_ESC_UTF8_Byte_1of5  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )
                 |	( OCTAL_ESC_UTF8_Byte_1of6  OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN OCTAL_ESC_UTF8_Byte_2ofN )                 
                 )+
                // TODO EXCLUDE "" and do proper structure.... for a text literal '"' '"'
        ;      

// fragment 						// Allow all these inside of selected strings and InfoBlocks. No Need to compose UTF8 in parser (for now...)
UTF8_CodePoint_Above7bit_KO			// All higher code points allowed in Unicode UTF8 ==> (go to ASCII of core Evolvix for lower 7 bits above)
		:		OCTAL_ESC_UTF8_Byte_Illegal
		;


// 	OCTAL_ESC__UTF8_Byte_1of2 :  	// 	('C0'   'DF')	('300'   '337')		110xxxxx	= 	11000000 to	11011111	32	char
// 	OCTAL_ESC__UTF8_Byte_1of3 :  	// 	('E0'   'EF')	('340'   '357')		1110xxxx	= 	11100000 to	11101111	16 	char
// 	OCTAL_ESC__UTF8_Byte_1of4 :  	// 	('F0'   'F7')	('360'   '367')		11110xxx	= 	11110000 to	11110111	8 	char
// 	OCTAL_ESC__UTF8_Byte_1of5 : 	// 	('F8'   'FB')	('370'   '373')		111110xx	= 	11111000 to	11111011	4 	char
// 	OCTAL_ESC__UTF8_Byte_1of6 : 	// 	('FC'   'FD')	('374'   '375')		1111110x	= 	11111100 to	11111101	2 	char
    
// 	OCTAL_ESC__UTF8_Byte_2ofN : 	//  ('80'   'BF')	('200'   '277')		10xxxxxx	= 	10000000 to	10111111	64 	char
    
		////////////////////////////////////////////////////// UTF8 char parsing  /////////////////////////  
		//
		//  CodeCatchup:	
		//	see 	https://www.ietf.org/rfc/rfc2044.txt
		//			https://www.codeproject.com/Articles/38242/Reading-UTF-with-C-streams#mozTocId645325
		//
		//	UTF-8 encoding breakes the bit-string representing an Unicode Code Point into Bytes
		//		bits      UCS-4 range (hex.)      UTF-8 octet sequence (binary)
		//		7 bits    0000 0000 - 0000 007F   0xxxxxxx											( = 7 bit ASCII characters )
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
OCTAL_ESC_UTF8_Byte_Illegal  //  ('FE'   'FF')	('376'   '377')		1111111x	= 	11111110 to	11111111	2 	char		Fully Illegal in all of UTF-8  = SHOULD Never appear!
    :   
    	'\\' ('3') ('7') ('6'..'7')
    ;

fragment
OCTAL_ESC_UTF8_NULL_Byte  //  ('00'   '00')	('000'   '000')		00000000	= 	00000000 to	00000000	1 	char		Indicates end of string in C and C++
    :   
    	'\\' ('0') 
    ;



/////////////////////////////////////


  
								
							        
								////////////////////////////////////////////////////// UTF8 char parsing here /////////////////////////    
								        
								/*
								fragment UTF8_CodePoint_Above7bit_OK			// All higher code points allowed in Unicode UTF8 ==> (go to ASCII of core Evolvix for lower 7 bits above)
												//    fragment    UTF8_CodePoint_Above7bit_OK
								        :
								                 (  
								                 
								                 //		fragment    UTF8_CodePoint_Sequence_OK__WithoutQuotes
								                 //		( UTF8_Byte_1of1  )   |    // The first 7 bits of Unicode and/or ASCII ==> are combined above in other ways.
								                 	
								                 
								                 	( UTF8_Byte_1of2  UTF8_Byte_2ofN  )
								                 |	( UTF8_Byte_1of3  UTF8_Byte_2ofN UTF8_Byte_2ofN )
								                 |	( UTF8_Byte_1of4  UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN )
								                 |	( UTF8_Byte_1of5  UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN )
								                 |	( UTF8_Byte_1of6  UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN UTF8_Byte_2ofN )                 
								                 )+
								                // TODO EXCLUDE "" and do proper structure.... for a text literal '"' '"'
								        ;        
								        //													//   HEX range		OCTAL range			Binary Range										
								        //	maybe combine rest below in similar ways to the first 128 ...     and while doing it, list all illegal sequences				
								    fragment UTF8_Byte_1of1 : (  '\u01'   '\u7F' ) ;		//  ('01'   '7F')	('001'   '177')		110xxxxx	= 	00000001 to	01111111	127	char above; Excluding Null Character 	
								    
								    fragment UTF8_Byte_1of2 : ( '\\' 'u' ('C0'   'DF') ) ;	// 	('C0'   'DF')	('300'   '337')		110xxxxx	= 	11000000 to	11011111	32	char
								    fragment UTF8_Byte_1of3 : ( '\\' 'u' ('E0'   'EF') ) ;	// 	('E0'   'EF')	('340'   '357')		1110xxxx	= 	11100000 to	11101111	16 	char
								    fragment UTF8_Byte_1of4 : ( '\\' 'u' ('F0'   'F7') ) ;	// 	('F0'   'F7')	('360'   '367')		11110xxx	= 	11110000 to	11110111	8 	char
								    fragment UTF8_Byte_1of5 : ( '\\' 'u' ('F8'   'FB') ) ;	// 	('F8'   'FB')	('370'   '373')		111110xx	= 	11111000 to	11111011	4 	char
								    fragment UTF8_Byte_1of6 : ( '\\' 'u' ('FC'   'FD') ) ;	// 	('FC'   'FD')	('374'   '375')		1111110x	= 	11111100 to	11111101	2 	char
								    
								    fragment UTF8_Byte_2ofN : ( '\\' 'u' ('80'   'BF') ) ;	//  ('80'   'BF')	('200'   '277')		10xxxxxx	= 	10000000 to	10111111	64 	char
								    
								    -----TODO NEXT: spell out the characters to get around the counting problem and check if \uFF is a valid way of entering characters!
								    
								    fragment UTF8_Byte_Illegal : ( '\uFE' | '\uFF' ) ;	// should never appear
									// TODO: test for the UTF8 bytes above but without sufficiently many folloiwng 10xxxxxx bytes! that should be recognizeable and produce a valid error...
								
							*/
								
							
							
							fragment
								OCTAL_ESC
								    :   '\\' ('0'..'3') ('0'..'7') ('0'..'7')
								    |   '\\' ('0'..'7') ('0'..'7')
								    |   '\\' ('0'..'7')
								    ;
								
							fragment
								HEX_digit_full  : ('0'..'9' |'a'..'f'|'A'..'F') ;
								
							         
								        
        



K_INFOTYPE_QUEST_DOCU
	:	'Purpose' |'Question' |'Hypothesis' |'Motivation' 
	;
	

K_INFOTYPE	
	:	'Definition' |'Evidence' |'Speculation' |'Unknown' 
	 	| 'Tutorial' |'Introduction' |'ManualChapter' |'Help' |'FAQ' 
	 	| 'Background' |'Comment' | 'Application' |'Discussion'
	 	| 'Todo' |'ChangeLog' |'Error'  |'Bug' |'Warning' 
	;
	

  
       
        
        
        
////////////////////////////////////////////////////// ASCII CONTROL TREASURES STORED FOR LATER START /////////////////////////    
        
        
        
        
        
        
            

                /*  Direct defs in case they are needed 
                
                            //  Separator Punctuation
                            PUNCT_SPACE_ASCII_32	 		            : ' '  ;
                            PUNCT_COMMA_ASCII_44	 		            : ','  ;
                            PUNCT_SEMI_COLON_ASCII_59	 		        : ';'  ;

                            //  HumanInfoTag    Punctuation
                            PUNCT_EXCLAMATION_MARK_ASCII_33	            : '!'  ;
                            PUNCT_TAG_HASH_NUMBER_SIGN_ASCII_35	 		: '#'  ;



                            //  Data Structure Punctuation for nesting, typing, linking 
                            PUNCT_DOT_FULL_STOP_ASCII_46	 		    : '.'  ;
                            PUNCT_COLON_ASCII_58	 		            : ':'  ;
                            PUNCT_AT_SIGN_ASCII_64	 		            : '@'  ;
                            PUNCT_UNDERSCORE_ASCII_95	 	            : '_'  ;


                            //  Conditional Restrictions Punctuation                                //  (or set operators?)
                            PUNCT_VERTICAL_SLASH_ASCII_124	 	        : '|'  ;    //  use crisp criteria from materialistic sets (abstract, network, arrays)
                            PUNCT_QUESTION_MARK_ASCII_63	 		    : '?'  ;    //  use crisp criteria from category functions (traits) (abstract, network, arrays)
                            PUNCT_TILDE_SWUNG_DASH_ASCII_126	 	    : '~'  ;    //  use fuzzy / probabilistic criteria for deciding logic questions (fuzzy logic + distribution calculus)


                            //  Grouping Brackets Punctuation
                            PUNCT_BRACKET_ROUND_OPENING_ASCII_40	    : '('  ;
                            PUNCT_BRACKET_ROUND_CLOSING_ASCII_41	    : ')'  ;
                            PUNCT_BRACKET_SQUARE_OPENING_ASCII_91	    : '['  ;
                            PUNCT_BRACKET_SQUARE_CLOSING_ASCII_93	    : ']'  ;
                            PUNCT_BRACKET_CURLY_OPENING_ASCII_123	    : '{'  ;
                            PUNCT_BRACKET_CURLY_CLOSING_ASCII_125	    : '}'  ;


                            //  Arithmetic Operators Punctuation
                            PUNCT_HYPHEN_MINUS_SIGN_ASCII_45	 	    : '-'  ;
                            PUNCT_PLUS_SIGN_ASCII_43	 		        : '+'  ;
                            PUNCT_ASTERISK_MULTIPY_ASCII_42	 	        : '*'  ;
                            PUNCT_CARET_CIRCUMFLEX_POWER_ASCII_94       : '^'  ;
                            PUNCT_FORWARD_SLASH_DIVISION_ASCII_47       : '/'  ;


                            //  Comparison operators Punctuation
                            PUNCT_EQUALS_SIGN_ASCII_61	 		        : '='  ;
                            PUNCT_GREATER_THAN_SIGN_ASCII_62 	        : '>'  ;
                            PUNCT_SMALLER_THAN_SIGN_ASCII_60	 	    : '<'  ;


                            // System control and implementation Punctuation

                            PUNCT_AMPERSAND_ASCII_38	 	            : '&'  ;
                            PUNCT_DOLLAR_SIGN_ASCII_36	 		        : '$'  ;
                            PUNCT_BACK_QUOTE_ACCENT_GRAVE_ASCII_96 	    : '`'  ;
                            PUNCT_PERCENT_SIGN_ASCII_37	 		        : '%'  ;




                            // Punctuation for naming synonyms, escaping and quoting
                            PUNCT_BACKWARD_SLASH_ASCII_92	 	        : '\\' ;
                            PUNCT_QUOTATION_MARK_DOUBLE_QUOTE_ASCII_34  : '"'  ;
                            PUNCT_APOSTROPHE_SINGLE_QUOTE_ASCII_39	    : '\'' ;

                    */
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
//////////////////////////////////////////// History Heap for Unicode parsing: //////////////////////////////////////
//////////////////////////////////////////// History Heap for Unicode parsing: //////////////////////////////////////
//////////////////////////////////////////// History Heap for Unicode parsing: //////////////////////////////////////
//////////////////////////////////////////// History Heap for Unicode parsing: //////////////////////////////////////
//////////////////////////////////////////// History Heap for Unicode parsing: //////////////////////////////////////
        
        
        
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









/*   History Heap of ANTLR Parser past: all the following has been deprecated by Lion after 2017-08-20:



fragment
OCTAL_ESC
    :   '\\' ('0'..'3') ('0'..'7') ('0'..'7')
    |   '\\' ('0'..'7') ('0'..'7')
    |   '\\' ('0'..'7')
    ;



*/

			
			 
/* DANGER_DEACTIVATE_2017_08_Lion_FIX_THIS_HACK
UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL
	:	( DIGIT+ DOT DIGIT+ )   // 1.2 can be UserIndex or Float without exponent
	// no longer allowed in puncutation syntax, where leading dot is an item; Maybe allow later, but not for now!      |	(        DOT DIGIT+ )	// .05 is short for 0.05  // leading dot is allowed in UserIndex
	|	( DIGIT+ DOT        )	// 1.   is short for 1.0 and should not be a syntax error for float or UserIndex, even if unusual
	;

UNSIGNED_FLOAT_WITH_EXPONENT
	:	
			( UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL 	EXPONENT  )  // 2.2e5 etc
		| 	( UNSIGNED_INTEGER_OR_USERINDEX_1LEVEL  				EXPONENT  )	 // 1e5  is a valid float too
	;


USERINDEX_3LEVEL_OR_MORE
	:	UNSIGNED_FLOAT_WITH_NO_EXPONENT_OR_USERINDEX_2LEVEL DOT ( DOT | DIGIT )*   // allow dot at the end.
	;

DATE
	:	DIGIT DIGIT DIGIT DIGIT '-' DIGIT DIGIT '-' DIGIT DIGIT   // YYYY-MM-DD is easier to parse, internationally compatible and Y2.1K proof
	;

fragment DIGIT	 		: ('0'..'9')  ;
fragment EXPONENT	 	: ('e'|'E') ( PLUS | HYPHEN)? DIGIT+ ;



fragment LETTER	 		: ('a'..'z') | ('A'..'Z')  ;

*/






 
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
    :   '!' ( UPPERCASE_L | Lowercase_l )  ~('\n'|'\r')*  ( old_LINE_ENDING | EOF )	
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


/*

///////////////////////
// These rules should  never be reached if all lexer symbols above work fine!


ESC_SEQ
    :   '\\' ('b'|'t'|'n'|'f'|'r'|'\"'|'\''|'\\')
    |   UNICODE_ESC
  //  |   OCTAL_ESC
    ;


 

fragment
HEX_DIGIT  : ('0'..'9' |'a'..'f'|'A'..'F') ;


     

fragment
UNICODE_ESC
    :   '\\' 'u' HEX_DIGIT HEX_DIGIT HEX_DIGIT HEX_DIGIT
    ;
*/

	// TODO: Deactivate
 ESC_SEQ 
 	:	FRAGMENT_DIGIT_0
 	;

