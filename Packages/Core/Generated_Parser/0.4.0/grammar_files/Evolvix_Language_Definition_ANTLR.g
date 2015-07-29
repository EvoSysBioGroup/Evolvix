grammar Evolvix_Language_Definition_ANTLR ;



options
{
    language = Cpp;
    
    // Try LL1 ... => no back tracking as before...
    // backtrack=true;  	// helps resolve ambiguities, especially during protoyping
    // memoize=true;		// makes backtrack more efficient at the cost of memory
    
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

    S_Bracket_Round_Open 	= '(' ;
    S_Bracket_Round_Close = ')' ;
    
//    SQUARE_BRACKET_OPEN = '[' ;
//    SQUARE_BRACKET_CLOSE = ']' ;
    
//    ROUND_BRACKET_OPEN 	= '(' ;
//    ROUND_BRACKET_CLOSE 	= ')' ;
    
//    GREATER_THAN 		= '>' ;
//    LESS_THAN 		= '<' ;

    S_Equal 		= '=' ;
    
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

#include "Evolvix/Generated_Parser/Evolvix_Language_Definition_ANTLRLexer.hpp"


#define IdentifierLength_DEFINED 10000
#define ANTLR_text_size_minimum_DEFINED 0  // bytecount of actual string + null-byte  as given by  identifier.text->size

// #include "Evolvix_Headers/Internal_Rep.hpp"

//namespace EIR = Evolvix::Internal_Rep;
//namespace EPB = EIR::Protobuf;



//namespace EIR_2014	 = Evolvix::Evolvix_Internal_Representation ;
// namespace EIR_2014	= Evolvix::Evolvix_Internal_Representation  ;  // Eventually replace with EIR!


#include <cstdlib>  // atol for debug verbosity

}





@lexer::header {
// Evolvix-lexer file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012,2013,2014,2015

#include <iostream>


}

@parser::header {
// Evolvix-parser file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012,2013,2014,2015

#include <iostream>

// Do not put any variable declarations here; that leads to compiler/linker errors!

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
   //     EPB::Quest* myQuest;
  //      EIR::Interface_Input*  Quest_Input;
  //      EIR::Interface_Output* Quest_Output;
    public:
  //      int Set_Quest(EPB::Quest* quest);
        
        
        
		void setDefaultVerbosity();                
        
        
        // The following debug verbosities are above individual files
        long	Debug_Verbosity_Max; 				// max for all executables like parser, transformers, analyzers.
        
        long	Debug_Parser_Verbosity; 			// verbosity is a current global parser state that is above individual files.
        long	Debug_Parser_Verbosity_Max; 		// max for parser verbosity; resets current verbosity. 
        
        
        // TODO: the following Debug switches need redesign...
        long	Debug_Transformer_Verbosity_Max; 	// max for transformer verbosity; does not allow higher verbosities for any transformer. 
        long	Debug_Analyzer_Verbosity_Max; 		// max for analyzer verbosity; resets current verbosity. 
        
        long	Debug_Transformer_X_Verbosity_Max;  // set specific debug states as needed in individual transformers...	
        long	Debug_Analyzer_X_Verbosity_Max;  	// ... or analyzers; may not require these variabels here, if Debug states are set directly in the Internal_Rep
        
        
        // TODO: the following system of switches need to be ordered...
        enum {
        	DebugParser__Lexer_Errors_enum 					= 100 , 
        	DebugParser__Parser_Errors_enum 				= 500 , 
        	DebugParser__DebugStatement_Reporting_enum 		= 900 , 
        	
        	DebugParser__Category_Initialization_enum 		= 1000 , 
        	DebugParser__Category_Initialization_PrintAfter_enum 	= 1800 , 
        	DebugParser__Section_Initialization_enum  		= 2000 ,  
        	DebugParser__Section_Summary_enum		  		= 2500 ,  
        	
        	DebugParser__Field_Initialization_enum  		= 3000 ,  // all f_ rules and i_ rules (implicit...)
        	DebugParser__Field_Summary_enum  				= 3500 ,   
        	DebugParser__DetailData_Initialization_enum  	= 4000 ,  
        	DebugParser__BasicData_Initialization_enum  	= 5000 ,  
        	
        	DebugParser__BasicData_Level_2_enum  	        = 6000 ,  
        	DebugParser__BasicData_Level_3_enum  	        = 7000 ,  
        	DebugParser__BasicData_Level_4_enum  	        = 8000 ,  


        	DebugParser__Lexer_Initialization_enum  		= 9000 ,  
        	
        	DebugParser__Highes_enum  = 1000000   			// end

        } ;
        
}

@members {

//    int Evolvix_Language_Definition_ANTLRParser::Set_Quest(EPB::Quest* quest){
 //       if ( quest == NULL ){
  //          return -1;
   //     }else{
    //        this->myQuest = quest;
    //        Quest_Input  = new EIR::Interface_Input (myQuest);
    //        Quest_Output = new EIR::Interface_Output(myQuest);
    //       // 

            
//            Debug_Parser_Verbosity = 999;  // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
//        	Debug_Verbosity_Max 				= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.

//        	Debug_Parser_Verbosity_Max 			= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        	
        	// TODO adjust the following as needed.
//        	Debug_Transformer_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
 //       	Debug_Analyzer_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
   //     	Debug_Transformer_X_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
     //   	Debug_Analyzer_X_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        
        	
        	
 //           return 0;
   //     }
   // }
   
	void Evolvix_Language_Definition_ANTLRParser::setDefaultVerbosity(){
		Debug_Parser_Verbosity              = 999;  // Default parser verbosity: say nothing unless this stops the parsing (i.e. syntax is not correct).
        Debug_Verbosity_Max 				= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.

        Debug_Parser_Verbosity_Max 			= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        	
        	// TODO adjust the following as needed.
        Debug_Transformer_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        Debug_Analyzer_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        Debug_Transformer_X_Verbosity_Max 	= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
        Debug_Analyzer_X_Verbosity_Max 		= 1000000000; // 1e9 in long int = max for all executables like parser, transformers, analyzers.
    }

}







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
		if (  Debug_Parser_Verbosity >= static_cast<long>( DebugParser__Category_Initialization_enum ) ) {
			std::cout << "\n--- Found beginning of:    Category   QuestFile \n";
		}
	}
	: 
	//	ws* 
		( 	  	'c_Quest_Statement '		// ws*  
	// 			|    	c_Statement_Explicit  	// ws*  
	// 			|  		c_Statement_Implicit  	// ws* 		
	// 			|		c_DebugStatement"
				)*
		EOF 
	;










ID  :	('a'..'z'|'A'..'Z'|'_') ('a'..'z'|'A'..'Z'|'0'..'9'|'_')*
    ;

INT :	'0'..'9'+
    ;

FLOAT
    :   ('0'..'9')+ '.' ('0'..'9')* EXPONENT?
    |   '.' ('0'..'9')+ EXPONENT?
    |   ('0'..'9')+ EXPONENT
    ;

WS  :   ( ' '
        | '\t'
        | '\r'
        | '\n'
        ) {$channel=HIDDEN;}
    ;

STRING
    :  '"' ( ESC_SEQ | ~('\\'|'"') )* '"'
    ;

CHAR:  '\'' ( ESC_SEQ | ~('\''|'\\') ) '\''
    ;

fragment
EXPONENT : ('e'|'E') ('+'|'-')? ('0'..'9')+ ;

fragment
HEX_DIGIT : ('0'..'9'|'a'..'f'|'A'..'F') ;

fragment
ESC_SEQ
    :   '\\' ('b'|'t'|'n'|'f'|'r'|'\"'|'\''|'\\')
    |   UNICODE_ESC
    |   OCTAL_ESC
    ;

fragment
OCTAL_ESC
    :   '\\' ('0'..'3') ('0'..'7') ('0'..'7')
    |   '\\' ('0'..'7') ('0'..'7')
    |   '\\' ('0'..'7')
    ;

fragment
UNICODE_ESC
    :   '\\' 'u' HEX_DIGIT HEX_DIGIT HEX_DIGIT HEX_DIGIT
    ;
