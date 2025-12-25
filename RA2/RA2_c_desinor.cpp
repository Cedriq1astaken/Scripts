#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

//Variables
string fileName;


int numberOfLines = 0;
int numberOfNoneBlankLines = 0;
int numberOfWords = 0;
int numberOfNames = 0;
int numberOfNumericConstants = 0;


bool is_numeric(string word) {
	bool decimal = false;
	for (int i = 0; i < word.length(); i++) {
		if (!isdigit(word[i]) && word[i] != '.'){
			return false;
		}
		if (word[i] == '.') {
			if (decimal || i == word.length() - 1 || i == 0)  return false;
			decimal = true;
		}
	}
	return true;
}

bool is_name(string word) {
	char ch;
	bool special = false;

  //  if(count == 32 && fileName == "infile6") cout <<"|" <<  word << "|" <<endl;
	for (int i = 0; i < word.length(); i++) {
		ch = word[i];
		if (i == 0) {
			if (!isalpha(ch) || ch == '.' || ch == '&' || ch == '_'){
				return false;
            }
		}
		else {
			if (ch == '.' || ch == '&' || ch == '_') {
				if (special) return false;
				special = true;
			}
			else if (isdigit(ch) || isalpha(ch) || ch == '\r'){
				special = false;
			}
			else {
				return false;
			}
		}
	}


	return true;
}

void word_count(string line) {
	char ch;
	string word;

	for (int i = 0; i < line.length(); i++) {
		ch = line[i];
		if (ch == ' ' || i == line.length() - 1) {
			if (i == line.length() - 1 && ch != ' ') word += ch;
			if (word.size() > 0) {
				numberOfNumericConstants += is_numeric(word);
				numberOfNames += is_name(word);

				if (word != "\r") numberOfWords++;
			}
			word = "";
		}
		else word += ch;
	}
}



int main() {
    ifstream file;

	string line;
    string word;

    cout << "Enter the file name to read from:\n";
    cin >> fileName;
    file.open(fileName);
    if (!file)
        cout << "\nCANNOT OPEN THE FILE: " << fileName << endl;
    else if(file.peek() == EOF){
        cout << "File is empty.\n";
    }
    else{
        while (getline(file, line)) {
	        numberOfLines++;
        	if(!line.empty()) {
        		numberOfNoneBlankLines++;
        	}
        	word_count(line);
        }

    	// Print statements


    	cout << "Total Number of Lines: " << numberOfLines << endl;
    	cout << "Number of non-blank lines: " << numberOfNoneBlankLines << endl;
    	cout << "Number of words: " << numberOfWords << endl;
    	cout << "Number of Numeric Constants: " << numberOfNumericConstants << endl;
    	cout << "Number of names: " << numberOfNames << endl;
	}

	file.close();
	return 0;
}

