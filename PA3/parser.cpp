/* Implementation of Recursive-Descent Parser
 * for the Basic Perl-Like Language (BPL)
 * parse.cpp
 * Programming Assignment 2
 * Fall 2025
*/

#include "parserInt.h"


map<string, bool> defVar;
map<string, Token> SymTable;
map<string, Value> TempsResults;

queue <Value> * ValQue;

namespace Parser {
	bool pushed_back = false;
	LexItem	pushed_token;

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
bool Prog(istream& in, int& line)
{
	bool f1;
	LexItem tok = Parser::GetNextToken(in, line);
	//cout << "in Prog" << endl;
	//cout << tok << " " << tok.GetLinenum() <<endl;
	
	if(tok.GetToken() == DONE && tok.GetLinenum() <= 1){
		ParseError(line, "Empty File");
		return true;
	}
	Parser::PushBackToken(tok);
	f1 = StmtList(in, line); 
			
	if(!f1) 
	{
		ParseError(line, "Missing Program.");

		return false;
	}
	else 
	{
		
		cout << endl <<endl;



		cout << "DONE" << endl;	
		return true;
	}	
}//End of Prog

//StmtList ::= Stmt; { Stmt; }
bool StmtList(istream& in, int& line){
	bool status;
		
	LexItem tok;
	
	status = Stmt(in, line);
	while( status )
	{
		tok = Parser::GetNextToken(in, line);
		if(tok == DONE)
		{
			Parser::PushBackToken(tok);
			return true;
		}
		else if(tok == RBRACES)
		{
			Parser::PushBackToken(tok);
			return true;
		}
		
		if(tok != SEMICOL)
		{
			line--;
			ParseError(line, "Missing semicolon at end of Statement");
			return false;
		}
		
		status = Stmt(in, line);
		
	}
			
	tok = Parser::GetNextToken(in, line);
	
	if(tok == ELSE )
	{
		ParseError(line, "Illegal If Statement Else-Clause");
		return false;
	}
	else if(tok == RBRACES)
	{
		Parser::PushBackToken(tok);
		return true;
	}
	
	else if(tok == DONE && !status)
	{
		
		ParseError(line, "Syntactic error in Program Body");
		return false;
	}
	else
	{
		ParseError(line, "Syntactic error in Program Body");
		return false;
	}
	
}//End of StmtList function

//Stmt ::= AssignStme | PrintLnStmt | IfStmt  
bool Stmt(istream& in, int& line){
	bool status=false;
	
	LexItem t = Parser::GetNextToken(in, line);
	
	switch( t.GetToken() ) {
	case IDENT: 
		Parser::PushBackToken(t);
		status = AssignStmt(in, line);
		if(!status)
		{
			ParseError(line, "Incorrect Assignment Statement");
			return status;
		}
		break;
	case PRINTLN:
		
		status = PrintLnStmt(in, line);
		
		if(!status)
		{
			ParseError(line, "Incorrect PrintLn Statement");
			return status;
		}
		break;
	case IF:  
		status = IfStmt(in, line);
		
		if(!status)
		{
			ParseError(line, "Incorrect If-Statement");
			return status;
		}
		break;
	case ELSE:
		Parser::PushBackToken(t);
		return false;
		break;
	
	case DONE:
		return true;
	default:
		Parser::PushBackToken(t);
		return true;
	}
	return status;
}//End of Stmt function


//PrintLnStmt:= PRINTLN (ExpreList) 
bool PrintLnStmt(istream& in, int& line) {
	ValQue = new queue<Value>();
	LexItem t;
		
	t = Parser::GetNextToken(in, line);
	if( t != LPAREN ) {
		
		ParseError(line, "Missing Left Parenthesis of PrintLn Statement");
		return false;
	}
	
	bool ex = ExprList(in, line);
	
	if( !ex ) {
		ParseError(line, "Missing expression list after PrintLn");
		return false;
	}
	
	t = Parser::GetNextToken(in, line);
	if(t != RPAREN ) {
		
		ParseError(line, "Missing Right Parenthesis of PrintLn Statement");
		return false;
	}
	while (!ValQue->empty()) {
		cout << ValQue->front();
		ValQue->pop();
	}
	cout << endl;

	return true;
}//End of PrintlnStmt

//IfStmt:= IF (Expr) '{' StmtList '}' [ Else '{' StmtList '}' ] 
bool IfStmt(istream& in, int& line) {
	bool ex = false, status ; 
	LexItem t;
	
	t = Parser::GetNextToken(in, line);
	if( t != LPAREN ) {
		
		ParseError(line, "Missing Left Parenthesis of If condition");
		return false;
	}

	Value retVal = Value();
	ex = Expr(in, line, retVal);

	if( !ex ) {
		ParseError(line, "Missing if statement Logic Expression");
		return false;
	}

	bool cond;

	if (retVal.IsBool()) cond = retVal.GetBool();

	else if (retVal.IsString() && retVal.GetString() == "true") cond = true;
	else  if (retVal.IsString() && retVal.GetString() == "false") cond = false;
	else if (retVal.IsString()) cond = !retVal.GetString().empty();
	else if (retVal.IsNum()) cond = retVal.GetNum() != 0;

	else {
		ParseError(line, "If condition must be a boolean expression");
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
		Parser::PushBackToken(t);
		ParseError(line, "Missing left brace for If Statement Clause");
		return false;
	}

	if (cond) {
		status = StmtList(in, line);
		if(!status)
		{
			ParseError(line, "Missing Statement for If Statement Clause");
			return false;
		}
		t = Parser::GetNextToken(in, line);

	}
	else {
		int brace = 1;
		while (brace > 0) {
			t = Parser::GetNextToken(in, line);
			if (t == LBRACES) brace++;
			else if (t == RBRACES) brace--;
			else if (t == DONE) {
				ParseError(line, "Missing right brace for If Statement Clause");
				return false;
			}
		}
	}
	t = Parser::GetNextToken(in, line);

	if (t == ELSE) {

		t = Parser::GetNextToken(in, line);
		if (t != LBRACES) {
			Parser::PushBackToken(t);
			ParseError(line, "Missing left brace for Else-Clause");
			return false;
		}

		if (!cond) {
			status = StmtList(in, line);
			if (!status) {
				ParseError(line, "Missing Statement for Else-Clause");
				return false;
			}

			t = Parser::GetNextToken(in, line);
			if (t != RBRACES) {
				line--;
				Parser::PushBackToken(t);
				ParseError(line, "Missing right brace for Else-Clause");
				return false;
			}
		}
		else {
			int brace = 1;
			while (brace > 0) {
				t = Parser::GetNextToken(in, line);
				if (t == LBRACES) brace++;
				else if (t == RBRACES) brace--;
				else if (t == DONE) {
					ParseError(line, "Unclosed { in Else-Clause");
					return false;
				}
			}
		}
	}
	else {
		Parser::PushBackToken(t);
	}
	return true;
}//End of IfStmt function

//Var ::= IDENT
bool Var(istream& in, int& line, LexItem & idtok)
{
	string identstr;
	
	idtok = Parser::GetNextToken(in, line);
	
	if (idtok == IDENT ){
		identstr = idtok.GetLexeme();
		
		if (!(defVar.find(identstr)->second))
		{
			defVar[identstr] = true;
			TempsResults[identstr] = Value();
			SymTable[identstr] = idtok.GetToken();
		}
		return true;
	}
	else if(idtok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		
		return false;
	}
	
	return false;
}//End of Var

//AssignStmt:= Var AssignOp Expr
bool AssignStmt(istream& in, int& line) {
	bool varstatus = false, status = false;
	LexItem t;
	
	varstatus = Var( in, line, t);
	string ident = t.GetLexeme();
	if (varstatus){
		t = Parser::GetNextToken(in, line);
		Value retVal = Value();
		if (t == ASSOP || t == CADDA || t == CSUBA || t == CCATA){
			status = Expr(in, line, retVal);
			
			if(!status) {
				ParseError(line, "Missing Expression in Assignment Statement");
				return status;
			}

			if (retVal.IsErr()) {
				ParseError(line, "Illegal Assignment of a boolean value to a variable.");
				return false;
			}
			if (t == ASSOP && retVal.IsBool()) {
				ParseError(line, "Illegal Assignment of a boolean value to a variable.");
				return false;
			}
			if (t == ASSOP && !retVal.IsBool()) TempsResults[ident] = retVal;
			if (t == CADDA) TempsResults[ident] =  TempsResults[ident] +  retVal;
			if (t == CSUBA) TempsResults[ident] = TempsResults[ident] - retVal;
			if (t == CCATA) TempsResults[ident] = TempsResults[ident].Catenate(retVal);

		}
		else if(t.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << t.GetLexeme() << ")" << endl;
			return false;
		}
		else {
			ParseError(line, "Missing Assignment Operator");
			return false;
		}
	}
	else {
		ParseError(line, "Missing Left-Hand Side Variable in Assignment statement");
		return false;
	}
	return status;	
}//End of AssignStmt

//ExprList:= Expr {,Expr}
bool ExprList(istream& in, int& line) {
	bool status = false;

	Value retVal = Value();
	status = Expr(in, line, retVal);
	if(!status){
		ParseError(line, "Missing Expression");
		return false;
	}
	ValQue->push(retVal);
	
	LexItem tok = Parser::GetNextToken(in, line);
	
	if (tok == COMMA) {
		
		status = ExprList(in, line);

	}
	else if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	else{
		Parser::PushBackToken(tok);
		return true;
	}
	return status;
}//End of ExprList

//Expr ::= OrExpr ::= AndExpr { || AndExpr }
bool Expr(istream& in, int& line, Value & retVal) {
	Value val2;
	LexItem tok;
	bool t1 = AndExpr(in, line, retVal);
		
	if( !t1 ) {
		return false;
	}
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	while ( tok == OR  ) 
	{
		t1 = AndExpr(in, line, val2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after OR operator");
			return false;
		}

		retVal = retVal || val2;

		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of OrExpr or Expr

//	AndExpr ::= RelExpr  [ && RelExpr ]
bool AndExpr(istream& in, int& line, Value & retVal) {
	Value val2;
	LexItem tok;
	bool t1 = RelExpr(in, line, retVal);
		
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
		t1 = RelExpr(in, line, val2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after AND operator");
			return false;
		}

		retVal = retVal && val2;
		
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of AndExpr

//RelExpr ::= AddExpr  [ ( @le | @gt | @eq | < | >= | == ) AddExpr ]
bool RelExpr(istream& in, int& line, Value & retVal) {
	Value val2;
	LexItem tok;
	bool t1 = AddExpr(in, line, retVal);
		
	if( !t1 ) {
		return false;
	}
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	if ( tok == NGTE || tok == NLT || tok == NEQ || tok == SLTE || tok == SGT || tok == SEQ ) 
	{
		t1 = AddExpr(in, line, val2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after a relational operator");
			return false;
		}

		if (tok == NGTE) retVal = retVal >= val2;
		if (tok == NLT) retVal = retVal < val2;
		if (tok == NEQ) retVal = retVal == val2;
		if (tok == SLTE) retVal = retVal.SLE(val2);
		if (tok == SGT) retVal = retVal.SGT(val2);
		if (tok == SEQ) retVal = retVal.SEQ(val2);

		if (retVal.IsErr()) {
			ParseError(line, "Illegal Relational operation.");
			return false;
		}

		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	
	Parser::PushBackToken(tok);
	return true;
}//End of RelExpr

//AddExpr :: MultExpr { ( + | - | .) MultExpr }
bool AddExpr(istream& in, int& line, Value & retVal) {
	Value val2;
	bool t1 = MultExpr(in, line, retVal);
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
	while ( tok == PLUS || tok == MINUS || tok == CAT) 
	{
		t1 = MultExpr(in, line, val2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after operator");
			return false;
		}
		if (tok == PLUS) retVal = retVal + val2;
		else if (tok == MINUS) retVal = retVal - val2;
		else if (tok == CAT) retVal = retVal.Catenate(val2);

		if (retVal.IsErr()) {
			ParseError(line, "Illegal opernad type for the operation.");
			return false;
		}

		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of AddExpr

//MultExpr ::= ExponExpr { ( * | / | .x.) ExponExpr }
bool MultExpr(istream& in, int& line, Value & retVal) {
	Value val2;
	bool t1 = UnaryExpr(in, line, retVal);
	LexItem tok;

	if( !t1 ) {
		return false;
	}

	tok	= Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
	}
	while ( tok == MULT || tok == DIV  || tok == SREPEAT || tok == REM)
	{
		t1 = UnaryExpr(in, line, val2);

		if( !t1 ) {
			ParseError(line, "Missing operand after operator");
			return false;
		}
		if (tok == MULT)
			retVal = retVal * val2;
		else if (tok == DIV)
			retVal = retVal / val2;
		else if (tok == REM)
			retVal = retVal % val2;
		else if (tok == SREPEAT) {
			retVal = retVal.Repeat(val2);
			if (retVal.IsErr()) {
				ParseError(line, "Illegal operand type for the string repetition operation.");
				return false;
			}
		}

		if (retVal.IsErr()) {
			ParseError(line, "Illegal opernad type for the operation.");
			return false;
		}


		tok	= Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}

	}
	Parser::PushBackToken(tok);
	return true;
}//End of MultExpr

//UnaryExpr ::= [( - | + | ! )] ExponExpr 
bool UnaryExpr(istream& in, int& line, Value & retVal)
{
	LexItem t = Parser::GetNextToken(in, line);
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
		
	status = ExponExpr(in, line, sign, retVal);


	if (sign == 2) retVal = !retVal;
	else if (abs(sign) == 1 && retVal.IsNum())retVal = Value(static_cast<double>(sign)) * retVal;
	else if (abs(sign) == 1 && !retVal.IsNum()) {
		ParseError(line, "Illegal Operand Type for Sign Operator");
		status = false;
	};
	if(!status)
	{
		ParseError(line, "Missing operand for an operator");
		return false;
	}

	return status;
}//End of UnaryExpr

//ExponExpr ::= PrimaryExpr { ** PrimaryExpr }
//enforcing right associativity using right recursiveness
bool ExponExpr(istream& in, int& line, int sign, Value & retVal)
{
	bool status;
		
	status = PrimaryExpr(in, line, sign, retVal);
	if( !status ) {
		return false;
	}
	
	LexItem tok = Parser::GetNextToken(in, line);
	if (tok == EXPONENT)
	{
		Value val2;
		status = ExponExpr(in, line, sign, val2);


		if( !status ) {
			ParseError(line, "Missing exponent operand after exponentiation");
			return false;
		}
		tok	= Parser::GetNextToken(in, line);

		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}
		retVal = retVal.Expon(val2);
		if (retVal.IsErr()) {
			ParseError(line, "Illegal exponentiation operation.");
			return false;
		}
	}
	else if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
	}
	Parser::PushBackToken(tok);
	return true;
}//End of ExponExpr


//PrimaryExpr ::= IDENT | ICONST | FCONST | SCONST | (Expr)
bool PrimaryExpr(istream& in, int& line, int sign, Value & retVal) {
	
	LexItem tok = Parser::GetNextToken(in, line);
	
	if( tok == IDENT ) {
		string lexeme = tok.GetLexeme();
		if (!(defVar.find(lexeme)->second))
		{
			ParseError(line, "Using Undefined Variable: "+ lexeme);
			for (const auto& p : TempsResults) {
				cout << p.first << " : " << p.second << endl;
			}
			Parser::PushBackToken(tok);
			return false;	
		}
		retVal = TempsResults[lexeme];
		if (retVal.IsErr()) {
			ParseError(line, "Runtime error: Variable contains an invalid value");
			return false;
		}
		return true;
	}
	else if( tok == ICONST ) {
		double val = stod(tok.GetLexeme());
		retVal = Value(val);
		if (retVal.IsErr()) {
			ParseError(line, "Runtime error: Variable contains an invalid value");
			return false;
		}
		return true;
	}
	else if( tok == SCONST ) {
		retVal = Value(tok.GetLexeme());
		if (retVal.IsErr()) {
			ParseError(line, "Runtime error: Variable contains an invalid value");
			return false;
		}
		return true;
	}
	else if( tok == FCONST ) {
		double val = stod(tok.GetLexeme());
		retVal = Value(val);
		if (retVal.IsErr()) {
			ParseError(line, "Runtime error: Variable contains an invalid value");
			return false;
		}
		return true;
	}
	else if( tok == LPAREN ) {
		bool ex = Expr(in, line, retVal);
		if( !ex ) {
			ParseError(line, "Missing expression after Left Parenthesis");
			return false;
		}
		if( Parser::GetNextToken(in, line) == RPAREN )
			return ex;
		else 
		{
			Parser::PushBackToken(tok);
			ParseError(line, "Missing right Parenthesis after expression");
			return false;
		}
	}
	else if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	
	return false;
}



