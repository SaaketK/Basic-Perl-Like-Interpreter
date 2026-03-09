# Basic Perl Like Language Interpreter

Lexical analyzer, recursive descent parser, and interpreter for a Basic Perl Like (BPL) Language

Syntax definitions for a BPL Language in EBNF notation:


Prog ::= StmtList <br>
StmtList ::= Stmt; { Stmt; } <br>
Stmt ::= IfStmt | AssignStmt | PrintLnStmt <br>
PrintLnStmt ::= PRINTLN (ExprList)
IfStmt ::= IF (Expr) ‘{‘ StmtList ‘}’ [ ELSE ‘{‘ StmtList ‘}’ ] <br>
Var ::= IDENT <br>
ExprList ::= Expr { , Expr } <br>
AssignStmt ::= Var AssigOp Expr <br>
Expr ::= OrExpr <br>
AssigOp ::= ( = | += | -= | .= ) <br>
OrExpr ::= AndExpr { || AndExpr } <br>
AndExpr ::= RelExpr { && RelExpr } <br>
RelExpr ::= AddExpr [ ( @le | @gt | @eq | < | >= | == ) AddExpr ] <br>
AddExpr :: MultExpr { ( + | - | . ) MultExpr } <br>
MultExpr ::= UnaryExpr { ( * | / | % | .x. ) UnaryExpr } <br>
UnaryExpr ::= [( - | + | ! )] ExponExpr <br>
ExponExpr ::= PrimaryExpr { ** PrimaryExpr } <br>
PrimaryExpr ::= IDENT | ICONST | FCONST | SCONST | (Expr) <br>
