#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

class Date
{
private:
    int day;
    int month;
    int year;

public:
    Date(int day, int month, int year)
        : day(day), month(month), year(year)
    {
    }

    Date(const Date &calendar)
        : day(calendar.day), month(calendar.month), year(calendar.year)
    {
    }

    friend ostream &operator<<(ostream &out, const Date &date)
    {
        out << date.day << '/'
            << date.month << '/'
            << date.year;

        return out;
    }
};

class Patient
{
private:
    string ucn;
    string name;
    vector<string> complaints;
    Date visit;
    vector<string> medicines;

public:
    Patient(const string &ucn, const string &name, const vector<string> &complaints, const Date &visit, const vector<string> &medicines)
        : ucn(ucn), name(name), complaints(complaints), visit(visit), medicines(medicines)
    {
        if (medicines.size() > 5)
        {
            throw invalid_argument("A patient can have maximum 5 medicines!");
        }
    }

    const vector<string> &getComplaints() const
    {
        return complaints;
    }

    friend ostream &operator<<(ostream &out, const Patient &patient)
    {
        out << "---Patient---" << '\n';
        out << "UCN: " << patient.ucn << '\n';
        out << "Name: " << patient.name << '\n';
        out << "Complaints:" << '\n';
        for (const string &complaint : patient.complaints)
        {
            out << '-' << complaint << '\n';
        }
        out << "Visit: " << patient.visit << '\n';
        out << "Medicines:" << '\n';
        for (const string &medicine : patient.medicines)
        {
            out << '-' << medicine << '\n';
        }

        return out;
    }
};

int main()
{
    try
    {
        Patient patients[] = {
            Patient(
                "1234567890",
                "Ivan Petrov",
                {"Headache", "Fever", "Cough"},
                Date(13, 12, 2026),
                {"Paracetamol", "Ibuprofen", "Vitamin C", "Cough syrup", "Antibiotics"}),
            Patient(
                "9876543210",
                "Georgi Ivanov",
                {"Stomach pain", "Nausea"},
                Date(15, 12, 2026),
                {"Omeprazole", "No-Spa", "Probiotics", "Vitamin B12", "Activated charcoal"})};

        for (const Patient &patient : patients)
        {
            cout << patient << '\n';
        }

        string complaintFilter;
        cout << "Find patients by complaint: ";
        getline(cin, complaintFilter);

        bool found = false;
        cout << "Patients with " << complaintFilter << ':' << '\n';
        for (const Patient &patient : patients)
        {
            for (const string &complaint : patient.getComplaints())
            {
                if (complaint == complaintFilter)
                {
                    cout << patient << '\n';

                    found = true;

                    break;
                }
            }
        }

        if (!found)
        {
            cout << "No patients with " << complaintFilter << '!' << '\n';
        }
    }
    catch (const exception &error)
    {
        cout << "Error: " << error.what() << '\n';
    }
}
