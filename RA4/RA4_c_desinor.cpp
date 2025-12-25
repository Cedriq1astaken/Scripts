#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include "MTime.h"


using namespace std;

MTime::MTime(int hrs, int min, int sec){
  	this->hours = hrs;
    this->minutes = min;
    this->seconds = sec;
};

void MTime::SetTime(int hrs, int min, int sec) {
	this->hours = hrs;
	this->minutes = min;
	this->seconds = sec;
};

void MTime::DisplayTime() {
	string hrs = to_string(hours/10) + to_string(hours%10);
	string min = to_string(minutes/10) + to_string(minutes%10);
	string sec = to_string(seconds/10) + to_string(seconds%10);
	cout << hrs << ":" << min << ":" << sec << endl;
};

bool MTime::operator==(MTime & OtherTime) {
	if (hours != OtherTime.hours) return false;
	if (minutes != OtherTime.minutes) return false;
	if (seconds != OtherTime.seconds) return false;
	return true;
};
bool MTime::operator>(MTime & OtherTime) {
	if (hours != OtherTime.hours) return (hours > OtherTime.hours);
	if (minutes != OtherTime.minutes) return (minutes > OtherTime.minutes);
	return (seconds > OtherTime.seconds) ;
};

ostream & operator<<(ostream & out, const MTime &timeObj) {
	int h = timeObj.hours - 12 * (timeObj.hours/12);
	string hrs = to_string(h/10) + to_string(h%10);
	string min = to_string(timeObj.minutes/10) + to_string(timeObj.minutes%10);
	string sec = to_string(timeObj.seconds/10) + to_string(timeObj.seconds%10);
	out << hrs << ":" << min << ":" << sec << ((timeObj.hours/10) ? " PM" : " AM");

	return out;
};

MTime getTime(string line) {
	int *n = new int[3];
	int i = 0;
	string num;
	istringstream ss(line);

	while (getline(ss, num, ' ')) {
		n[i] = stoi(num);
		i++;
	}
	return MTime(n[0],n[1],n[2]);
}