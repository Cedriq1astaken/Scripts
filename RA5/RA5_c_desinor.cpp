#include <fstream>
#include <iostream>
#include <map>


using namespace std;

int group(string word) {
	int count = 0;
	for (char c : word) {
		char lower = tolower(c);
		if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u') count++;
	}
	if (count == 1) return 1;
	if (count == 2) return 2;
	if (count == 3) return 3;
	return 0;
}



int main(int argc, char* argv[]) {
	ifstream file;
	string filename;
	string word;
	char c;

	bool allFlag = false;
	bool oneFlag = false;
	bool twoFlag = false;
	bool threeFlag = false;
	int lineCount = 0;

	map<string, int> vow1;
	map<string, int> vow2;
	map<string, int> vow3;
	map<string, int> all;

	int vow1Count = 0;
	int vow2Count = 0;
	int vow3Count = 0;
	int novCount = 0;

	for (int i = 1; i < argc; i++) {
		string arg = argv[i];
		if (arg == "-all") allFlag = true;
		else if (arg == "-vow1") oneFlag = true;
		else if (arg == "-vow2") twoFlag = true;
		else if (arg == "-vow3") threeFlag = true;
		else if (arg[0] == '-') {
			cout << "UNRECOGNIZED FLAG\n";
			return 0;
		}
		else filename = arg;
	}

	if (filename.empty()) {
		cout << "NO SPECIFIED INPUT FILE NAME.\n";
		return 0;
	}
	file.open(filename);
	if (!file.is_open()) {
		cout << "CANNOT OPEN THE FILE " << filename << endl;
		return 0;
	}
	if (file.peek() == EOF) {
		cout << "File is empty." << endl;
		return 0;
	}

	while ((c = file.get()) != EOF) {
		if (c == '\n' || c == ' ' || c == '\t' || c == '\r') {
			if (word != "") {
				switch (group(word)) {
					case 0: all[word]++; novCount++; break;
					case 1: all[word]++; vow1[word]++; vow1Count++; break;
					case 2: all[word]++; vow2[word]++; vow2Count++; break;
					default: all[word]++; vow3[word]++;	vow3Count++; break;
				}
			}
			if (c == '\n') lineCount++;
			word = "";
		}
		else {
			word += c;
		}
	}

	cout << "Total Number of Lines: " << lineCount << endl;
	cout << "Number of Words: " << (novCount+vow1Count+vow2Count+vow3Count) << endl;
	cout << "Number of Words with One Vowel: " << vow1Count << endl;
	cout << "Number of Words with Two Vowels: " << vow2Count << endl;
	cout << "Number of Words with Three or More Vowels: " << vow3Count << endl;


	for(int i = 1; i <= 3; i++){
		if(i == 1 && (oneFlag || allFlag) && vow1Count > 0 ) {
			cout << endl;
			cout << "List of Words with One Vowel and their number of occurrences:\n";
			for (const auto& pair : vow1) {
				cout << pair.first << ": " << pair.second << endl;
			}
		}
		else if(i == 2 && (twoFlag || allFlag) && vow2Count > 0 ) {
			cout << endl;
			cout << "List of Words with Two Vowels and their number of occurrences:\n";
			for (const auto& pair : vow2) {
				cout << pair.first << ": " << pair.second << endl;
			}
		}
		else if(i == 3 && (threeFlag || allFlag) && vow3Count > 0 ) {
			cout << endl;

			cout << "List of Words with Three or More Vowels and their number of occurrences:\n";
			for (const auto& pair : vow3) {
				cout << pair.first << ": " << pair.second << endl;
			}
		}
	}

	return 0;
}
