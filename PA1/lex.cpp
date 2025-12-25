#include "lex.h"
#include <sstream>

bool newlineStart = true;

enum States{
 	START, INID, ININT, INFLOAT, SINGLEQ, DOUBLEQ, EXP, SIGNED, COMMENT, OPERATOR, STOP
};

LexItem operator_reader(istream& in, int linenum) {
    char c = in.get();
    string lexeme(1, c);
    char next = in.peek();

    switch (c) {
        case '+':
            if (next == '=') { in.get(); return {CADDA, "+=", linenum}; }
            return {PLUS, "+", linenum};
        case '-':
            if (next == '=') { in.get(); return {CSUBA, "-=", linenum}; }
            return {MINUS, "-", linenum};
        case '*':
            if (next == '*') { in.get(); return {EXPONENT, "**", linenum}; }
            return {MULT, "*", linenum};
        case '/': return {DIV, "/", linenum};
        case '%': return {REM, "%", linenum};
        case '=':
            if (next == '=') { in.get(); return {NEQ, "==", linenum}; }
            return {ASSOP, "=", linenum};
        case '<':
            return {NLT, "<", linenum};
        case '>':
            if (next == '=') { in.get(); return {NGTE, ">=", linenum}; }
            return {SGT, ">", linenum};
        case '&':
            if (next == '&') { in.get(); return {AND, "&&", linenum}; }
            break;
        case '|':
            if (next == '|') { in.get(); return {OR, "||", linenum}; }
            break;
        case '.':
            if (next == 'x') {
                in.get();
                if (in.peek() == '.') { in.get(); return {SREPEAT, ".x.", linenum}; }
            } else if (next == '=') {
                in.get(); return {CCATA, ".=", linenum};
            }
            return {CAT, ".", linenum};
        case '!': return {NOT, "!", linenum};
        case ',': return {COMMA, ",", linenum};
        case ';': return {SEMICOL, ";", linenum};
        case '(': return {LPAREN, "(", linenum};
        case ')': return {RPAREN, ")", linenum};
        case '{': return {LBRACES, "{", linenum};
        case '}': return {RBRACES, "}", linenum};
        case '@':
            string current = "@";
            current += in.get();
            current += in.peek();
    		string lower = current;
    		for (auto& c : lower) c = tolower(c);
            if (lower == "@eq") {
            	in.get();
	            return {SEQ, current, linenum};
            };
            if (lower == "@le") {
            	in.get();
	            return {SLTE, current, linenum};
            };
            if (lower == "@gt") {
            	in.get();
	            return {SGT, current, linenum};
            }
            break;
    }

    return {ERR, string(1, c), linenum};
}



LexItem getNextToken(istream& in, int& linenum){
	States lexstate = START;
    string lexeme;
    char c = ' ';

    while(c != EOF){

    	if (newlineStart) {
    		linenum++;
    		newlineStart = false;
    	}

    	c = in.peek();
    	switch (lexstate) {
    		case START:
    			if (c == ' ' || c == '\t') {
    				in.get();
    				continue;
    			}
    			if (c == '\n') {
    				in.get();
    				newlineStart = true;
    				continue;
    			}
    			if (c == '#') {
    				in.get();
    				lexstate = COMMENT;
    				continue;
    			}
    			if (isalpha(c) || c == '$') lexstate = INID;
    			else if (isdigit(c)) lexstate = ININT;
    			// else if ()
    			else if (c == '\'') {
    				in.get();
    				lexstate = SINGLEQ;
    			}
    			else if (c == '"') {
    				in.get();
    				lexstate = DOUBLEQ;
    			}
    			else if (c == EOF) {
    				return {DONE, "", linenum};
    			}
    			else if (ispunct(c)) {
    				return operator_reader(in, linenum);
    			}
    			else {
    				in.get();
    				return id_or_kw(lexeme + c, linenum);
    			};
    		break;
    		case INID:
    			if (c != '$' && c != '_' && !isalpha(c) && !isdigit(c)) return id_or_kw(lexeme, linenum);
    		break;
    		case ININT:
    			if (c == '.') lexstate = INFLOAT;
    			else if (!isdigit(c)) return {ICONST, lexeme, linenum};
    		break;
    		case INFLOAT:
    			if (c == 'e' || c == 'E') lexstate = EXP;
    			else if (c == '.') {
    				return {ERR, lexeme + c, linenum};
    			}
    			else if (!isdigit(c) && lexeme.back() != '.') {
    				return {FCONST, lexeme, linenum};
    			}

    			else if (!isdigit(c) && lexeme.back() == '.') {
    				in.putback(lexeme.back());
    				lexeme.pop_back();
    				return {FCONST, lexeme, linenum};
    			};
    		break;
    		case EXP:
    			if (c == '+' || c == '-') lexstate = SIGNED;
    			else if (!isdigit(c)) return {FCONST, lexeme, linenum};
    		break;
    		case SIGNED:
    			if (!isdigit(c)) return {FCONST, lexeme, linenum};
			break;
    		case SINGLEQ:
    			if (c == '\'') {
    				in.get();
    				return {SCONST, lexeme, linenum};
    			}
    			if (c == '\n') {
    				newlineStart = true;
    				return {ERR, "'" +lexeme, linenum};
    			};
    			if ((c != '$' && c != '_' && c != ' ' && c != '=' && !isalpha(c) && !isdigit(c)) && c != '"') return id_or_kw(lexeme, linenum);

    		break;
    		case DOUBLEQ:
    			if (c == '"') {
    				in.get();
    				return {SCONST, lexeme, linenum};
    			}
    			if (c == '\n') {
    				newlineStart = true;
    				return {ERR, '"' + lexeme, linenum};
    			};
    			if (c != '$' && c != '_' && c != ' ' && c != '=' && !isalpha(c) && !isdigit(c) && c != '\'') return id_or_kw(lexeme, linenum);
    		break;
    		case COMMENT:
    			if (c == '\n' || c == '\r' || c == EOF) {
    				return {};
    			}
    			in.get();
    			continue;
    		default:
    			break;
    	}
    	if (c == EOF) return {DONE, lexeme, linenum};
    	if (c == '\n') newlineStart = true;
    	lexeme += in.get();
    }
	return {ERR, lexeme, linenum};
};

LexItem id_or_kw(const string& lexeme, int linenum){
	string lower = lexeme;
	for (auto& c : lower) c = tolower(c);

	if (lower == "println") return {PRINTLN, lexeme, linenum};
	if (lower == "if") return {IF, lexeme, linenum};
	if (lower == "else") return {ELSE, lexeme, linenum};
	if (lower == "+") return {PLUS, lexeme, linenum};
	if (lower == "-") return {MINUS, lexeme, linenum};
	if (lower == "*") return {MULT, lexeme, linenum};
	if (lower == "/") return {DIV, lexeme, linenum};
	if (lower == "%") return {REM, lexeme, linenum};
	if (lower == "**") return {EXPONENT, lexeme, linenum};
	if (lower == "==") return {NEQ, lexeme, linenum};
	if (lower == "@eq") return {SEQ, lexeme, linenum};
	if (lower == "<") return {NLT, lexeme, linenum};
	if (lower == ">=") return {NGTE, lexeme, linenum};
	if (lower == "@le") return {SLTE, lexeme, linenum};
	if (lower == "@gt") return {SGT, lexeme, linenum};
	if (lower == ".") return {CAT, lexeme, linenum};
	if (lower == ".x.") return {SREPEAT, lexeme, linenum};
	if (lower == "&&") return {AND, lexeme, linenum};
	if (lower == "||") return {OR, lexeme, linenum};
	if (lower == "!") return {NOT, lexeme, linenum};
	if (lower == "=") return {ASSOP, lexeme, linenum};
	if (lower == "+=") return {CADDA, lexeme, linenum};
	if (lower == "-=") return {CSUBA, lexeme, linenum};
	if (lower == ".=") return {CCATA, lexeme, linenum};
	if (lower == ",") return {COMMA, lexeme, linenum};
	if (lower == ";") return {SEMICOL, lexeme, linenum};
	if (lower == "(") return {LPAREN, lexeme, linenum};
	if (lower == ")") return {RPAREN, lexeme, linenum};
	if (lower == "{") return {LBRACES, lexeme, linenum};
	if (lower == "}") return {RBRACES, lexeme, linenum};

	if (lexeme[0] == '_')
		return {ERR, lexeme, linenum};
	return {IDENT, lexeme, linenum};
}

ostream& operator<<(ostream& out, const LexItem& tok) {
	switch (tok.GetToken()) {
		case ICONST:
			out << "ICONST: [" << tok.GetLexeme() << "]\n";
			break;
		case FCONST:
			out << "FCONST: [" << tok.GetLexeme() << "]\n";
			break;
		case IDENT:
			out << "IDENT: (" << tok.GetLexeme() << ")\n";
			break;
		case SCONST:
			out << "SCONST: <" << tok.GetLexeme() << ">\n";
			break;
		case ERR:
			out << "ERR: Error-Unrecognized Lexeme {" << tok.GetLexeme() << "} in line "<< tok.GetLinenum() << "\n";
			break;
		case COMMA:
			out << "COMMA: \"" << tok.GetLexeme() << "\"\n";
		break;
		case SEMICOL:
			out << "SEMICOL: \"" << tok.GetLexeme() << "\"\n";
		break;
		case LPAREN:
			out << "LPAREN: \"" << tok.GetLexeme() << "\"\n";
		break;
		case RPAREN:
			out << "RPAREN: \"" << tok.GetLexeme() << "\"\n";
		break;
		case LBRACES:
			out << "LBRACES: \"" << tok.GetLexeme() << "\"\n";
		break;
		case RBRACES:
			out << "RBRACES: \"" << tok.GetLexeme() << "\"\n";
		break;
		case CAT:
			out << "CAT: \"" << tok.GetLexeme() << "\"\n";
			break;
		case PLUS:
			out << "PLUS: \"" << tok.GetLexeme() << "\"\n";
		break;
		case MINUS:
			out << "MINUS: \"" << tok.GetLexeme() << "\"\n";
		break;
		case MULT:
			out << "MULT: \"" << tok.GetLexeme() << "\"\n";
		break;
		case DIV:
			out << "DIV: \"" << tok.GetLexeme() << "\"\n";
		break;
		case REM:
			out << "REM: \"" << tok.GetLexeme() << "\"\n";
		break;
		case EXPONENT:
			out << "EXPONENT: \"" << tok.GetLexeme() << "\"\n";
		break;
		case NEQ:
			out << "NEQ: \"" << tok.GetLexeme() << "\"\n";
		break;
		case SEQ:
			out << "SEQ: \"" << tok.GetLexeme() << "\"\n";
		break;
		case NLT:
			out << "NLT: \"" << tok.GetLexeme() << "\"\n";
		break;
		case NGTE:
			out << "NGTE: \"" << tok.GetLexeme() << "\"\n";
		break;
		case SLTE:
			out << "SLTE: \"" << tok.GetLexeme() << "\"\n";
		break;
		case SGT:
			out << "SGT: \"" << tok.GetLexeme() << "\"\n";
		break;
		case SREPEAT:
			out << "SREPEAT: \"" << tok.GetLexeme() << "\"\n";
		break;
		case AND:
			out << "AND: \"" << tok.GetLexeme() << "\"\n";
		break;
		case OR:
			out << "OR: \"" << tok.GetLexeme() << "\"\n";
		break;
		case NOT:
			out << "NOT: \"" << tok.GetLexeme() << "\"\n";
		break;
		case ASSOP:
			out << "ASSOP: \"" << tok.GetLexeme() << "\"\n";
		break;
		case CADDA:
			out << "CADDA: \"" << tok.GetLexeme() << "\"\n";
		break;
		case CSUBA:
			out << "CSUBA: \"" << tok.GetLexeme() << "\"\n";
		break;
		case CCATA:
			out << "CCATA: \"" << tok.GetLexeme() << "\"\n";
		break;
		case PRINTLN:
			cout << "PRINTLN: \"" << tok.GetLexeme() << "\"\n";
		break;
		case IF:
			cout << "IF: \"" << tok.GetLexeme() << "\"\n";
		break;
		case ELSE:
			cout << "ELSE: \"" << tok.GetLexeme() << "\"\n";
		break;
		default:
			break;
	}
    return out;
};
