# PROJET TURTL

## Langage et Instructions

Turtl est un langage qui permet de deplacer des tortues dans un jardin.

L'indexation commence à 1.

### Instruction simples

- `avance [<n> fois]` : Les tortues vont avancer n fois de une case vers l'avant, ou une seule fois si ce n'est pas precisé.

- `recule [<n> fois]` : Les tortues vont reculer n fois de une case, ou une seule fois si ce n'est pas précisé.

- `saute [<n> fois]` : Les tortues vont avancer n fois de deux case vers l'avant, ou une seule fois si ce n'est pas precisé.

Remarque : le mot fois est completement optionnel pour ces trois instructions.

- `tourne <à droite | à gauche> [n fois]` : Tourne les tortues de 90 degrés dans le sens précisé n fois, ou une seule fois si ce n'est pas précisé.

- `couleur #<codergb>` : Change la couleur des tortues en la couleur spécifié au format héxadécimal.

Une instruction ci dessus suivie de @n indiquera que l'instruction ne s'applique que à la tortue n au lieu de toutes les tortues.

- `tortues <n>` : Force le nombre de tortues sur le jardin à n. Est executé en précompilation.

### Boucles et structures de contrôle

- `[pas de] <mur | vide> <devant | derriere | à droite | à gauche> [@n]` : Conditions renvoyant vrai (ou faux si pas de) s'il y a un mur/vide dans la direction indiquée pour toutes les tortues ou juste la tortue n si spécifié.

- `si <condition> : <sousprogramme> [sinon <sousprogramme>] fin si` : Si la condition est vraie, le premier sous programme est executé pour toutes les tortues même si la condition est ciblée. Sinon c'est le deuxième sous programme qui est executé s'il existe.

- `tant que <condition> : <sousprogramme> fin tant que` : Tant que la condition est vraie, le sous programme est executé en boucle pour toutes les tortues même si la condition est ciblée.

- `repete <n> fois : <sousprogramme> fin repete` : Execute le sous programme n fois pour toutes les tortues.

### Fonctions

- `fonction <nomfonction> : <sousprogramme> fin fonction` : Créée une fonction. On pourra utiliser `$n` dans le corps de la fonction pour faire référence au n-ième argument passé à l'appel de la fonction. Les arguments sont tous de type numérique (donc pas de condition, de code couleur, de condition ou d'instruction). Sera executé en précompilation.

- `<nomfonction> [<n1>] [<n2>] [...]` : Appelle la fonction avec autant d'arguments que souhaité. Provoquera une erreur s'il n'y a pas suffisement d'arguments passés en parametre.

## Execution et exemples

### Compilation du projet

Dans un terminal entrez les instructions suivantes :

```
mkdir build
cd build
qmake6 ../projet.pro
make
```

Vous aurez besoin des packages suivants :

```
flex
libfl-dev
bison
qt6-qmake
qt6-base-dev
```

### Exection du projet

```
./tortue jardin.txt < programme.turtl
```
- `jardin.txt` : (optionnel) Permet de spécifier un jardin. Si ce n'est pas spécifié, un jardin contant une seule tortue sera utilisé par défaut.

- `< programme.turtl` : (optionnel) Fournit un programme à executer. Si ce n'est pas spécifié, le mode interpréteur console sera utilisé.

### Exemples de jardins et programmes

#### Jardin :

```
____________________
__T___________*_____
___*________________
____________________
_____________*______
_______#########____
____*_______________
_________T__________
__*_________________
____________________
______T______*______
_*__________________
____________________
______*_____________
____________________
```
- `_` : Espace innocuppé

- `T` : Tortue

- `*` : Case "Vide", représente un trou. 

- `#` : Mur

#### Programme :

```
tortues 2
recule @1
couleur #780296 @1
tourne à droite
repete 2*2+2 fois :
    tourne à droite
    avance
    tourne à gauche
    avance
fin repete

toto 6

fonction toto :
    si pas de mur devant :
        avance $1 fois
    fin si
    tourne à droite
fin fonction

saute
```

## Implementation

Le programme Turtl est parsé avec Bison/Flex (fichers [parser.yy](./parser/parser.yy) et [scanner.ll](./parser/scanner.ll)) afin de creer l'arborescence d'[instructions](./instructions/) qui sera executée par le [driver](./parser/driver.hh).

### Arborescence de classes

```
condition

expression -----+---- constante
                |
                +---- expressionUnaire
                |
                +---- expressionBinaire
                |
                +---- argumentIndex

instruction ----+---- instructionRepetable ----+---- instructionDeplacer
                |                              |
                |                              +---- instructionTourner
                |
                +---- instructionCouleur
                |
                +---- instructionFonction
                |
                +---- instructionRepeter
                |
                +---- instructionSi
                |
                +---- instructionTantQue

programme
```

### Description des classes

- `condition` : Represente une condition qui sera évaluée par la méthode `eval` renvoyant un booléen.

- `expression` : Represente une expression arithmetique qui sera évaluée par la méthode `calculer`.

- `argumentIndex` : Represente une argument passé en parametre dans le corps d'une fonction qui sera évalué à l'aide d'une liste d'argument passée en parametre à la méthode `calculer` lors de l'execution d'une `instructionFonction`.

- `instruction` et ses sous classes : Representent les differnetes instructions du langage qui sont executées par la methode `executer`.

- `programme` : Represente un sous programme sous forme de liste d'instruction.