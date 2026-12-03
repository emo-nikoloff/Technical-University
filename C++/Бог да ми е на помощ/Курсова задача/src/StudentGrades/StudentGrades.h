#pragma once

#include "../Student/Student.h"

#include <array>
#include <iostream>

using namespace std;

class StudentGrades : public Student
{
public:
    static constexpr int SUBJECTS_COUNT = 5;

private:
    array<int, SUBJECTS_COUNT> firstSemesterGrades;
    array<int, SUBJECTS_COUNT> secondSemesterGrades;

    static array<int, SUBJECTS_COUNT> readGrades();

public:
    StudentGrades();
    StudentGrades(
        const string &name,
        const string &faculty,
        const string &facultyNumber,
        int groupNumber,
        const array<int, SUBJECTS_COUNT> &firstSemesterGrades,
        const array<int, SUBJECTS_COUNT> &secondSemesterGrades);

    const array<int, SUBJECTS_COUNT> &getFirstSemesterGrades() const;
    void setFirstSemesterGrades(const array<int, SUBJECTS_COUNT> &grades);

    const array<int, SUBJECTS_COUNT> &getSecondSemesterGrades() const;
    void setSecondSemesterGrades(const array<int, SUBJECTS_COUNT> &grades);

    double getAverage() const;

    friend ostream &operator<<(ostream &out, const StudentGrades &student);
};
