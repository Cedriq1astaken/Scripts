#include "lex.h"
#include <string>
#include <vector>
#include <iostream>
#include <map>
#include <fstream>
#include <algorithm>
#include <cmath>

using namespace std;


int main(int argc, char* argv[]) {
	bool vflag = false;
	bool numflag = false;
	bool strflag = false;
	bool idsflag = false;
    int linenum = 0;

	vector<double> numbers = vector<double>();
	vector<string> strings = vector<string>();
	vector<string> idents = vector<string>();

    vector<LexItem> lexemes = vector<LexItem>();
	string filename;
	ifstream file;
    LexItem lex;



	for (int i = 1; i < argc; i++) {
		string arg = argv[i];

		if (arg == "-v") vflag = true;
		else if (arg == "-num") numflag = true;
		else if (arg == "-str") strflag = true;
		else if (arg == "-ids") idsflag = true;
		else if (filename.empty()) filename = arg;
		else if (arg[0] == '-') {
			cout << "UNRECOGNIZED FLAG {" << arg << "}\n";
			return 0;
		}
		else if (!filename.empty()){
			cout << "ONLY ONE FILE NAME IS ALLOWED.\n";
			return 0;
		}
        else{
        	cout << "UNRECOGNIZED FLAG {" << arg << "}" << endl;
            return 0;
        }
	}
	if (filename.empty()) {
		cout << "No specified input file.\n";
		return 0;
	}

    file.open(filename);
    if (!file.is_open()) {
	    cout << "CANNOT OPEN THE FILE " << filename << endl;
	    return 0;
    }

	if (file.peek() == EOF) {
		cout << "Empty file.\n";
		return 0;
	}
    while(file.eof() == false){
     	 lex = getNextToken(file, linenum);
   		 lexemes.push_back(lex);
         if (lex.GetToken() == ERR && lex.GetLinenum() != -1)
         	break;
    	 if (lex.GetToken() == ERR && lex.GetLinenum() == -1)
    	 	lexemes.pop_back();
         if (lex.GetToken() == DONE) break;
    }

	for (const LexItem& lexeme: lexemes){
		if (vflag) cout << lexeme;
		if(lexeme.GetToken() == IDENT && find(idents.begin(), idents.end(), lexeme.GetLexeme()) == idents.end())
			idents.push_back(lexeme.GetLexeme());
		if(lexeme.GetToken() == ICONST && find(numbers.begin(), numbers.end(), stod(lexeme.GetLexeme())) == numbers.end())
			numbers.push_back(stod(lexeme.GetLexeme()));
		if(lexeme.GetToken() == SCONST && find(strings.begin(), strings.end(), lexeme.GetLexeme()) == strings.end())
			strings.push_back(lexeme.GetLexeme());
		if (lexeme.GetToken() == FCONST && find(numbers.begin(), numbers.end(), stod(lexeme.GetLexeme())) == numbers.end()) {
			string f = lexeme.GetLexeme();
			int pos = f.find_first_of("eE");
			if (pos == -1)
				numbers.push_back(stod(f));
			else {
				double base = stod(f.substr(0, pos));
				int exp = stoi(f.substr(pos + 1));

				double n = base * pow(10, exp);
				numbers.push_back(n);
			}
		}

	}
	if (lexemes.back() != DONE) {
		return 0;
	}
	lexemes.pop_back();
	LexItem last = lexemes[lexemes.size() - 1];
	cout << endl;
	cout << "Lines: " <<  last.GetLinenum() << "\n";
	cout << "Total Tokens: " << lexemes.size() << "\n";
	cout << "Identifiers: " << idents.size() << "\n";
	cout << "Numeric Literals: " << numbers.size() << "\n";
	cout << "String Literals: " << strings.size() << "\n";
	if (idsflag) {
		if (idents.size() > 0) cout << "IDENTIFIERS:\n";
		sort(idents.begin(), idents.end());
		for (int i = 0; i < idents.size(); i++) {
			string id = idents.at(i);
			cout << id << ((i < idents.size() - 1) ? ", " : "\n");
		}
	}
    if (numflag) {
    	if (numbers.size() > 0) cout << "NUMERIC LITERALS:\n";
    	sort(numbers.begin(), numbers.end());
    	for (double n: numbers) {
    		cout << n << endl;
    	}
    }
	if (strflag) {
		if (strings.size() > 0) cout << "STRING LITERALS:\n";
		sort(strings.begin(), strings.end());
		for (string string: strings) {
			cout << "<" << string << ">\n";
		}
	}

	return 0;
}


