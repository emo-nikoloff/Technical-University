#include "StudentManager/StudentManager.h"

#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <exception>

using namespace std;

const string STUDENTS_FILE_PATH = "data/students.txt";

int readInt()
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

void printMenu()
{
    cout << "\n========== STUDENT MANAGEMENT ==========\n";
    cout << "1. Add student\n";
    cout << "2. Print all students\n";
    cout << "3. Print students by group\n";
    cout << "4. Print average grades for all groups\n";
    cout << "5. Print minimum and maximum average by group\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
}

int main()
{
    StudentManager manager(STUDENTS_FILE_PATH);

    try
    {
        manager.loadFromFile();
    }
    catch (const exception &e)
    {
        cerr << "Error loading data: " << e.what() << '\n';
        return 1;
    }

    bool running = true;

    while (running)
    {
        printMenu();

        cout << "Choose an option: ";
        int choice = readInt();

        try
        {
            switch (choice)
            {
            case 1:
            {
                StudentGrades student;

                manager.addStudent(student);
                manager.saveToFile();

                cout << "Student added successfully.\n";
                break;
            }

            case 2:
            {
                manager.printAllStudents();
                break;
            }

            case 3:
            {
                cout << "Enter group number: ";
                int group = readInt();

                if (group <= 0)
                {
                    cout << "Invalid group number.\n";
                    break;
                }

                manager.printStudentsByGroup(group);
                break;
            }

            case 4:
            {
                manager.printGroupAverages();
                break;
            }

            case 5:
            {
                cout << "Enter group number: ";
                int group = readInt();

                if (group <= 0)
                {
                    cout << "Invalid group number.\n";
                    break;
                }

                manager.printMinMaxAverageByGroup(group);
                break;
            }

            case 0:
            {
                running = false;
                cout << "Goodbye!\n";
                break;
            }

            default:
            {
                cout << "Invalid menu option.\n";
                break;
            }
            }
        }
        catch (const exception &e)
        {
            cerr << "Error: " << e.what() << '\n';
        }
    }

    return 0;
}
