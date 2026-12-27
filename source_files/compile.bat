@echo off

echo Compiling system.cpp + SQLiteCpp as C++...
clang++ -std=c++23 system.cpp sqlite3.o SQLiteCpp-3.3.3/src/*.cpp -I SQLiteCpp-3.3.3/include -I . -o "Student Management System"

pause