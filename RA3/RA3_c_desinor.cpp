#include <iostream>
#include <string>
#include <fstream>

using namespace std;


int numOfComments = 0;
int numOfCommands = 0;
int numOfPara = 0;
int numOfBold = 0;
int numOfItal = 0;
int numOfUnderline = 0;

char specialChar[] = {'%', '\\', '&', '{', '}'};
string specialCommands[] = {"bf", "it", "ul"};

void errorDetection(string line){
	char ch;
	bool opened = false;
	bool isCommand = false;

	for (int i = 0; i < line.size(); i++) {
		ch = line[i];

		for (int j = 0; j < 5; j++) {
			bool good = false;
			if (ch != '\\' && ch != '%' && ch == specialChar[j] && i != 0 && line[i - 1] != '\\') {
				if (ch == '{') {
					if (opened) {
						cout << "Error Message: Missing closing brace for a block.\n";
						opened = false;
						break;
					}
					for (int k = 0; k < 3; k++) {
						string sub = line.substr(i - 2, 2);
						if (sub == specialCommands[k]) {
							good = true;
							opened = true;
							break;
						}
					}
				}
				if (ch == '}' && opened && isCommand) {
					good = true;
					opened = false;
					isCommand = false;
				}
				else if (ch == '}' && line[i - 1] != '\\' &&  isCommand) {
					good = false;
					opened = false;
					isCommand = false;

					cout << "Error Message: Missing openning brace for a block.\n";
					break;
				}
				if (!good) cout << "Error Message: Illegal use of a special character in text: " << ch << endl;
				break;
			}
		}
		if (ch == '\\') {
			bool good = false;
			for (int k = 0; k < 3; k++) {
				string sub = line.substr(i + 1, 2);
				if (sub == specialCommands[k]){
					good = true;
					isCommand = true;
					break;
				};
			}
			for (int k = 0; k < 5; k++) {
				if (line[i + 1] == specialChar[k]) {
					good = true;
					break;
				}
			}
			if (!good) {
				cout << "Error Message: Illegal use of '\\' special character in text.\n";
			}
		}
	}
}

void lineProcessor(string line){
  	char ch;

	for(int i = 0; i < line.length(); i++){
    	ch = line[i];

        if(ch == '\\'){
          	if(i == line.length() - 1) cout << "Generic Error message";
            for(int j = 0; j < 5; j++)
              	if(line[i + 1] == specialChar[j]) {i = i + 1; break;};

            for(int j = 0; j < 3; j++){
              	string command = line.substr(i + 1, 2);
              	if(command == specialCommands[j]) {
					int k = i + 3;
                    int start = -1;
                    int end = -1;
					while(k < line.length()){
                        if(line[k] == '{' && start == -1 && end == -1) {
	                        start = k;
                        };
                        if(line[k] == '}' && start != -1) {
	                        end = k;
                        	break;
                        };
						if (line[k] != '}' && line[k] != '{' && start == -1 && end == -1) {

							break;
						}

						k++;
                    }
                    if(start == -1 || end == -1){}
              		else {
              			i = start + 1;

              		}

						numOfCommands++;
                    	if (command == "bf") numOfBold++;
                    	if (command == "it") numOfItal++;
                    	if (command == "ul") numOfUnderline++;

                 	break;
                }
            }
        }
	}
}

bool isEmpty(string line) {
	for (int i = 0; i < line.length(); i++) {
		if (line[i] != ' ') {
			return  false;
		}
	}
	return true;
}

int main(int argc, const char * argv[]) {
	string fileName;
	fstream inputFile;
	string line;
	string text;

	bool paraStart = false;
	if(argc == 0)
		cout << "NO SPECIFIED INPUT FILE NAME.\n";

	else{
		fileName = argv[1];
		inputFile.open(fileName, ios::in);

		if(!inputFile){
			cout << "CANNOT OPEN THE FILE: " << fileName << endl;
        }
		else if(inputFile.peek() == EOF){
			cout << "The File is Empty.\n";
        }
		else{

			bool inPara = false;
			while (getline(inputFile, line)) {
				if (!isEmpty(line) && !inPara) {
					inPara = true;
					numOfPara++;
				}
				if (isEmpty(line) && inPara) {
					inPara = false;
				}
				if (!line.empty() ) {
					for (int i = 0; i < line.size(); i++) {
						if (i == 0) {
							if (line[i] == '%' ) numOfComments++;
						}
						else if (line[i - 1] != '\\' && line[i] == '%') numOfComments++;
					}
				}
				text += line;
			}
			errorDetection(text);
            lineProcessor(text);
			cout << '\n';
		    cout << "Number of Comments: " << numOfComments << endl;
		    cout << "Number of Commands: " << numOfCommands << endl;
		    cout << "Number of Paragraphs: " << numOfPara << endl;
		    cout << "Bold commands: " << numOfBold << endl;
		    cout << "Italic commands: " << numOfItal << endl;
		    cout << "Underline commands: " << numOfUnderline << endl;
		}


	}

	inputFile.close();
	return 0;
}