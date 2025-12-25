#include <iostream>
using namespace std;

string digits = "0123456789ABCDEF";

string DecToBaseN(int dec, int base) {
	if (base < 2 || base > 16) {
		cout << "Invalid Base: " << base << endl;
		return "";
	}
	if (dec == 0) return "";
	int i = dec % base;

	return DecToBaseN(dec / base, base) + digits[i];
}