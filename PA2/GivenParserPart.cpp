/* Given Part for Building a Parser
 * for the Basic Perl-Like Language (BPL)
 * GivenParserPart.cpp
 * Programming Assignment 2
 * Fall 2025
*/

#include "parser.h"

map<string, bool> defVar;
map<string, Token> SymTable;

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
}

static int error_count = 0;
static LexItem look_ahead;
static LexItem look_back;
static int last_valid_line = 0;

int ErrCount()
{
    return error_count;
}


void ParseError(int line, string msg)
{
	++error_count;
	cout << error_count << ". Line " << line << ": " << msg << endl;
}

bool match(istream& in, int& line, Token tok) {
	if (look_ahead.GetToken() == tok) {
		look_back = look_ahead;
		last_valid_line = look_ahead.GetLinenum();
		look_ahead = Parser::GetNextToken(in, line);
		return true;
	}
	return false;
}

bool Prog(istream& in, int& line){
	look_ahead = Parser::GetNextToken(in, line);
	bool result = StmtList(in, line);

	if (result) {
		if (!defVar.empty()) {
			cout << "Declared Variables:" << endl;
			bool first = true;
			for (auto it = defVar.begin(); it != defVar.end(); ++it) {
				if (!first) cout << ", ";
				cout << it->first;
				first = false;
			}
			cout << endl;
		}
		cout << endl << "DONE" << endl;
	} else if (error_count > 1) {
		ParseError(last_valid_line , "Syntactic error in Program Body");
	}

	return result;
}

bool StmtList(istream& in, int& line){
	if (!Stmt(in, line)) return false;
	if (!match(in, line, SEMICOL)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_back.GetLinenum()), "Missing semicolon at end of Statement");
		return false;
	}
	while (true) {
		if (look_ahead.GetToken() == DONE || look_ahead.GetToken() == RBRACES) {
			break;
		}
		if (!Stmt(in, line)) {
			return false;
		}
		if (!match(in, line, SEMICOL)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()) - 1, "Missing semicolon at end of Statement");
			last_valid_line = (look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum() - 1;
			return false;
		}
	}

	return true;
}

bool Stmt(istream& in, int& line){
	Token t = look_ahead.GetToken();
	if (t == IF) return IfStmt(in, line);
	if (t == IDENT) return AssignStmt(in, line);
	if (t == PRINTLN) return PrintLnStmt(in, line);
	return false;
}

bool PrintLnStmt(istream& in, int& line){
	if (!match(in, line, PRINTLN)) return false;

	if (!match(in, line, LPAREN)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Left Parenthesis of PrintLn Statement");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect PrintLn Statement");
		return false;
	}

	if (!ExprList(in, line)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect PrintLn Statement");
		return false;
	}

	if (!match(in, line, RPAREN)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Right Parenthesis of PrintLn Statement");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect PrintLn Statement");
		return false;
	}

	return true;
}

bool IfStmt(istream& in, int& line){
	if (!match(in, line, IF)) return false;


	if (!match(in, line, LPAREN)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Left Parenthesis of If condition");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
		return false;
	}

	if (!Expr(in, line)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
		return false;
	}

	if (!match(in, line, RPAREN)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Right Parenthesis of If condition");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
		return false;
	}

	if (!match(in, line, LBRACES)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing left brace for If Statement Clause");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
		return false;
	}

	if (!StmtList(in, line)) {
		if (look_ahead.GetToken() == ELSE) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Illegal If Statement Else-Clause");
		} else {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Statement for If Statement Clause");
		}
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Statement for If Statement Clause");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
		return false;
	}

	if (!match(in, line, RBRACES)) {
		if (look_ahead.GetToken() == ELSE) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Illegal If Statement Else-Clause");
		} else {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing right brace for If Statement Clause");
		}
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
		return false;
	}

	if (match(in, line, ELSE)) {
		if (!match(in, line, LBRACES)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing left brace for Else Statement Clause");
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
			return false;
		}

		if (!StmtList(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_back.GetLinenum()), "Missing Statement for Else-Clause");
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_back.GetLinenum()), "Incorrect If-Statement");
			return false;
		}

		if (!match(in, line, RBRACES)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing right brace for an Else-Clause");
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
			line = ((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum());
			return false;
		}
	}
	else {
		if (match(in, line, SEMICOL) && match(in, line, ELSE)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect If-Statement");
			return false;
		}
	}

	return true;
}

bool Var(istream& in, int& line){
	if (look_ahead.GetToken() == IDENT) {
		string varName = look_ahead.GetLexeme();
		defVar[varName] = true;
		match(in, line, IDENT);
		return true;
	}
	return false;
}

bool ExprList(istream& in, int& line){
	if (!Expr(in, line)) return false;

	while (match(in, line, COMMA)) {
		if (!Expr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing expression after comma");
			return false;
		}
	}
	return true;
}

bool AssignStmt(istream& in, int& line){

	if (!Var(in, line)) return false;

	if (!AssigOp(in, line)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Assignment Operator");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect Assignment Statement");
		return false;
	}

	if (!Expr(in, line)) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing Expression in Assignment Statement");
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Incorrect Assignment Statement");
		return false;
	}



	return true;
}

bool Expr(istream& in, int& line){
	bool result = OrExpr(in, line);
	if (!result) 	ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand for an operator");
	return  result;
}

bool AssigOp(istream& in, int& line){
	return (match(in, line, ASSOP) || match(in, line, CADDA) ||
	        match(in, line, CSUBA) || match(in, line, CCATA));
}

bool OrExpr(istream& in, int& line){

	if (!AndExpr(in, line)) {
		return false;
	}

	while (match(in, line, OR)) {
		if (!AndExpr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand after operator");
			return false;
		}
	}
	return true;
}

bool AndExpr(istream& in, int& line){
	if (!RelExpr(in, line)) {
		return false;
	}

	while (match(in, line, AND)) {
		if (!RelExpr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand after operator");
			return false;
		}
	}
	return true;
}

bool RelExpr(istream& in, int& line) {
	if (!AddExpr(in, line)) {
		return false;
	}

	if (match(in, line, SLTE) || match(in, line, SGT) || match(in, line, SEQ) ||
	    match(in, line, NGTE) || match(in, line, NLT) || match(in, line, NEQ)) {
		if (!AddExpr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand after operator");
			return false;
		}


	}
	return true;
}

bool AddExpr(istream& in, int& line){
	if (!MultExpr(in, line)) {
		return false;
	}

	while (match(in, line, PLUS) || match(in, line, MINUS) || match(in, line, CAT)) {
		if (!MultExpr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand after operator");
			return false;
		}
	}
	return true;
}

bool MultExpr(istream& in, int& line){
	if (!UnaryExpr(in, line)) {
		return false;
	}

	while (match(in, line, MULT) || match(in, line, DIV) ||
	       match(in, line, REM) || match(in, line, SREPEAT)) {
		if (!UnaryExpr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand after operator");
			return false;
		}
	}
	return true;
}

bool UnaryExpr(istream& in, int& line){
	int sign = 0;
	bool hasUnary = false;

	if (match(in, line, PLUS)) {
		sign = 1;
		hasUnary = true;
	}
	else if (match(in, line, MINUS)) {
		sign = -1;
		hasUnary = true;
	}
	else if (match(in, line, NOT)) {
		sign = 2;
		hasUnary = true;
	}

	bool result = ExponExpr(in, line, sign);

	if (hasUnary && !result) {
		ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing operand for unary operator");
		return false;
	}

	return result;
}

bool ExponExpr(istream& in, int& line, int sign){
	if (!PrimaryExpr(in, line, sign)) return false;

	while (match(in, line, EXPONENT)) {
		if (!PrimaryExpr(in, line, sign)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing exponent operand after exponentiation");
			return false;
		}
	}
	return true;
}

bool PrimaryExpr(istream& in, int& line, int sign){
	if (look_ahead.GetToken() == IDENT) {
		string varName = look_ahead.GetLexeme();

		if (defVar.find(varName) == defVar.end()) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Using Undefined Variable: " + varName);
			return false;
		}

		match(in, line, IDENT);
		return true;
	}

	if (match(in, line, ICONST)) return true;
	if (match(in, line, FCONST)) return true;
	if (match(in, line, SCONST)) return true;

	if (match(in, line, LPAREN)) {
		if (!Expr(in, line)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing expression after Left Parenthesis");

			return false;
		}
		if (!match(in, line, RPAREN)) {
			ParseError(((look_ahead.GetToken() == DONE )? last_valid_line : look_ahead.GetLinenum()), "Missing right Parenthesis after expression");
			return false;
		}
		return true;
	}

	return false;
}
