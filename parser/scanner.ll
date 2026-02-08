%{

#include "scanner.hh"
#include <cstdlib>

#define YY_NO_UNISTD_H

using token = yy::Parser::token;

#undef  YY_DECL
#define YY_DECL int Scanner::yylex( yy::Parser::semantic_type * const lval, yy::Parser::location_type *loc )

/* update location on matching */
#define YY_USER_ACTION loc->step(); loc->columns(yyleng);

%}

%option c++
%option yyclass="Scanner"
%option noyywrap

%%

%{
    yylval = lval;
%}


<<EOF>> return token::END_OF_FILE;
"avance" return token::AVANCE;
"à droite" return token::ADROITE;
"à gauche" return token::AGAUCHE;
"couleur" return token::COULEUR;
"derriere" return token::DERRIERE;
"devant" return token::DEVANT;
"direction" return token::DIRECTION;
"fin" return token::FIN;
"fois" return token::FOIS;
"fonction" return token::FONCTION;
"mur" return token::MUR;
"pas de" return token::PASDE;
"recule" return token::RECULE;
"repete" return token::REPETE;
"saute" return token::SAUTE;
"si" return token::SI;
"sinon" return token::SINON;
"tant que" return token::TANTQUE;
"tourne" return token::TOURNE;
"tortues" return token::TORTUES;
"vide" return token::VIDE;

":" return ':';

--[^\n]* {
    // commentaires
} 

"+" return '+';
"-" return '-';
"*" return '*';
"/" return '/';
"(" return '(';
")" return ')';

#[0-9a-zA-Z]{6} {
    yylval->build<int>(std::stoi(YYText() + 1, nullptr, 16));
    return token::CODERGB;
}

@[1-9][0-9]* {
    yylval->build<int>(std::atoi(YYText() + 1) - 1);
    return token::IDTORTUE;
}

$[1-9][0-9]* {
    yylval->build<int>(std::atoi(YYText() + 1) - 1);
    return token::IDARGUMENT;
}

[0-9]+ {
    yylval->build<int>(std::atoi(YYText()));
    return token::NUMBER;
}

[a-zA-Z0-9]+ {
    yylval->build<std::string>(YYText());
    return token::CHAINE;
}

" " {
    
}

\n+ {
    loc->lines();
    return token::NL;
}


%%
