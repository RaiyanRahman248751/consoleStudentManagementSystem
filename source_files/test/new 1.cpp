#include <iostream>

#define RESET   "\033[0m"
#define TITLE   "\033[1;96m"  // Main title
#define SUB     "\033[1;35m"  // Sub title
#define NUM     "\033[93m"    // Menu number
#define NAME    "\033[97m"    // Menu name
#define PROMPT  "\033[36m"    // Enter choice
#define SUCCESS "\033[1;92m"
#define ERR   "\033[1;91m"
#define WARNING "\033[1;93m"
#define INFO    "\033[90m"
#define HEADER  "\033[1;34m"

using namespace std;

//functions

int main()
{
	cout << HEADER << "===== Student Management System =====" << RESET << endl;
	cout << TITLE << "===== Subtitle =====" << RESET << endl;
	cout << SUB << "===== Header =====" << RESET << endl;
	cout << NUM << "1. " << RESET << NAME << "Add Student" << RESET << endl;
	cout << PROMPT << "Enter your choice: " << RESET;
	cout << SUCCESS << "Student Added Successfully!" << RESET << endl;
	cout << ERR << "Invalid input!" << RESET << endl;
	cout << WARNING << "Student Not Found!" << RESET << endl;
	cout << INFO << "Searching..." << RESET << endl;
	
	_getwch();
}