
grammar Evolvix_Language_Definition_ANTLR ;


options
{
    language = Cpp;
}

@parser::includes
{

#include <iostream>

#include "Evolvix_Language_Definition_ANTLRLexer.hpp"

#define IdentifierLength_DEFINED 10000
#define ANTLR_text_size_minimum_DEFINED 0  // bytecount of actual string + null-byte  as given by  identifier.text->size

#include "Evolvix_Protobuf_Full.pb.h"
#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Output.hpp"

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = EIR::Protobuf;

}


@lexer::header {
// E-lexer file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012

}

@parser::header {
// E-parser file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012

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
        int Set_Quest(EPB::Quest* quest);
}

@members {

    int Evolvix_Language_Definition_ANTLRParser::Set_Quest(EPB::Quest* quest){
        if ( quest == NULL ){
            return -1;
        }else{
            this->myQuest = quest;
            Quest_Input  = new EIR::Interface_Input (myQuest);
            Quest_Output = new EIR::Interface_Output(myQuest);
            
                Quest_Input->Add_TimeSeries(
                            "0",        // Part_ID
                            
                            "5",        // Time_Start
                            
                            "50",       // EndTime
                            
                            "",         // LowerLimit_Value
                            
                            "",         // UpperLimit_Value
                            
                            "",         // Accuracy
                            
                            "",         // AcurracyTolerance
                            
                            "",         // AcurracyTolerance_2
                            
                            "10",       // ReportingTime_Interval
                            
                            "",         // Crossing_Times
                            
                            "",         // Crossing_values
                            
                            "");        // File_Name;
                
            return 0;
        }
    }
}

/* //EXAMPLES of how to return numeric values
eval returns [double value]
    :    exp=additionExp {$value = $exp.value;}
    ;

additionExp returns [double value]
    :    m1=multiplyExp       {$value =  $m1.value;} 
         ( '+' m2=multiplyExp {$value += $m2.value;} 
         |'-' m2=multiplyExp {$value -= $m2.value;}
         )* 
    ;

multiplyExp returns [double value]
    :    a1=atomExp       {$value =  $a1.value;}
         ( '*' a2=atomExp {$value *= $a2.value;} 
         | '/' a2=atomExp {$value /= $a2.value;}
         )* 
    ;

atomExp returns [double value]
    :    n=NUMBER                {$value = Double.parseDouble($n.text);}
    |    '(' exp=additionExp ')' {$value = $exp.value;}
    ;
*/
program 
    : parseEStory ;

parseEStory returns []
	scope 
	{
	/** name is visible to any rule called by method directly or indirectly.
       	*  There is also a stack of these names, one slot for each nested
       	*  invocation of method.  If you have a method nested within another
       	*  method then you have name strings on the stack.  Referencing
       	*  $method.name access the topmost always.  I have no way at the moment
       	*  to access earlier elements on the stack.
       	*/
      	std::string name; 
    	}
	@init
	{		
		std::cout << "Model initialization is complete. \n";
	}
	:
	COMMENT* 'Story' ID '{'(verb_block|COMMENT)*'}' {$parseEStory::name = $ID.text; std::cout << "This is the story name: " << $ID.text << std::endl;}
	;

verb_block
	scope 
	{
      	std::string name; 
    	}
	:
	VERB '{'(entity_block|block|COMMENT)*'}'  {$verb_block::name = $VERB.text;  std::cout <<  "Entered: " << $VERB.text << std::endl;}
	;

entity_block
	scope 
	{
      	std::string name; 
    	}
	:
	NOUN ID '{'(verb_block|COMMENT)*'}'	{$entity_block::name = $ID.text;  std::cout << $NOUN.text << ": " << $ID.text << std::endl;}
	;


block
	:
	statement
	|('{'
	(block
	)?
	'}')
	;

statement
	:
	tuple		//{std::cout << "The tuple that was returned was: " << $tuple.text << std::endl;}
	|equation	//{std::cout << "The result of the equation: " << $equation.text << std::endl;}
	;
	
tuple returns[std::string value]
	:
	(tupleID=ID(':'?) tupleVal=list)	//{$value = std::string($tupleID.text) + std::string(":") + std::string($tupleVal.text); std::cout << $tupleID.text << ": " << $tupleVal.text << std::endl;}
	|(listID=ID '=' listVal=num_list)	//{$value = std::string($listID.text)  + std::string("=") + std::string($listVal.text) ; std::cout << $listID.text  << ": " << $listVal.text << std::endl;}
	;

equation returns[std::string value]
	:
	ID'='val=eval	//{std::cout << $val.value << std::endl;}
	;

eval returns [double value]
    :    exp=additionExp 	//{$value = $exp.value;}
    ;

additionExp returns [double value]
    	:
    	m1=      multiplyExp	//{$value =  $m1.value;} 
        ( '+' m2=multiplyExp 	//{$value += $m2.value;} 
        |'-'  m3=multiplyExp 	//{$value -= $m3.value;}
        )* 
	;

multiplyExp returns [double value]
    	:
    	     a1=atomExp       	//{$value =  $a1.value;}
        ('*' a2=atomExp 	//{$value *= $a2.value;} 
        |'/' a3=atomExp 	//{$value /= $a3.value;}
         )* 
    ;

atomExp returns [double value]
    :    n=NUMBER                //{std::stringstream convert($n.text);convert >> value;}
    |    '(' exp=additionExp ')' //{$value = $exp.value;}
    ;

list returns[std::string value]
	:
	myList=(element(','element)*)	//{$value = $myList.text; std::cout << "This could get a little funky due to recursion, but here's the list...: " << $myList.text  << std::endl;}
	;

num_list returns[std::string value]
	:
	myList=(NUMBER(','NUMBER)+)	//{$value = $myList.text; std::cout << "This could get a little funky due to recursion, but here's the num_list...: " << $myList.text  << std::endl;}
	;

list_block returns[std::string value]
	:
	myList=('{'list'}')	//{$value = $myList.text; std::cout << "This could get a little funky due to recursion, but here's the list_block...: " << $myList.text  << std::endl;}
	;
	
num_list_block returns[std::string value]
	:
	myList=('{'num_list'}'	)//{$value = $myList.text; std::cout << "This could get a little funky due to recursion, but here's the num_list_block...: " << $myList.text  << std::endl;}
	;
	
element returns[std::string value]
	:
	id=ID		//{$value = $id.text; std::cout << "ID: " << $id.text  << std::endl;}
	|num=NUMBER	//{$value = $num.text; std::cout << "NUMBER: " << $num.text  << std::endl;}
	;
		
NOUN
	:
	'Story'
	|'story'
	|'Model'
	|'model'
	|'Action'
	|'action'
	|'Part'
	|'part'
	|'Query'
	|'query'
	;
	
VERB
	:
	'Has'
	|'has'
	|'Is'
	|'is'
	|'Does'
	|'does'
	;


fragment UCA	:	
	('A'..'Z')
;
	
fragment LCA	:	
	('a'..'z')
	;

ID	:
	|(UCA|LCA|'_')(UCA|LCA|DIGIT|'_')*
	;

NUMBER	:
	DIGIT+('.'DIGIT+)?
	;

fragment DIGIT	:	
	('0'..'9')
;

WS  :   (' '|'\t'|'\n'|'\r')+ {$channel=HIDDEN;}
    ;

COMMENT :
	'//' ~('\n'|'\r')* '\n' {$channel=HIDDEN;}
    |   '/*' ( options {greedy=false;} : . )* '*/' {$channel=HIDDEN;}
	;
