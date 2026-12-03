#include "Student.h"

#include <sstream>
#include <stdexcept>

static void validateGroupNumber(int groupNumber)
{
    if (groupNumber <= 0)
    {
        throw invalid_argument("Group number must be positive.");
    }
}

int Student::readInt()
{
    string input;

    while (true)
    {
        getline(cin, input);

        stringstream inputStream(input);

        int value;
        char extra;

        if (inputStream >> value && !(inputStream >> extra))
        {
            return value;
        }

        cout << "Invalid input. Enter an integer: ";
    }
}

string Student::readText()
{
    string value;

    while (true)
    {
        getline(cin, value);

        if (!value.empty() && value.find('|') == string::npos)
        {
            return value;
        }

        cout << "Input cannot be empty or contain '|'. Try again: ";
    }
}

Student::Student()
    : name(), faculty(), facultyNumber(), groupNumber(0)
{
    cout << "\n--- Enter student information ---\n";

    cout << "Name: ";
    setName(readText());

    cout << "Faculty: ";
    setFaculty(readText());

    cout << "Faculty number: ";
    setFacultyNumber(readText());

    int group = 0;
    while (group <= 0)
    {
        cout << "Group number: ";
        group = readInt();

        if (group <= 0)
        {
            cout << "Group number must be positive.\n";
        }
    }

    setGroupNumber(group);
}

Student::Student(const string &name, const string &faculty, const string &facultyNumber, int groupNumber)
    : name(name), faculty(faculty), facultyNumber(facultyNumber), groupNumber(groupNumber)
{
    validateGroupNumber(this->groupNumber);
}

string Student::getName() const
{
    return name;
}

void Student::setName(const string &name)
{
    this->name = name;
}

string Student::getFaculty() const
{
    return faculty;
}

void Student::setFaculty(const string &faculty)
{
    this->faculty = faculty;
}

string Student::getFacultyNumber() const
{
    return facultyNumber;
}

void Student::setFacultyNumber(const string &facultyNumber)
{
    this->facultyNumber = facultyNumber;
}

int Student::getGroupNumber() const
{
    return groupNumber;
}

void Student::setGroupNumber(int groupNumber)
{
    validateGroupNumber(groupNumber);

    this->groupNumber = groupNumber;
}

ostream &operator<<(ostream &out, const Student &student)
{
    out << "Name: " << student.name << '\n';
    out << "Faculty: " << student.faculty << '\n';
    out << "Faculty number: " << student.facultyNumber << '\n';
    out << "Group: " << student.groupNumber << '\n';

    return out;
}
