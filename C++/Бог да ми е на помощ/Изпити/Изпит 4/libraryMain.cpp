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

    void takeBook()
    {
        if (isAvailable)
        {
            isAvailable = false;
            cout << "Book taken successfully!" << '\n';
        }
        else
        {
            cout << "Book is already taken!" << '\n';
        }
    }

    bool isBookAvailable() const
    {
        return isAvailable;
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
        if (book.isBookAvailable())
        {
            cout << book.getBookName() << '\n';
        }
    }
}
