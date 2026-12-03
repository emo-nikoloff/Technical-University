#include "StudentGrades.h"

#include <iomanip>
#include <stdexcept>

static void validateGrades(const array<int, StudentGrades::SUBJECTS_COUNT> &grades)
{
    for (int grade : grades)
    {
        if (grade < 2 || grade > 6)
        {
            throw invalid_argument("Grades must be between 2 and 6.");
        }
    }
}

array<int, StudentGrades::SUBJECTS_COUNT> StudentGrades::readGrades()
{
    array<int, SUBJECTS_COUNT> grades{};

    for (int i = 0; i < SUBJECTS_COUNT; i++)
    {
        while (true)
        {
            cout << "Subject " << i + 1 << ": ";
            int grade = readInt();

            if (grade >= 2 && grade <= 6)
            {
                grades[i] = grade;
                break;
            }

            cout << "Grade must be between 2 and 6.\n";
        }
    }

    return grades;
}

StudentGrades::StudentGrades()
    : firstSemesterGrades{}, secondSemesterGrades{}
{
    cout << "\nEnter grades for the first semester:\n";
    setFirstSemesterGrades(readGrades());

    cout << "\nEnter grades for the second semester:\n";
    setSecondSemesterGrades(readGrades());
}

StudentGrades::StudentGrades(
    const string &name,
    const string &faculty,
    const string &facultyNumber,
    int groupNumber,
    const array<int, SUBJECTS_COUNT> &firstSemesterGrades,
    const array<int, SUBJECTS_COUNT> &secondSemesterGrades)
    : Student(name, faculty, facultyNumber, groupNumber), firstSemesterGrades(firstSemesterGrades), secondSemesterGrades(secondSemesterGrades)
{
    validateGrades(this->firstSemesterGrades);
    validateGrades(this->secondSemesterGrades);
}

const array<int, StudentGrades::SUBJECTS_COUNT> &StudentGrades::getFirstSemesterGrades() const
{
    return firstSemesterGrades;
}

void StudentGrades::setFirstSemesterGrades(const array<int, StudentGrades::SUBJECTS_COUNT> &grades)
{
    validateGrades(grades);

    firstSemesterGrades = grades;
}

const array<int, StudentGrades::SUBJECTS_COUNT> &StudentGrades::getSecondSemesterGrades() const
{
    return secondSemesterGrades;
}

void StudentGrades::setSecondSemesterGrades(const array<int, StudentGrades::SUBJECTS_COUNT> &grades)
{
    validateGrades(grades);

    secondSemesterGrades = grades;
}

double StudentGrades::getAverage() const
{
    int sum = 0;

    for (int grade : firstSemesterGrades)
    {
        sum += grade;
    }

    for (int grade : secondSemesterGrades)
    {
        sum += grade;
    }

    return static_cast<double>(sum) / (2 * SUBJECTS_COUNT);
}

ostream &operator<<(ostream &out, const StudentGrades &student)
{
    out << static_cast<const Student &>(student);

    out << "First semester grades: ";
    for (int grade : student.firstSemesterGrades)
    {
        out << grade << ' ';
    }

    out << "\nSecond semester grades: ";
    for (int grade : student.secondSemesterGrades)
    {
        out << grade << ' ';
    }

    out << "\nAverage: " << fixed << setprecision(2)
        << student.getAverage() << '\n';

    return out;
}
