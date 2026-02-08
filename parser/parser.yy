%skeleton "lalr1.cc"
%require "3.0"

%defines
%define api.parser.class { Parser }
%define api.value.type variant
%define parse.assert

%locations

%code requires{
    #include "expressionBinaire.hh"
    #include "expressionUnaire.hh"
    #include "constante.hh"
    #include "argumentIndex.hh"
    #include "condition.hh"
    #include "programme.hh"
    #include "instruction.hh"
    #include "instructionDeplacer.hh"
    #include "instructionTourner.hh"
    #include "instructionSi.hh"
    #include "instructionTantQue.hh"
    #include "instructionRepeter.hh"
    #include "instructionFonction.hh"
    #include "instructionCouleur.hh"
    
    class Scanner;
    class Driver;
}

%parse-param { Scanner &scanner }
%parse-param { Driver &driver }

%code{
    #include <iostream>
    
    #include "scanner.hh"
    #include "driver.hh"

    #undef  yylex
    #define yylex scanner.yylex
}

%token END_OF_FILE
%token AVANCE
%token ADROITE
%token AGAUCHE
%token COULEUR
%token DERRIERE
%token DESSINER
%token DEVANT
%token DIRECTION
%token FIN
%token FOIS
%token FONCTION
%token MUR
%token PASDE
%token RECULE
%token REPETE
%token SAUTE
%token SI
%token SINON
%token TANTQUE
%token TOURNE
%token TORTUES
%token VIDE

%token ':'
%left '+' '-'
%left '*' '/'
%precedence NEG
%token '('
%token ')'

%token<int> CODERGB
%token<int> IDTORTUE
%token<int> IDARGUMENT
%token<int> NUMBER
%token<std::string> CHAINE
%token NL

%type<ConditionPtr> condition
%type<ConditionPtr> conditionCiblee
%type<InstructionPtr> instruction
%type<InstructionPtr> instructionCiblee
%type<InstructionRepetablePtr> instructionRepetable
%type<ExpressionPtr> operation
%type<ProgrammePtr> sousprogramme
%type<ArgumentListPtr> listearguments
%type<ExpressionPtr> argument

%%

main:
    TORTUES operation NL {
        driver.setNbTortues($2->calculer(driver.getJardin()));
    } main
    | FONCTION CHAINE ':' NL sousprogramme FIN FONCTION NL {
        driver.setFonction($2, $5);
    } main
    | instruction NL {
        driver.ajouterInstruction($1);
    } main
    | END_OF_FILE {
        driver.executer();
        driver.dessiner();
        YYACCEPT;
    }

sousprogramme:
    instruction NL sousprogramme {
        $3->ajouterInstruction($1);
        $$ = $3;
    }
    | %empty {
        $$ = std::make_shared<Programme>();
    }

instruction:
    instructionCiblee {
        $$ = $1;
    }
    | instructionCiblee IDTORTUE {
        $1->setIdTortue($2);
        $$ = $1;
    }
    | CHAINE listearguments {
        $$ = std::make_shared<InstructionFonction>($2, $1, driver.getFonctionManager());
    }
    | SI condition ':' NL sousprogramme SINON ':' NL sousprogramme FIN SI {
        $$ = std::make_shared<InstructionSi>($2, $5, $9);
    }
    | SI condition ':' NL sousprogramme FIN SI {
        $$ = std::make_shared<InstructionSi>($2, $5);
    }
    | TANTQUE condition ':' NL sousprogramme FIN TANTQUE {
        $$ = std::make_shared<InstructionTantQue>($2, $5);
    }
    | REPETE operation FOIS ':' NL sousprogramme FIN REPETE {
        $$ = std::make_shared<InstructionRepeter>($2, $6);
    }

instructionCiblee:
    | instructionRepetable operation FOIS {
        $1->setNbRepetitions($2);
        $$ = $1;
    }
    | instructionRepetable {
        $$ = $1;
    }
    | COULEUR CODERGB {
        $$ = std::make_shared<InstructionCouleur>($2);
    }
    | AVANCE operation {
        $$ = std::make_shared<InstructionDeplacer>(1);
        $$->setNbRepetitions($2);
    }
    | RECULE operation {
        $$ = std::make_shared<InstructionDeplacer>(1);
        $$->setNbRepetitions($2);
    }
    | SAUTE operation {
        $$ = std::make_shared<InstructionDeplacer>(1);
        $$->setNbRepetitions($2);
    }
    

listearguments:
    argument listearguments {
        $2->insert($2->begin(), $1);
        $$ = $2;
    }
    | %empty {
        $$ = std::make_shared<ArgumentList>();
    }

argument:
    operation {$$ = $1;}

instructionRepetable:
    AVANCE {
        $$ = std::make_shared<InstructionDeplacer>(1);
    }
    | RECULE {
        $$ = std::make_shared<InstructionDeplacer>(-1);
    }
    | SAUTE {
        $$ = std::make_shared<InstructionDeplacer>(2);
    }
    | TOURNE ADROITE {
        $$ = std::make_shared<InstructionTourner>(DirectionLaterale::droite);
    }
    | TOURNE AGAUCHE {
        $$ = std::make_shared<InstructionTourner>(DirectionLaterale::gauche);
    }


operation:
    NUMBER {$$ = std::make_shared<Constante>($1);}
    | IDARGUMENT {$$ = std::make_shared<ArgumentIndex>($1);}
    | '(' operation ')' {$$ = $2;}
    | operation '+' operation {$$ = std::make_shared<ExpressionBinaire>($1,$3,OperateurBinaire::plus);}
    | operation '-' operation {$$ = std::make_shared<ExpressionBinaire>($1,$3,OperateurBinaire::moins);}
    | operation '*' operation {$$ = std::make_shared<ExpressionBinaire>($1,$3,OperateurBinaire::multiplie);}
    | operation '/' operation {$$ = std::make_shared<ExpressionBinaire>($1,$3,OperateurBinaire::divise);}
    | '-' operation %prec NEG {$$ = std::make_shared<ExpressionUnaire>($2,OperateurUnaire::neg);}

condition:
    conditionCiblee {
        $$ = $1;
    }
    | conditionCiblee IDTORTUE {
        $1->setIdTortue($2);
        $$ = $1;
    }

conditionCiblee:
    PASDE condition {
        $2->pasde();
        $$ = $2;
    }
    | MUR ADROITE {
        $$ = std::make_shared<Condition>(Objets::mur, Directions::adroite);
    }
    | MUR AGAUCHE {
        $$ = std::make_shared<Condition>(Objets::mur, Directions::agauche);
    }
    | MUR DEVANT {
        $$ = std::make_shared<Condition>(Objets::mur, Directions::devant);
    }
    | MUR DERRIERE {
        $$ = std::make_shared<Condition>(Objets::mur, Directions::derriere);
    }
    | VIDE ADROITE {
        $$ = std::make_shared<Condition>(Objets::vide, Directions::adroite);
    }
    | VIDE AGAUCHE {
        $$ = std::make_shared<Condition>(Objets::vide, Directions::agauche);
    }
    | VIDE DEVANT {
        $$ = std::make_shared<Condition>(Objets::vide, Directions::devant);
    }
    | VIDE DERRIERE {
        $$ = std::make_shared<Condition>(Objets::vide, Directions::derriere);
    }
    
%%

void yy::Parser::error( const location_type &l, const std::string & err_msg) {
    std::cerr << "Erreur : " << l << ", " << err_msg << std::endl;
}
