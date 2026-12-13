#include <iostream>
#include <string>

using namespace std;

class Reader
{
private:
    string name;
    string id;

public:
    Reader(const string &name, const string &id)
        : name(name), id(id)
    {
    }

    virtual void print(ostream &out) const
    {
        out << "---Reader---" << '\n';
        out << "Name: " << name << '\n';
        out << "Number: " << id << '\n';
    }

    friend ostream &operator<<(ostream &out, const Reader &reader)
    {
        reader.print(out);

        return out;
    }
};

class Library : public Reader
{
private:
    string bookName;
    bool isAvailable;

public:
    Library(const string &name, const string &id, const string &bookName, bool status)
        : Reader(name, id), bookName(bookName), isAvailable(status)
    {
    }

    string getBookName() const
    {
        return bookName;
    }

    bool takeBook()
    {
        if (!isAvailable)
        {
            return false;
        }

        isAvailable = false;

        return true;
    }

    bool isBookAvailable() const
    {
        return isAvailable;
    }

    void print(ostream &out) const override
    {
        Reader::print(out);

        out << "Book: " << bookName << '\n';
        out << "- Status: ";
        if (isAvailable)
        {
            out << "available" << '\n';
        }
        else
        {
            out << "not available" << '\n';
        }
    }
};

int main()
{
    Library books[] = {
        Library("Ivan", "101", "Pod igoto", true),
        Library("Peter", "102", "Nemili-nedragi", false),
        Library("Georgi", "103", "Bai Ganyo", true),
        Library("Nikolay", "104", "Tyutyun", false),
        Library("Dimitar", "105", "Zhelezniyat svetilnik", true)};

    for (const Library &book : books)
    {
        cout << book << '\n';
    }

    int availableBooks = 0;
    cout << "Available books:" << '\n';
    for (const Library &book : books)
    {
        if (book.isBookAvailable())
        {
            availableBooks++;

            cout << '-' << book.getBookName() << '\n';
        }
    }

    if (availableBooks < 2)
    {
        cout << "Not enough available books!" << '\n';
    }
    else
    {
        int takenBooks = 0;
        string bookName;
        while (takenBooks < 2 && availableBooks > 1)
        {
            cout << '\n'
                 << "Which book would you like to take: ";
            getline(cin, bookName);

            bool foundBook = false;

            for (Library &book : books)
            {
                if (book.getBookName() == bookName)
                {
                    foundBook = true;

                    if (book.takeBook())
                    {
                        takenBooks++;

                        cout << "Book " << book.getBookName() << " taken successfully!" << '\n';
                    }
                    else
                    {
                        cout << "Book is already taken!" << '\n';
                    }

                    break;
                }
            }

            if (!foundBook)
            {
                cout << "Book does not exist!" << '\n';
            }
        }

        cout << '\n'
             << "Books after borrowing:" << '\n';
        for (const Library &book : books)
        {
            cout << book << '\n';
        }
    }
}
