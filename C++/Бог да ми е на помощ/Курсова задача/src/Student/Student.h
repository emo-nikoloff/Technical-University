#pragma once

#include <iostream>
#include <string>

using namespace std;

class Student
{
private:
    string name;
    string faculty;
    string facultyNumber;
    int groupNumber;

protected:
    static int readInt();
    static string readText();

public:
    Student();
    Student(const string &name, const string &faculty, const string &facultyNumber, int groupNumber);

    string getName() const;
    void setName(const string &name);

    string getFaculty() const;
    void setFaculty(const string &faculty);

    string getFacultyNumber() const;
    void setFacultyNumber(const string &facultyNumber);

    int getGroupNumber() const;
    void setGroupNumber(int groupNumber);

    friend ostream &operator<<(ostream &out, const Student &student);
};
