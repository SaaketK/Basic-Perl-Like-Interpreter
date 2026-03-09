#include "parserInt.h"
#include "lex.h"
#include "val.h"


map<string, bool> defVar;
map<string, Value> SymTable;
map<string, Value> TempsResults;
queue <Value> * ValQue = new queue<Value>();
int lvl = 0; // Execution level

namespace Parser {
    bool pushed_back = false;
    LexItem    pushed_token;

    static LexItem GetNextToken(istream& in, int& line) {
       if( pushed_back ) {
          pushed_back = false;
          return pushed_token;
       }
       return getNextToken(in, line);
    }

    static void PushBackToken(LexItem & t) {
       if( pushed_back ) {
          abort();
       }
       pushed_back = true;
       pushed_token = t;
    }
}

static int error_count = 0;

int ErrCount()
{
    return error_count;
}

void ParseError(int line, string msg)
{
    ++error_count;
    cout << error_count << ". Line " << line << ": " << msg << endl;
}

//Program is: Prog ::= StmtList
bool Prog(istream& in, int& line){
    bool f1;
    LexItem tok = Parser::GetNextToken(in, line);

    if(tok.GetToken() == DONE && tok.GetLinenum() <= 1){
       ParseError(line, "Empty File");
       return true;
    }
    Parser::PushBackToken(tok);
    f1 = StmtList(in, line);

    if(!f1)
    {
       return false;
    }
    else
    {
       tok = Parser::GetNextToken(in, line);
       if (tok.GetToken() != DONE) {
           ParseError(line, "Unexpected tokens after end of program structure");
           return false;
       }
       cout << endl << endl;
       cout << "DONE" << endl;
       return true;
    }
}

// StmtList ::= { Stmt }
bool StmtList(istream& in, int& line){
    LexItem tok;

    while(true)
    {
       tok = Parser::GetNextToken(in, line);

       if(tok.GetToken() == DONE || tok.GetToken() == RBRACES) {
          Parser::PushBackToken(tok);
          return true;
       }

       if(tok.GetToken() == SEMICOL) {
          continue;
       }

       Parser::PushBackToken(tok);

       if(!Stmt(in, line))
       {
          return false;
       }
    }
}

//Stmt ::= AssignStmt; | PrintLnStmt; | IfStmt;
bool Stmt(istream& in, int& line){
    bool status = false;

    LexItem t = Parser::GetNextToken(in, line);

    switch( t.GetToken() ) {
    case IDENT:
       Parser::PushBackToken(t);
       status = AssignStmt(in, line);

       if(!status)
       {
          return status;
       }
       t = Parser::GetNextToken(in, line);
       if (t != SEMICOL) {
           ParseError(line, "Missing semicolon at end of Assignment Statement");
           return false;
       }
       break;

    case PRINTLN:
       status = PrintLnStmt(in, line);

       if(!status)
       {
          return status;
       }
       t = Parser::GetNextToken(in, line);
       if (t != SEMICOL) {
           ParseError(line, "Missing semicolon at end of PrintLn Statement");
           return false;
       }

       if (lvl == 0 && ValQue != nullptr) {
          while (!ValQue->empty()) {
             cout << ValQue->front();
             ValQue->pop();
          }
          cout << endl;
       }

       break;

    case IF:
       Parser::PushBackToken(t);
       status = IfStmt(in, line);

       if(!status)
       {
          return status;
       }
       t = Parser::GetNextToken(in, line);
       if (t != SEMICOL) {
          if (t == RBRACES) {
             Parser::PushBackToken(t);
             return true;
          }
           ParseError(line, "Missing semicolon at end of If Statement");
           return false;
       }
       break;

    case ELSE:
       Parser::PushBackToken(t);
       return false;

    case DONE:
    case RBRACES:
    default:
       Parser::PushBackToken(t);
       return false;
    }
    return status;
}

//PrintLnStmt:= PRINTLN (ExpreList)
bool PrintLnStmt(istream& in, int& line) {
    LexItem t = Parser::GetNextToken(in, line);
    if( t != LPAREN ) {
       ParseError(line, "Missing Left Parenthesis of PrintLn Statement");
       return false;
    }

    bool ex = ExprList(in, line); // Fills ValQue during execution

    if( !ex ) {
       ParseError(line, "Missing expression list after PrintLn");
       return false;
    }

    t = Parser::GetNextToken(in, line);
    if(t != RPAREN) {
       ParseError(line, "Missing Right Parenthesis of PrintLn Statement");
       return false;
    }
    return true;
}

//IfStmt:= IF (Expr) '{' StmtList '}' [ Else '{' StmtList '}' ]
bool IfStmt(istream& in, int& line) {
    bool ex = false, status;
    LexItem t = Parser::GetNextToken(in, line); // Consumes IF

    t = Parser::GetNextToken(in, line);
    if( t != LPAREN ) {
       ParseError(line, "Missing Left Parenthesis of If condition");
       return false;
    }
     Value condVal;
    ex = Expr(in, line,  condVal);
    if( !ex ) {
       ParseError(line, "Missing if statement Logic Expression");
       return false;
    }

    t = Parser::GetNextToken(in, line);
    if(t != RPAREN ) {
       ParseError(line, "Missing Right Parenthesis of If condition");
       return false;
    }

    t = Parser::GetNextToken(in, line);
    if(t != LBRACES)
    {
       ParseError(line, "Missing left brace for If Statement Clause");
       return false;
    }

    bool condition_true = false;
    if (lvl == 0) {
        if (condVal.IsErr()) return false;

        if (condVal.IsBool()) {
            condition_true = condVal.GetBool();
        } else if (condVal.IsNum()){
            condition_true = (condVal.GetNum() != 0);
        } else if (condVal.IsString()){
            condition_true = (!condVal.GetString().empty());
        }
    }

    if (!condition_true) {
        lvl++;
    }
    status = StmtList(in, line);
    if (!condition_true) {
        lvl--;
    }

    if(!status)
    {
       return false;
    }

    t = Parser::GetNextToken(in, line);
    if(t != RBRACES)
    {
       ParseError(line, "Missing right brace for If Statement Clause");
       return false;
    }

    t = Parser::GetNextToken(in, line);

    if( t == ELSE ) {
       t = Parser::GetNextToken(in, line);
       if(t != LBRACES)
       {
          ParseError(line, "Missing left brace for Else-Clause");
          return false;
       }

       if (condition_true) {
           lvl++;
       }
       status = StmtList(in, line);
       if (condition_true) {
           lvl--;
       }

       if( !status)
       {
          return false;
       }
       t = Parser::GetNextToken(in, line);
       if( t != RBRACES)
       {
          line--;
          Parser::PushBackToken(t);
          ParseError(line, "Missing right brace for an Else-Clause");
          return false;
       }

    }
    else
    {
       Parser::PushBackToken(t);
       return true;
    }
    return true;
}

//Var ::= IDENT
bool Var(istream& in, int& line)
{
    string identstr;

    LexItem tok = Parser::GetNextToken(in, line);

    if (tok == IDENT ){
       identstr = tok.GetLexeme();

       if (defVar.find(identstr) == defVar.end())
       {
          defVar[identstr] = false;
       }
       return true;
    }
    else if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       return false;
    }

    Parser::PushBackToken(tok);
    return false;
}

//AssignStmt:= Var AssignOp Expr
bool AssignStmt(istream& in, int& line) {
    bool varstatus = false, status = false;
    LexItem t;

    LexItem idTok = Parser::GetNextToken(in, line);
    Parser::PushBackToken(idTok);

    varstatus = Var( in, line);

    if (varstatus){
       string identstr = idTok.GetLexeme();
       t = Parser::GetNextToken(in, line);
       Token op = t.GetToken();

       if (t == ASSOP || t == CADDA || t == CSUBA || t == CCATA){
          Value retVal;

          status = Expr(in, line,  retVal);

          if(!status) {
             ParseError(line, "Missing Expression in Assignment Statement");
             return status;
          }

          if (lvl == 0) {
            if (retVal.IsErr()) return false;

            if (retVal.IsBool()) {
                ParseError(line, "Illegal Assignment of a boolean value to a variable.");
                return false;
            }

            if (op == ASSOP) {
                SymTable[identstr] = retVal;
                defVar[identstr] = true;
            } else {
                if (SymTable.find(identstr) == SymTable.end() || !defVar[identstr]){
                    ParseError(line, "Undefined Variable for combined assignment");
                    return false;
                }
                Value currVal = SymTable[identstr];

                if (op == CADDA) retVal = currVal + retVal;
                else if (op == CSUBA) retVal = currVal - retVal;
                else if (op == CCATA) retVal = currVal.Catenate(retVal);

                if (retVal.IsErr()){
                    ParseError(line, "Run-Time Error-Illegal Mixed Type Operands");
                    return false;
                }
                SymTable[identstr] = retVal;
            }
          }

       }
       else if(t.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << t.GetLexeme() << ")" << endl;
          return false;
       }
       else {
          Parser::PushBackToken(t);
          ParseError(line, "Missing Assignment Operator");
          return false;
       }
    }
    else {
       ParseError(line, "Missing Left-Hand Side Variable in Assignment statement");
       return false;
    }
    return status;
}

//ExprList:= Expr {,Expr}
bool ExprList(istream& in, int& line) {
    bool status = false;
    Value retVal;

    status = Expr(in, line,  retVal);
    if(!status){
       ParseError(line, "Missing Expression");
       return false;
    }

    if (lvl == 0 && !retVal.IsErr()) {
       ValQue->push(retVal);
    }

    LexItem tok = Parser::GetNextToken(in, line);
    while (tok == COMMA) {

       status = Expr(in, line, retVal);
       if(!status) {
           ParseError(line, "Missing Expression after comma");
           return false;
       }

       if (lvl == 0 && !retVal.IsErr()){
          ValQue->push(retVal);
       }

       tok = Parser::GetNextToken(in, line);
    }

    if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       cout << "(" << tok.GetLexeme() << ")" << endl;
       return false;
    }

    Parser::PushBackToken(tok);
    return true;

}

//Expr ::= OrExpr ::= AndExpr { || AndExpr }
bool Expr(istream& in, int& line,  Value & retVal) {
    Value lhs, rhs;
    LexItem tok;
    bool t1 = AndExpr(in, line,  lhs);

    if( !t1 ) {
       return false;
    }

    tok = Parser::GetNextToken(in, line);
    if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       cout << "(" << tok.GetLexeme() << ")" << endl;
       return false;
    }
    while ( tok == OR  ) {
       t1 = AndExpr(in, line,  rhs);
       if( !t1 )
       {
          ParseError(line, "Missing operand after OR operator");
          return false;
       }

       if (lvl == 0) {
           lhs = lhs || rhs;
           if (lhs.IsErr()) {
               ParseError(line, "Illegal OR operation");
               return false;
           }
       }

       tok = Parser::GetNextToken(in, line);
       if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
       }
    }
    Parser::PushBackToken(tok);
    retVal = lhs;
    return true;
}

//  AndExpr ::= RelExpr  [ && RelExpr ]
bool AndExpr(istream& in, int& line,  Value & retVal) {
    Value lhs, rhs;
    LexItem tok;
    bool t1 = RelExpr(in, line,  lhs);

    if( !t1 ) {
       return false;
    }

    tok = Parser::GetNextToken(in, line);
    if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       cout << "(" << tok.GetLexeme() << ")" << endl;
       return false;
    }
    while ( tok == AND  )
    {
       t1 = RelExpr(in, line,  rhs);
       if( !t1 )
       {
          ParseError(line, "Missing operand after AND operator");
          return false;
       }

       if (lvl == 0) {
           lhs = lhs && rhs;
           if (lhs.IsErr()) {
               ParseError(line, "Illegal AND operation");
               return false;
           }
       }

       tok = Parser::GetNextToken(in, line);
       if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
       }
    }
    Parser::PushBackToken(tok);
    retVal = lhs;
    return true;
}

//RelExpr ::= AddExpr  [ ( @le | @gt | @eq | < | >= | == ) AddExpr ]
bool RelExpr(istream& in, int& line,  Value & retVal) {
    Value lhs, rhs;
    LexItem tok;
    bool t1 = AddExpr(in, line,  lhs);

    if( !t1 ) {
       return false;
    }

    tok = Parser::GetNextToken(in, line);
    if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       cout << "(" << tok.GetLexeme() << ")" << endl;
       return false;
    }

    if ( tok == NLT || tok == NGTE || tok == NEQ || tok == SLTE || tok == SGT || tok == SEQ ) {

       Token relOp = tok.GetToken();

       t1 = AddExpr(in, line,  rhs);
       if( !t1 )
       {
          ParseError(line, "Missing operand after a relational operator");
          return false;
       }
       if (lvl == 0){
          switch (relOp){
             case NLT:
                lhs = lhs.operator<(rhs);
                break;
             case NGTE:
                lhs = lhs.operator>=(rhs);
                break;
             case NEQ:
                lhs = lhs.operator==(rhs);
                break;
             case SLTE:
                lhs = lhs.SLE(rhs);
                break;
             case SGT:
                lhs = lhs.SGT(rhs);
                break;
             case SEQ:
                lhs = lhs.SEQ(rhs);
                break;
             default:
                break;
          }
           if (lhs.IsErr()) {
               ParseError(line, "Illegal Relational operation.");
               return false;
           }
       }
       else {
           retVal = Value(true);
       }

       tok = Parser::GetNextToken(in, line);
       if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
       }
    }
    else {
        retVal = lhs;
    }
    retVal = lhs;
    Parser::PushBackToken(tok);
    return true;
}

//AddExpr :: MultExpr { ( + | - | .) MultExpr }
bool AddExpr(istream& in, int& line,  Value & retVal) {
    Value lhs, rhs;
    bool t1 = MultExpr(in, line,  lhs);

    if( !t1 ) {
       return false;
    }

    LexItem tok = Parser::GetNextToken(in, line);
    if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       cout << "(" << tok.GetLexeme() << ")" << endl;
       return false;
    }
    while ( tok == PLUS || tok == MINUS || tok == CAT)
    {
       t1 = MultExpr(in, line,  rhs);
       if( !t1 )
       {
          ParseError(line, "Missing operand after operator");
          return false;
       }

       if (lvl == 0) {
           if (tok == PLUS) lhs = lhs + rhs;
           else if (tok == MINUS) lhs = lhs - rhs;
           else if (tok == CAT) lhs = lhs.Catenate(rhs);

           if (lhs.IsErr()) {
               ParseError(line, "Illegal operand type for the operation.");
               return false;
           }
       }

       tok = Parser::GetNextToken(in, line);
       if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
       }
    }
    Parser::PushBackToken(tok);
    retVal = lhs;
    return true;
}

//MultExpr ::= UnaryExpr { ( * | / | .x. ) UnaryExpr }
bool MultExpr(istream& in, int& line,  Value & retVal) {
    Value lhs, rhs;
    bool t1 = UnaryExpr(in, line, lhs);
    LexItem tok;

    if( !t1 ) {
       return false;
    }

    tok = Parser::GetNextToken(in, line);
    if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
    }
    while ( tok == MULT || tok == DIV  || tok == SREPEAT || tok == REM)
    {
       t1 = UnaryExpr(in, line, rhs);

       if( !t1 ) {
          ParseError(line, "Missing operand after operator");
          return false;
       }

       if (lvl == 0) {
           if (tok == MULT) lhs = lhs * rhs;
           else if (tok == DIV) {
               if (rhs.IsNum() && rhs.GetNum() == 0) {
                   ParseError(line, "Run-Time Error-Illegal Division by Zero");
                   return false;
               }
               lhs = lhs / rhs;
           }
           else if (tok == REM) {
               lhs = lhs % rhs;
           }
           else if (tok == SREPEAT) {
               lhs = lhs.Repeat(rhs);
           }

           if (lhs.IsErr()) {
              if (tok == REM) ParseError(line, "Illegal operand type for the operation.");
               if (tok == DIV) ParseError(line, "Illegal operand type or value for the division operation.");
               else if (tok == SREPEAT) ParseError(line, "Illegal operand type for the string repetition operation.");
               else ParseError(line, "Illegal operand type for the operation.");
               return false;
           }
       }

       tok = Parser::GetNextToken(in, line);
       if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
       }
    }
    Parser::PushBackToken(tok);
    retVal = lhs;
    return true;
}

//UnaryExpr ::= [( - | + | ! )] ExponExpr
bool UnaryExpr(istream& in, int& line,  Value & retVal)
{
    LexItem t = Parser::GetNextToken(in, line);
    Value rhs;
    bool status;
    int sign = 0;

    if(t == MINUS )
    {
       sign = -1;
    }
    else if(t == PLUS)
    {
       sign = 1;
    }
    else if(t == NOT)
    {
       sign = 2;
    }
    else
       Parser::PushBackToken(t);

    status = ExponExpr(in, line, sign,  rhs);
    if(!status)
    {
       ParseError(line, "Missing operand for an operator");
       return false;
    }

    // Execution: Perform Unary operation (if sign != 0)
    if (lvl == 0) {
        if (sign == 1 || sign == -1) {
            if (rhs.IsString() || rhs.IsBool()) {
                ParseError(line, "Illegal Operand Type for Sign Operator");
                retVal = Value();
                return true;
            }
            if (sign == -1) retVal = Value(0.0) - rhs;
            else retVal = rhs;
        } else if (sign == 2) {
            retVal = !rhs;
        }
        else {
            retVal = rhs;
        }
    }

    return status;
}

//ExponExpr ::= PrimaryExpr { ** ExponExpr }
bool ExponExpr(istream& in, int& line, int sign,  Value & retVal){
    Value lhs, rhs;
    bool status;

    status = PrimaryExpr(in, line, sign,  lhs);
    if( !status ) {
       return false;
    }

    LexItem tok = Parser::GetNextToken(in, line);
    if (tok == EXPONENT)
    {
       status = ExponExpr(in, line, 0, rhs);
       if( !status ) {
          ParseError(line, "Missing exponent operand after exponentiation");
          return false;
       }

       if (lvl == 0) {
           // Semantic Check: Illegal Exponentiation
           lhs = lhs.Expon(rhs);
           if (lhs.IsErr()) {
               ParseError(line, "Illegal exponentiation operation.");
               return false;
           }
       }

       tok = Parser::GetNextToken(in, line);
       if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
       }
    }
    else if(tok.GetToken() == ERR){
          ParseError(line, "Unrecognized Input Pattern");
          cout << "(" << tok.GetLexeme() << ")" << endl;
          return false;
    }
    Parser::PushBackToken(tok);
    retVal = lhs;
    return true;
}


//PrimaryExpr ::= IDENT | ICONST | FCONST | SCONST | (Expr)
bool PrimaryExpr(istream& in, int& line, int sign,  Value & retVal) {

    LexItem tok = Parser::GetNextToken(in, line);

    if( tok == IDENT ) {

       string lexeme = tok.GetLexeme();

       if (defVar.find(lexeme) == defVar.end() || !defVar.find(lexeme)->second)
       {
          ParseError(line, "Using Undefined Variable: "+ lexeme);
          return false;
       }
       // Execution: Retrieve value
       if (lvl == 0) {
           // Assuming SymTable holds the variable value
           retVal = SymTable[lexeme];
       }
    }
    else if( tok == ICONST ) {
       // Execution: Set Value directly from Lexeme
       if (lvl == 0) {
           retVal = Value(stod(tok.GetLexeme()));
       }
    }
    else if( tok == SCONST ) {
       // Execution: Set Value directly from Lexeme
       if (lvl == 0) {
           retVal = Value(tok.GetLexeme());
       }
    }
    else if( tok == FCONST ) {
       if (lvl == 0) {
           retVal = Value(stod(tok.GetLexeme()));
       }
    }
    else if( tok == LPAREN ) {
       bool ex = Expr(in, line,  retVal);
       if( !ex ) {
          ParseError(line, "Missing expression after Left Parenthesis");
          return false;
       }
       LexItem t2 = Parser::GetNextToken(in, line);
       if( t2 == RPAREN ) {
          return ex;
       }
       else
       {
          Parser::PushBackToken(t2);
          ParseError(line, "Missing right Parenthesis after expression");
          return false;
       }
    }
    else if(tok.GetToken() == ERR){
       ParseError(line, "Unrecognized Input Pattern");
       cout << "(" << tok.GetLexeme() << ")" << endl;
       return false;
    }
    else {
        Parser::PushBackToken(tok);
        return false;
    }
    return true;
}