grammar Evolvix;

options {
    language = Cpp;
}


@parser::includes {
    #include <iostream>
    #include "EvolvixLexer.hpp"
    #include "ast.hpp"
}

@parser::namespace {EvolvixANTLR}
@lexer::namespace {EvolvixANTLR}

@lexer::traits {
    class EvolvixLexer;
    class EvolvixParser;

    template<class ImplTraits>
    class Traits : public antlr3::CustomTraitsBase<ImplTraits> {
        public:
            static const bool TOKENS_ACCESSED_FROM_OWNING_RULE = true;
    };

    typedef antlr3::Traits<EvolvixLexer, EvolvixParser, Traits> EvolvixLexerTraits;
    typedef EvolvixLexerTraits EvolvixParserTraits;
}

@parser::traits {
    using namespace Evolvix;
}

quest returns [AST* ast]
@init {QuestNode* node = new QuestNode();}:
    (assignment {node->addChild($assignment.node); })* {
    $ast = new AST(node);
};

assignment returns [AssignmentNode* node]
@init {$node = nullptr;}:
    identifier 'is' expression {
    $node = new AssignmentNode($identifier.node, $expression.node);
};

expression returns [ExpressionNode* node]
@init {$node = nullptr;}:
    STRING_LIT {$node = new StringLiteralNode($text);} |
    INT_LIT {$node = new IntegerLiteralNode($text);};

identifier returns [IdentifierNode* node]
@init {$node = nullptr;}: ID {
    $node = new IdentifierNode($text);
};

ID: ('a'..'z'|'A'..'Z'|'_') ('a'..'z'|'A'..'Z'|'0'..'9'|'_')*;

INT_LIT: ('+'|'-')? ('0'..'9')+;

STRING_LIT: '\'' (~('\\'|'\''))* '\'';

WS: (' ' | '\t' | '\r' | '\n') {$channel=HIDDEN;};

COMMENT:
    '!'('L'|'l') ~('\n'|'\r')* '\r'? '\n' {$channel=HIDDEN;} |
    '!--' ( options {greedy=false;} : . )* '--!' {$channel=HIDDEN;};

