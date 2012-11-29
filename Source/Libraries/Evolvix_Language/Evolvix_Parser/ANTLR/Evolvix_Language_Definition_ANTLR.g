grammar Evolvix_Language_Definition_ANTLR ;


options 
{
    language = C;
    // output = AST;
    // ASTLabelType = pANTLR3_BASE_TREE;

    // If generating an AST (output=AST; option) or specifying a tree walker then
    // also add the following line
    // ASTLabelType=pANTLR3_BASE_TREE;
    
}

@lexer::header {
// E-lexer file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012

}
@parser::header {
// E-parser file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012


}





prog:   statEE+ ;
                
statEE:   expr NEWLINE {
		printf("hello" );
		}
   /* |   ID '=' expr NEWLINE
        {
        memory.put($ID.text, new Integer($expr.value));
        }
        
        */
        
    |   NEWLINE
    
    
    ;
    
 expr   :	ID ;   
    
    
/*
expr returns [int value]
    :   e=multExpr {  $value = $e.value;}
        (   '+' e=multExpr {  $value += $e.value;}
        |   '-' e=multExpr {  $value -= $e.value;}
        )*
    ;

multExpr returns [int value]
    :   e=atom { $value = $e.value;} 
    ('*' e=atom {$value *= $e.value;})*
    ; 

atom returns [int value]
    :   INT { $value = Integer.parseInt($INT.text);}
    |   ID
          {
           Integer v = (Integer)memory.get($ID.text);
           if ( v!=null ) $value = v.intValue();
           else System.err.println("undefined variable "+$ID.text);
           }
          
    |   '(' e=expr ')'  {$value = $e.value;}
    ;
    
    */

ID  :   ('a'..'z'|'A'..'Z')+ ;
INT :   '0'..'9'+ ;
NEWLINE:'\r'? '\n' ;
WS  :   (' '|'\t')+ {skip();} ;









    
    
