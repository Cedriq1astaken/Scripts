#include <iostream>

using namespace std;
int main() {
    string firstName;
    string lastName;
    int sectionNumber;

    cout << "Welcome to CS 280 (Fall 2025)" << endl;
    cout << "What are your first name, last name, and section number?" << endl;
    cin >> firstName >> lastName >> sectionNumber;

    cout << "Hello " << firstName << ", Welcome to CS 280 Section " << sectionNumber << "." << endl;
}
