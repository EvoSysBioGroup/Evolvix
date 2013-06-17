
grammar Evolvix_Language_Definition_ANTLR ;


options
{
    language = Cpp;
}

@parser::includes
{

#include "Evolvix_Language_Definition_ANTLRLexer.hpp"
#include "Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.hpp"

#define IdentifierLength_DEFINED 10000
#define ANTLR_text_size_minimum_DEFINED 0  // bytecount of actual string + null-byte  as given by  identifier.text->size


}

/*
@lexer::namespace{ User }
@parser::namespace{ User }
*/

@lexer::header {
// E-lexer file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012

}

@parser::header {
// E-parser file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012

#include <iostream>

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
      	std::string name; 
    	}
	@init
	{		
		std::cout << "Model initialization is complete. \n";
	}
	:
	WS? 'Story' (WS|(WS?':'WS?)) sid=WORD {$parseEStory::name=$sid.text;} WS? BLOCK_BEGIN WS? {std::cout << std::string("Story ID: ") << $sid.text << std::endl;}
	
    (
    	mid=model       {std::cout << std::string("Model ID: ") << $mid.text << std::endl;}
	|cmd=query      {std::cout << std::string("Query: ") << $cmd.text << std::endl ;}
	|COMMENT
    )+
	
    WS? BLOCK_END WS?
	;
	
model returns [std::string value]
	scope 
	{
      	std::string name; 
    	}
	:
	('M'|'m')'odel' WS? id=WORD {$model::name=$id.text;$value = $id.text;} WS? BLOCK_BEGIN WS?
	(action
	|part)+
	WS? BLOCK_END
	;
        
action returns []
	:
	('A'|'a')'ction' (WS|':') id=WORD WS? block     {std::cout << std::string("Action: ") << $id.text  << std::endl ;}
	;
part returns []
	:
	('P'|'p')'art' WS id=WORD WS? block             {std::cout << std::string("Part: ") << $id.text << std::endl ;}
	;

query returns []
	:
	('Q'|'q')'uery' WS? block
	;
    
block returns[]
	:
	BLOCK_BEGIN WS?
	((block
	|exp=num_expr)WS?)?	{std::cout << std::string("Num Expr: ") << $exp.text << std::endl ;}
	BLOCK_END
	;
expr returns[]
	:
	tuple
	|multiplication (WS? '+' WS? multiplication)*
	;
	
num_expr returns [std::string value]
 	:
 	numtuple=num_tuple	{std::cout << std::string("Num Tuple: ") << $numtuple.text << std::endl ;}
 	|num_multiplication (WS? '+' WS? num_multiplication)*
 	;

num_tuple returns[std::string pair]
	:
	label=WORD WS? (COLON|'=' WS?)? value=num_list {$pair = std::string($label.text) + ":" + std::string($value.text);}
	;

tuple returns[]
	:
	WORD WS? (COLON WS?)?
	(list
	|block)
	;

list returns[]
	:
	atom (WS ',' WS atom)
	;
	
num_list returns[]
	:
	NUMBER (WS ',' WS NUMBER)
	;
	
multiplication returns[]
	:
	atom (('*'|'/') atom)*
	;
	
num_multiplication returns[]
	:
	WORD (('*'|'/') WORD)*
	;
	
atom returns[]
	:
	(word=WORD	{std::cout << std::string("Atomic Word: ") << $word.text << std::endl ;}
	|num=NUMBER)	{std::cout << std::string("Atomic Number: ") << $num.text << std::endl ;}
	;

BLOCK_BEGIN
	:	
	('{')
	;

BLOCK_END
	:	
	('}')
	;

DIGIT	:	
	('0'..'9')
;

TAB	:
	('\t')
	;
	
SPACE	:
	(' ')
	;
	
COLON	:
	':'
	;
	
SEMIC	:
	';'
	;
	
UCA	:	
	('A'..'Z')
;
	
LCA	:	
	('a'..'z')
	;
	
WORD	:	
	(UCA|LCA|'_')(UCA|LCA|DIGIT|'_')*
	;

NUMBER	:
	DIGIT+('.'DIGIT+)
	;

HexLiteral : '0' ('x'|'X') HexDigit+ ;
fragment HexDigit : ('0'..'9'|'a'..'f'|'A'..'F') ;

NEWLINE	:
	'\r' ? '\n'
	;
    
WS	:
	(SPACE
	|TAB
	|NEWLINE
	|'\u000C')+
	{$channel=HIDDEN;}
	;

COMMENT :
	'//' ~('\n'|'\r')* NEWLINE {$channel=HIDDEN;}
    |   '/*' ( options {greedy=false;} : . )* '*/' {$channel=HIDDEN;}
	;

    


    
    
    
