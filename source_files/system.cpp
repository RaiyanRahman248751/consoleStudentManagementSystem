#include <include/tools>

Database db("studentMS.db", OPEN_READWRITE | OPEN_CREATE);

void addStudent(){
	while (true) {
		clearScreen();
		cout << TITLE << "============ Add student ============" << RESET << endl;
		cout << NUM << "1. " << RESET << NAME << "Continue adding student" << RESET << endl;
		cout << NUM << "2. " << RESET << NAME << "See rules for adding students" << RESET << endl;
		cout << NUM << "0. " << RESET << NAME << "Go back" << RESET << endl;
		
		int option = -1;
		cout << PROMPT << "Enter your choice (corresponding option number only) : " << RESET;
		cin >> option;
		
		if (cin.fail() || option < 0) {
			clearInput();
			cerr << ERR << "Invalid input!" << RESET << endl;
			pauseScreen();
		}
		else {
			ignoreNL();
			if (option == 1) {
				clearScreen();
				string sName = "";
				int sRoll = -1;
				int sClass = -1;
				string sSection = "";
				string sMedium = "";
				string decision = "";
				bool isDecision = false;
				
				cout << TITLE << "============ Add student ============" << RESET << endl;
				//Get student's name
				while (true) {
					cout << PROMPT << "Enter student's name : " << RESET << endl;
					getline(cin, sName);
					if (!validName(sName)) {
						cerr << ERR << "Invalid name! Please input name correctly." << RESET << endl;
					}else {
						break;
					}
				}
				//Get student's roll
				while (true) {
					cout << PROMPT << "Enter student's roll : " << RESET << endl;
					cin >> sRoll; ignoreNL();
					if (!validRoll(sRoll) || cin.fail()) {
						clearInput();
						cerr << ERR << "Invalid roll! Please input roll correctly." << RESET << endl;
					}else {
						break;
					}
				}
				//Get student's class
				while (true) {
					cout << PROMPT << "Enter student's class : " << RESET << endl;
					cin >> sClass; ignoreNL();
					if (!validClass(sClass) || cin.fail()) {
						clearInput();
						cerr << ERR << "Invalid class! Please input class correctly." << RESET << endl;
					}else {
						break;
					}
				}
				//Get student's section
				while (true) {
					cout << PROMPT << "Enter student's section name : " << RESET << endl;
					getline(cin, sSection);
					if (!validSection(sSection)) {
						cerr << ERR << "Invalid section name! Please input section name correctly." << RESET << endl;
					}else {
						break;
					}
				}
				//Get student's medium
				while (true) {
					cout << PROMPT << "Enter student's medium : " << RESET << endl;
					getline(cin, sMedium);
					if (!validMedium(sMedium)) {
						cerr << ERR << "Invalid medium! Please input medium correctly." << RESET << endl;
					}else {
						break;
					}
				}
				cout << endl;
				cout << SUB << "====== Inputed student data ======" << RESET << endl;
				cout << "Id : (id will be given by the program when student is added)" << endl;
				cout << "Name : " << sName << endl;
				cout << "Roll : " << sRoll << endl;
				cout << "Class : " << sClass << endl;
				cout << "Section : " << sSection << endl;
				cout << "Medium : " << sMedium << endl;
				//show warning
				while (true) {
					cout << WARNING << "Are you sure want to add this student? (y for yes / n for no)" << RESET << endl;
					getline(cin, decision);
					if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
						isDecision = true;
						break;
					}else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
						break;
					}else {
						cerr << ERR << "Invalid input!" << RESET << endl;
					}
				}
				if (isDecision) {
					cout << INFO << "Adding student..." << RESET << endl;
					Statement addStudent(db, "INSERT INTO students (Name, Roll, Class, Section, Medium) VALUES (?, ?, ?, ?, ?)");
					addStudent.bind(1, sName);
					addStudent.bind(2, sRoll);
					addStudent.bind(3, sClass);
					addStudent.bind(4, sSection);
					addStudent.bind(5, sMedium);
					addStudent.exec();
					if (db.getChanges() > 0) {
						cout << SUCCESS << "Student was added successfully" << RESET << endl;
						cout << "Id : " << db.getLastInsertRowid() << endl;
						cout << "Name : " << sName << endl;
						cout << "Roll : " << sRoll << endl;
						cout << "Class : " << sClass << endl;
						cout << "Section : " << sSection << endl;
						cout << "Medium : " << sMedium << endl;
						pauseScreen();
					}
					else { cout << INFO << "Failed to add student" << RESET << endl; pauseScreen(); }
				}
				else { cout << INFO << "Student wasn't added" << RESET << endl; pauseScreen(); }
			}
			else if (option == 2) {
				cout << INFO << "1. A student contains id, name, roll, class, section and version." << RESET << endl;
				cout << INFO << "2. Every student's id is unique, fixed and given by the program." << endl;
				cout << INFO << "3. Student's name must be inputed within in 30 characters (counted with spaces) and contain at least a normal character." << RESET << endl;
				cout << INFO << "4. Student's roll and class must be integer and inputed." << RESET << endl;
				cout << INFO << "5. Student's section name and medium must be inputed within 20 characters (counted with spaces) and contain at least a normal character." << RESET << endl;
				cout << endl;
				pauseScreen();
			}
			else if (option == 0) {
				cout << INFO << "Returning to main page..." << RESET << endl;
				break;
			}
			else {
				cerr << ERR << "Invalid input" << RESET << endl;
				pauseScreen();
				
			}
		}
	}
}
void viewAllStudent(){
	cout << TITLE << "============ All students ============" << RESET << endl;
	Statement allStudents(db, "SELECT * FROM students");
	while (allStudents.executeStep()) {
		printAllStudents(allStudents);
	}
}
void searchStudent(){
	while (true) {
		clearScreen();
		cout << TITLE << "============ Search student ============" << RESET << endl;
		cout << NUM << "1. " << RESET << NAME << "Search a specific student by id" << RESET << endl;
		cout << NUM << "2. " << RESET << NAME << "Search students with same informations" << RESET << endl;
		cout << NUM << "0. " << RESET << NAME << "Go back" << RESET << endl;
		
		int option = -1;
		cout << PROMPT << "Enter your choice (corresponding option number only) : " << RESET;
		cin >> option;
		
		if (cin.fail() || option < 0) {
			clearInput();
			cerr << ERR << "Invalid input!" << endl;
			pauseScreen();
		}
		else {
			ignoreNL();
			if (option == 1) {
				int sId = -1;
				string sName = "";
				int sRoll = -1;
				int sClass = -1;
				string sSection = "";
				string sMedium = "";
				
				cout << SUB << "====== Search specific student by id ======" << RESET << endl;
				cout << INFO << "1. Every student's id is unique, fixed, and given by the program." << endl;
				cout << INFO << "2. Id must an integer" << endl;
				while (true) {
					cout << PROMPT << "Enter student's id to find : " << RESET << endl;
					cin  >> sId;
					if (cin.fail() || !validId(sId)) {
						clearInput();
						cerr << ERR << "Invalid id! Please input id correctly" << endl;
					}
					else {
						break;
					}
				}
				cout << INFO << "Searching student with id " << sId << "..." << RESET << endl;
				Statement search(db, "SELECT * FROM students WHERE id = ?");
				search.bind(1, sId);
				while (search.executeStep()) {
					sId = (int)search.getColumn(0);
					sName = search.getColumn(1).getString();
					sRoll = (int)search.getColumn(2);
					sClass = (int)search.getColumn(3);
					sSection = search.getColumn(4).getString();
					sMedium = search.getColumn(5).getString();
				}
				if (sName.empty() && sRoll == -1 && sClass == -1 && sSection.empty() && sMedium.empty()) {
					cout << WARNING << "Student with id " << sId << " not found" << endl;
					pauseScreen();
				}
				else {
					cout << SUCCESS << "Student with id " << sId << " found" << RESET << endl;
					cout << "Id : " << sId << endl;
					cout << "Name : " << sName << endl;
					cout << "Roll : " << sRoll << endl;
					cout << "Class : " << sClass << endl;
					cout << "Section : " << sSection << endl;
					cout << "Medium : " << sMedium << endl;
					pauseScreen();
				}
			}
			else if (option == 2) {
				while (true) {
					clearScreen();
					
					cout << TITLE << "====== Search students with same informations ======" << endl;
					cout << NUM << "1. " << RESET << NAME << "View students by same name" << endl;
					cout << NUM << "2. " << RESET << NAME << "View students by same roll" << endl;
					cout << NUM << "3. " << RESET << NAME << "View students by same class" << endl;
					cout << NUM << "4. " << RESET << NAME << "View students by same section" << endl;
					cout << NUM << "5. " << RESET << NAME << "View students by same medium" << endl;
					cout << NUM << "0. " << RESET << NAME << "Go back" << endl;
				
					int option = -1;
					cout << PROMPT << "Enter your choice (corresponding option number only) : " << RESET;
					cin >> option;
					
					if (cin.fail() || option < 0) {
						clearInput();
						cerr << ERR << "Invalid input!" << endl;
						pauseScreen();
					}
					else {
						ignoreNL();
						if (option == 1) {
							string sName = "";
							
							cout << SUB << "====== View students by same name ======" << RESET << endl;
							//Get student's name
							while (true) {
								cout << PROMPT << "Enter student's name : " << RESET << endl;
								getline(cin, sName);
								
								if (!validName(sName)) {
									cerr << ERR << "Invalid name! Please input name correctly." << RESET << endl;
								}
								else break;
							}
							
							cout << INFO << "Searching students with name " << sName << "..." << RESET << endl;
							Statement search(db, "SELECT * FROM students WHERE Name = ?");
							search.bind(1, sName);
							cout << SUB << "====== Search result ======" << RESET << endl;
							while (search.executeStep()) {
								printAllStudents(search);
							}
							pauseScreen();
						}
						else if (option == 2) {
							int sRoll = -1;
							
							cout << SUB << "====== View students by same roll ======" << RESET << endl;
							//Get student's roll
							while (true) {
								cout << PROMPT << "Enter student's roll : " << RESET << endl;
								cin >> sRoll;
								
								if (cin.fail() || !validRoll(sRoll)) {
									clearInput();
									cerr << ERR << "Invalid roll! Please input roll correctly." << RESET << endl;
								}
								else { ignoreNL(); break; }
							}
							
							cout << INFO << "Searching students with roll " << sRoll << "..." << RESET << endl;
							Statement search(db, "SELECT * FROM students WHERE Roll = ?");
							search.bind(1, sRoll);
							cout << SUB << "====== Search result ======" << RESET << endl;
							while (search.executeStep()) {
								printAllStudents(search);
							}
							pauseScreen();
						}
						else if (option == 3) {
							int sClass = -1;
							
							cout << SUB << "====== View students by same class ======" << RESET << endl;
							//Get student's roll
							while (true) {
								cout << PROMPT << "Enter student's class : " << RESET << endl;
								cin >> sClass;
								
								if (cin.fail() || !validClass(sClass)) {
									clearInput();
									cerr << ERR << "Invalid class! Please input class correctly." << RESET << endl;
								}
								else { ignoreNL(); break; }
							}
							
							cout << INFO << "Searching students with class " << sClass << "..." << RESET << endl;
							Statement search(db, "SELECT * FROM students WHERE Class = ?");
							search.bind(1, sClass);
							cout << SUB << "====== Search result ======" << RESET << endl;
							while (search.executeStep()) {
								printAllStudents(search);
							}
							pauseScreen();
						}
						else if (option == 4) {
							string sSection = "";
							
							cout << SUB << "====== View students by same section ======" << RESET << endl;
							//Get student's name
							while (true) {
								cout << PROMPT << "Enter student's section : " << RESET << endl;
								getline(cin, sSection);
								
								if (!validSection(sSection)) {
									cerr << ERR << "Invalid section name! Please input section correctly." << RESET << endl;
								}
								else break;
							}
							
							cout << INFO << "Searching students with section " << sSection << "..." << RESET << endl;
							Statement search(db, "SELECT * FROM students WHERE Section = ?");
							search.bind(1, sSection);
							cout << SUB << "====== Search result ======" << RESET << endl;
							while (search.executeStep()) {
								cout << "Id : " << (int)search.getColumn(0)
									 << "  |  "
									 << "Name : " << search.getColumn(1).getString()
									 << "  |  "
									 << "Roll : " << (int)search.getColumn(2)
									 << "  |  "
									 << "Class : " << (int)search.getColumn(3)
									 << "  |  "
									 << "Section : " << search.getColumn(4).getString()
									 << "  |  "
									 << "Medium : " << search.getColumn(5).getString()
									 << "  |  "
									 << endl;
							}
							pauseScreen();
						}
						else if (option == 5) {
							string sMedium = "";
							
							cout << SUB << "====== View students by same medium ======" << RESET << endl;
							//Get student's name
							while (true) {
								cout << PROMPT << "Enter student's medium : " << RESET << endl;
								getline(cin, sMedium);
								
								if (!validMedium(sMedium)) {
									cerr << ERR << "Invalid medium! Please input medium correctly." << RESET << endl;
								}
								else break;
							}
							
							cout << INFO << "Searching students with medium " << sMedium << "..." << RESET << endl;
							Statement search(db, "SELECT * FROM students WHERE Medium = ?");
							search.bind(1, sMedium);
							cout << SUB << "====== Search result ======" << RESET << endl;
							while (search.executeStep()) {
								printAllStudents(search);
							}
							pauseScreen();
						}
						else if (option == 0) {
							cout << INFO << "Returning back..." << RESET << endl;
							break;
						}
						else {
							cerr << ERR << "Invalid input!" << endl;
							pauseScreen();
						}
					}
				}
			}
			else if (option == 0) {
				cout  << INFO << "Returning to the main page..." << RESET << endl;
				break;
			}
			else {
				cerr << ERR << "Invalid input!" << RESET << endl; pauseScreen();
			}
		}
	}
}
void updateStudentsInfo(){
	while (true) {
		clearScreen();
		cout << TITLE << "============ Update students info ============" << RESET << endl;
		cout << NUM << "1. " << RESET << NAME << "Select a student and update info" << RESET << endl;
		cout << NUM << "2. " << RESET << NAME << "See rules for updating student's info" << RESET << endl;
		cout << NUM << "0. " << RESET << NAME << "Go back" << RESET << endl;
		
		int option = -1;
		cout << PROMPT << "Enter your choice (corresponding option nummber only) : " << RESET;
		cin >> option;
		
		if (cin.fail() || option < 0) {
			clearInput();
			cerr << ERR << "Invalid input!" << RESET << endl;
			pauseScreen();
		}
		else {
			ignoreNL();
			if (option == 1) {
				int sId = -1;
				string sName = "";
				int sRoll = -1;
				int sClass = -1;
				string sSection = "";
				string sMedium = "";
				
				cout << SUB << "====== Select student ======" << RESET << endl;
				//Get student's id
				while (true) {
					cout << PROMPT << "Enter student's id : " << RESET;
					cin >> sId;
					if (cin.fail() || !validId(sId)) {
						clearInput();
						cerr << ERR << "Invalid id! Please input id correctly" << endl;
					}
					else {
						break;	//=======================================================================
					}
				}
				
				Statement s(db, "SELECT * FROM students WHERE Id = ?");
				s.bind(1, sId);
				while (s.executeStep()) {
					sId = (int)s.getColumn(0);
					sName = s.getColumn(1).getString();
					sRoll = (int)s.getColumn(2);
					sClass = (int)s.getColumn(3);
					sSection = s.getColumn(4).getString();
					sMedium = s.getColumn(5).getString();
				}
				if (sName.empty() && sRoll == -1 && sClass == -1 && sSection.empty() && sMedium.empty()) {
					cout << WARNING << "Student with id " << sId << " not found" << endl;
					pauseScreen();

				}
				else {
					while (true) {
						clearScreen();
						cout << TITLE << "============ Update student's info ============" << RESET << endl;
						cout << SUCCESS << "Student with id " << sId << " successfully selected!" << RESET << endl;
						Statement s(db, "SELECT * FROM students WHERE Id = ?");
						s.bind(1, sId);
						while (s.executeStep()) {
							printAllStudents(s);
						}
						cout << endl;
						cout << NUM << "1. " << RESET << NAME << "Update student's name" << RESET << endl;
						cout << NUM << "2. " << RESET << NAME << "Update student's roll" << RESET << endl;
						cout << NUM << "3. " << RESET << NAME << "Update student's class" << RESET << endl;
						cout << NUM << "4. " << RESET << NAME << "Update student's section" << RESET << endl;
						cout << NUM << "5. " << RESET << NAME << "Update student's medium" << RESET << endl;
						cout << NUM << "0. " << RESET << NAME << "Go back" << RESET << endl;
						
						int option = -1;
						cout << PROMPT << "Enter your choice (corresponding option number only) : " << RESET;
						cin >> option;
						if (cin.fail() || option < 0) {
							clearInput();
							cerr << ERR << "Invalid input!" << RESET << endl;
							pauseScreen();
						}
						else {
							ignoreNL();
							if (option == 1) {
								string sNewName = "";
								string decision = "";
								bool isDecision = false;
								cout << SUB << "====== Update student's name ======" << RESET << endl;
								//Get student's new name
								while (true) {
									cout << PROMPT << "Enter student's new name : " << RESET << endl;
									getline(cin, sNewName);
									if (!validName(sNewName)) {
										cerr << ERR << "Invalid name! Please input name correctly." << RESET << endl;
									}
									else break;
								}
								//show warning
								while (true) {
									cout << WARNING << "Are you sure want to update student's name from " << sName << " to " << sNewName << " (y for yes / n for no) ?" << RESET << endl;
									getline(cin, decision);
									if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
										isDecision = true;
										break;
									}
									else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
										isDecision = false;
										break;
									}
									else {
										cerr << ERR << "Invalid input!" << RESET << endl;
									}
								}
								
								if (isDecision) {
									cout << INFO << "Updating student's name from " << sName << " to " << sNewName << "..." << RESET << endl;
									
									Statement update(db, "UPDATE students SET Name = ? WHERE Id = ?;");
									update.bind(1, sNewName);
									update.bind(2, sId);
									update.exec();
									
									if (db.getChanges() > 0) {
										cout << SUCCESS << "Student name successfully updated!" << RESET << endl;
										sName = sNewName;
										pauseScreen();
									}
									else {
										cout << INFO << "Student name wasn't updated due to server problem" << RESET << endl;
										pauseScreen();
									}
								}
								else {
									cout << INFO << "Student name wasn't updated" << RESET << endl;
									pauseScreen();
								}
							}
							else if (option == 2) {
								int sNewRoll = -1;
								string decision = "";
								bool isDecision = false;
								cout << SUB << "====== Update student's roll ======" << RESET << endl;
								//Get student's new name
								while (true) {
									cout << PROMPT << "Enter student's new roll : " << RESET << endl;
									cin >> sNewRoll;
									if (!validRoll(sNewRoll)) {
										clearInput();
										cerr << ERR << "Invalid roll! Please input roll correctly." << RESET << endl;
									}
									else { ignoreNL(); break; }
								}
								//show warning
								while (true) {
									cout << WARNING << "Are you sure want to update student's roll from " << sRoll << " to " << sNewRoll << " (y for yes / n for no) ?" << RESET << endl;
									getline(cin, decision);
									if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
										isDecision = true;
										break;
									}
									else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
										isDecision = false;
										break;
									}
									else {
										cerr << ERR << "Invalid input!" << RESET << endl;
									}
								}
								
								if (isDecision) {
									cout << INFO << "Updating student's roll from " << sRoll << " to " << sNewRoll << "..." << RESET << endl;
									
									Statement update(db, "UPDATE students SET Roll = ? WHERE Id = ?;");
									update.bind(1, sNewRoll);
									update.bind(2, sId);
									update.exec();
									
									if (db.getChanges() > 0) {
										cout << SUCCESS << "Student roll successfully updated!" << RESET << endl;
										sRoll = sNewRoll;
										pauseScreen();
									}
									else {
										cout << INFO << "Student roll wasn't updated due to server problem" << RESET << endl;
										pauseScreen();
									}
								}
								else {
									cout << INFO << "Student name wasn't updated" << RESET << endl;
									pauseScreen();
								}
							}
							else if (option == 3) {
								int sNewClass = -1;
								string decision = "";
								bool isDecision = false;
								cout << SUB << "====== Update student's class ======" << RESET << endl;
								//Get student's new name
								while (true) {
									cout << PROMPT << "Enter student's new class : " << RESET << endl;
									cin >> sNewClass;
									if (!validClass(sNewClass)) {
										clearInput();
										cerr << ERR << "Invalid class! Please input class correctly." << RESET << endl;
									}
									else { ignoreNL(); break; }
								}
								//show warning
								while (true) {
									cout << WARNING << "Are you sure want to update student's class from " << sClass << " to " << sNewClass << " (y for yes / n for no) ?" << RESET << endl;
									getline(cin, decision);
									if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
										isDecision = true;
										break;
									}
									else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
										isDecision = false;
										break;
									}
									else {
										cerr << ERR << "Invalid input!" << RESET << endl;
									}
								}
								
								if (isDecision) {
									cout << INFO << "Updating student's class from " << sClass << " to " << sNewClass << "..." << RESET << endl;
									
									Statement update(db, "UPDATE students SET Class = ? WHERE Id = ?;");
									update.bind(1, sNewClass);
									update.bind(2, sId);
									update.exec();
									
									if (db.getChanges() > 0) {
										cout << SUCCESS << "Student class successfully updated!" << RESET << endl;
										sClass = sNewClass;
										pauseScreen();
									}
									else {
										cout << INFO << "Student class wasn't updated due to server problem" << RESET << endl;
										pauseScreen();
									}
								}
								else {
									cout << INFO << "Student class wasn't updated" << RESET << endl;
									pauseScreen();
								}
							}
							else if (option == 4) {
								string sNewSection = "";
								string decision = "";
								bool isDecision = false;
								cout << SUB << "====== Update student's section ======" << RESET << endl;
								//Get student's new name
								while (true) {
									cout << PROMPT << "Enter student's new section : " << RESET << endl;
									getline(cin, sNewSection);
									if (!validSection(sNewSection)) {
										cerr << ERR << "Invalid section! Please input section correctly." << RESET << endl;
									}
									else break;
								}
								//show warning
								while (true) {
									cout << WARNING << "Are you sure want to update student's section from " << sSection << " to " << sNewSection << " (y for yes / n for no) ?" << RESET << endl;
									getline(cin, decision);
									if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
										isDecision = true;
										break;
									}
									else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
										isDecision = false;
										break;
									}
									else {
										cerr << ERR << "Invalid input!" << RESET << endl;
									}
								}
								
								if (isDecision) {
									cout << INFO << "Updating student's section from " << sSection << " to " << sNewSection << "..." << RESET << endl;
									
									Statement update(db, "UPDATE students SET Section = ? WHERE Id = ?;");
									update.bind(1, sNewSection);
									update.bind(2, sId);
									update.exec();
									
									if (db.getChanges() > 0) {
										cout << SUCCESS << "Student section successfully updated!" << RESET << endl;
										sSection = sNewSection;
										pauseScreen();
									}
									else {
										cout << INFO << "Student section wasn't updated due to server problem" << RESET << endl;
										pauseScreen();
									}
								}
								else {
									cout << INFO << "Student section wasn't updated" << RESET << endl;
									pauseScreen();
								}
							}
							else if (option == 5) {
								string sNewMedium = "";
								string decision = "";
								bool isDecision = false;
								cout << SUB << "====== Update student's medium ======" << RESET << endl;
								//Get student's new medium
								while (true) {
									cout << PROMPT << "Enter student's new medium : " << RESET << endl;
									getline(cin, sNewMedium);
									if (!validMedium(sNewMedium)) {
										cerr << ERR << "Invalid medium! Please input medium correctly." << RESET << endl;
									}
									else break;
								}
								//show warning
								while (true) {
									cout << WARNING << "Are you sure want to update student's medium from " << sMedium << " to " << sNewMedium << " (y for yes / n for no) ?" << RESET << endl;
									getline(cin, decision);
									if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
										isDecision = true;
										break;
									}
									else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
										isDecision = false;
										break;
									}
									else {
										cerr << ERR << "Invalid input!" << RESET << endl;
									}
								}
								
								if (isDecision) {
									cout << INFO << "Updating student's medium from " << sMedium << " to " << sNewMedium << "..." << RESET << endl;
									
									Statement update(db, "UPDATE students SET medium = ? WHERE Id = ?;");
									update.bind(1, sNewMedium);
									update.bind(2, sId);
									update.exec();
									
									if (db.getChanges() > 0) {
										cout << SUCCESS << "Student medium successfully updated!" << RESET << endl;
										sMedium = sNewMedium;
										pauseScreen();
									}
									else {
										cout << INFO << "Student medium wasn't updated due to server problem" << RESET << endl;
										pauseScreen();
									}
								}
								else {
									cout << INFO << "Student medium wasn't updated" << RESET << endl;
									pauseScreen();
								}
							}
							else if (option == 0) {
								cout << INFO << "Returning back..." << RESET << endl;
								break;
							}
							else {
								cerr << ERR << "Invalid input!" << RESET << endl;
								pauseScreen();
							}
						}
					}
				}
			}
			else if (option == 2) {
				cout << INFO << "1. First select a student by inputing student's id" << endl;
				cout << INFO << "2. Then select which info to update" << endl;
				pauseScreen();
			}
			else if (option == 0) {
				cout << INFO << "Returning to the main page..." << RESET << endl;
				break;
			}
		}
	}
}
void removeStudent(){
	while (true) {
		clearScreen();
		cout << TITLE << "============ Remove student ============" << RESET << endl;
		cout << NUM << "1. " << RESET << NAME << "Remove student" << RESET << endl;
		cout << NUM << "2. " << RESET << NAME << "See rules for removing student" << RESET << endl;
		cout << NUM << "0. " << RESET << NAME << "Go back" << RESET << endl;
		
		int option = -1;
		cout << PROMPT << "Enter your choice (corresponding option number only) : " << RESET;
		cin >> option;
		
		if (cin.fail() || option < 0) {
			clearInput();
			cerr << ERR << "Invalid input!" << RESET << endl;
			pauseScreen();
		}
		else {
			ignoreNL();
			if (option == 1) {
				int sId = -1;
				string sName = "";
				int sRoll = -1;
				int sClass = -1;
				string sSection = "";
				string sMedium = "";
				string decision = "";
				bool isDecision = false;
				
				cout << PROMPT << "Enter student's id : " << RESET;
				cin >> sId;
				if (cin.fail() || sId < 0) {
					clearInput();
					cerr << ERR << "Invalid id! Please input id correctly" << endl;
					pauseScreen();
				}
				else {
					ignoreNL();
					Statement search(db, "SELECT * FROM students WHERE Id = ?");
					search.bind(1, sId);
					while (search.executeStep()) {
						sName = search.getColumn(1).getString();
						sRoll = (int)search.getColumn(2);
						sClass = (int)search.getColumn(3);
						sSection = search.getColumn(4).getString();
						sMedium = search.getColumn(5).getString();
					}
					if (sName.empty() && sRoll == -1 && sClass == -1 && sSection.empty() && sMedium.empty()) {
						cout << WARNING << "Student with id " << sId << " " << "not found!" << RESET << endl;
						pauseScreen();
					}
					else {
						cout << SUCCESS << "Student with id " << sId << " found" << RESET << endl;
						Statement showData(db, "SELECT * FROM students WHERE Id = ?");
						showData.bind(1, sId);
						while (showData.executeStep()) {
							printAllStudents(showData);
						}
						//show warning
						while (true) {
							cout << WARNING << "Are you sure want to remove this student (y for yes / n for no) ?" << RESET << endl;
							getline(cin, decision);
							
							if (decision == "y" || decision == "Y" || decision == "yes" || decision == "yeS" || decision == "yEs" || decision == "yES" || decision == "Yes" || decision == "YeS" || decision == "YEs" || decision == "YES") {
								isDecision = true;
								break;
							}
							else if (decision == "n" || decision == "N" || decision == "no" || decision == "nO" || decision == "No" || decision == "NO") {
								isDecision = false;
								break;
							}
							else {
								cerr << ERR << "Invalid input!" << RESET << endl;
							}
						}
						//work in decision
						if (isDecision) {
							cout << INFO << "Removing student..." << RESET << endl;
							Statement remove(db, "DELETE FROM students WHERE Id = ?");
							remove.bind(1, sId);
							remove.exec();
							if (db.getChanges() > 0) {
								cout << SUCCESS << "Student removed successfully!" << RESET << endl;
								pauseScreen();
							}
							else {
								cout << INFO << "Student wasn't removed due to server problem" << RESET << endl;
								pauseScreen();
							}
						}
						else {
							cout << INFO << "Student wasn't removed" << RESET << endl;
							pauseScreen();
						}
					}
				}
			}
			else if (option == 2) {
				cout << INFO << "1. Select a student by providing a valid id" << RESET << endl;
				cout << INFO << "2. Then confirm to remove the student" << RESET << endl;
				pauseScreen();
			}
			else if (option == 0) {
				cout << INFO << "Returning to main page..." << RESET << endl;
				break;
			}
			else {
				cerr << ERR << "Invalid input!" << RESET << endl;
				pauseScreen();
			}
		}
	}
}
void exit(){
	//code
}

int main()
{
	enableColors();
	string query = "CREATE TABLE IF NOT EXISTS students ( ID INTEGER PRIMARY KEY AUTOINCREMENT, Name VARCHAR(30) NOT NULL, Roll INTEGER NOT NULL, Class INTEGER NOT NULL, Section VARCHAR(20) NOT NULL, Medium VARCHAR(20) NOT NULL);";
	db.exec(query);
	
	while (true) {
		clearScreen();
		cout << HEADER << "======================== Student Management System ========================" << RESET << endl;
		cout << NUM << "                              1.  " << RESET << NAME << "Add student                              " << RESET << endl;
		cout << NUM << "                          2.  " << RESET << NAME << "View  all  students                          " << RESET << endl;
		cout << NUM << "                             3. " << RESET << NAME << "Search student                             " << RESET << endl;
		cout << NUM << "                          4. " << RESET << NAME << "Update students info                          " << RESET << endl;
		cout << NUM << "                             5. " << RESET << NAME << "Remove student                             " << RESET << endl;
		cout << NUM << "                                  0. " << RESET << NAME << "Exit                                  " << RESET << endl;
		
		int option = -1;
		cout << PROMPT << "Enter your choice (corresponding option nummber only) : " << RESET;
		cin >> option;
		
		if (cin.fail() || option < 0) {
			clearInput();
			cerr << ERR << "Invalid input!" << RESET << endl;
			pauseScreen();
		}
		else {
			ignoreNL();
			if (option == 1) { clearScreen(); addStudent(); }
			else if (option == 2) { clearScreen(); viewAllStudent(); pauseScreen(); }
			else if (option == 3) { clearScreen(); searchStudent(); }
			else if (option == 4) { clearScreen(); updateStudentsInfo(); }
			else if (option == 5) { clearScreen(); removeStudent(); }
			else if (option == 0) {
				clearScreen();
				cout << "Thanks for using student management system" << endl;
				cout << "Author : Raiyan" << endl;
				sleep_for(milliseconds(500));
				break;
			}
			else { cerr << ERR << "Invalid input!" << RESET << endl; pauseScreen(); }
		}
	}
}

/*

Invalid option message :
clearInput();
cerr << ERR << "Invalid input!" << RESET << endl;
pauseScreen();

Invalid id message :
cerr << ERR << "Invalid id! Please input id correctly" << endl;

Invalid name message :
cerr << ERR << "Invalid name! Please input name correctly." << RESET << endl;

Invalid roll message :
cerr << ERR << "Invalid roll! Please input roll correctly." << RESET << endl;

Invalid class message :
cerr << ERR << "Invalid class! Please input class correctly." << RESET << endl;

Invalid section message :
cerr << ERR << "Invalid section name! Please input section correctly." << RESET << endl;

Invalid medium message :
cerr << ERR << "Invalid medium! Please input medium correctly." << RESET << endl;

Student not found message :
cout << WARNING << "Student with id " << sId << " not found" << endl;
pauseScreen();

Student found message :
cout << SUCCESS << "Student with id " << sId << " found" << RESET << endl;
cout << "Id : " << sId << endl;
cout << "Name : " << sName << endl;
cout << "Roll : " << sRoll << endl;
cout << "Class : " << sClass << endl;
cout << "Section : " << sSection << endl;
cout << "Medium : " << sMedium << endl;
pauseScreen();

Student select message :
cout << SUCCESS << "Student with id " << sId << " successfully selected!" << RESET << endl;
					cout << "Id : " << sId << endl;
					cout << "Name : " << sName << endl;
					cout << "Roll : " << sRoll << endl;
					cout << "Class : " << sClass << endl;
					cout << "Section : " << sSection << endl;
					cout << "Medium : " << sMedium << endl;
					pauseScreen();

Student data update message :
cout << SUCCESS << "Student [data] successfully updated!" << RESET << endl;

*/


//Starting from //


/*

//code

*/

