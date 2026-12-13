#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Song
{
private:
    string title;
    string genre;
    vector<string> artists;

public:
    Song(const string &title, const string &genre, const vector<string> &artists)
        : title(title), genre(genre), artists(artists)
    {
    }

    virtual void print(ostream &out) const
    {
        out << "Title: " << title << '\n';
        out << "Genre: " << genre << '\n';
        out << "Artists:" << '\n';
        for (const string &artist : artists)
        {
            out << artist << '\n';
        }
    }

    friend ostream &operator<<(ostream &out, const Song &song)
    {
        song.print(out);

        return out;
    }

    virtual ~Song() = default;
};

class SingleSong : public Song
{
private:
    string releaseDate;

public:
    SingleSong(const string &title, const string &genre, const vector<string> &artists, const string &releaseDate)
        : Song(title, genre, artists), releaseDate(releaseDate)
    {
    }

    string getReleaseDate() const
    {
        return releaseDate;
    }

    void print(ostream &out) const override
    {
        Song::print(out);
        out << "Release Date (dd/mm/yyyy): " << releaseDate << '\n';
    }
};

class AlbumSong : public Song
{
private:
    string albumName;

public:
    AlbumSong(const string &title, const string &genre, const vector<string> &artists, const string &albumName)
        : Song(title, genre, artists), albumName(albumName)
    {
    }

    string getAlbumName() const
    {
        return albumName;
    }

    void print(ostream &out) const override
    {
        Song::print(out);
        out << "Album Name: " << albumName << '\n';
    }
};

int main()
{
    vector<Song *> songs = {
        new SingleSong("Song1", "Pop", {"Artist1", "Artist2", "Artist3"}, "12/12/2112"),
        new AlbumSong("Song2", "Jazz", {"Artist1", "Artist2", "Artist3"}, "Album1")};

    for (Song *song : songs)
    {
        cout << *song << '\n';
    }

    int criteria;
    cout << "Search for a song by 1 - release date or 2 - album name: ";
    cin >> criteria;

    string criterion;
    if (criteria == 1)
    {
        cout << "Enter release date: ";
        cin >> criterion;
    }
    else if (criteria == 2)
    {
        cout << "Enter album name: ";
        cin >> criterion;
    }

    bool found = false;

    if (criteria == 1 || criteria == 2)
    {
        for (Song *song : songs)
        {
            if (criteria == 1)
            {
                SingleSong *single = dynamic_cast<SingleSong *>(song);

                if (single != nullptr && single->getReleaseDate() == criterion)
                {
                    cout << *single << '\n';

                    found = true;
                }
            }
            else
            {
                AlbumSong *album = dynamic_cast<AlbumSong *>(song);

                if (album != nullptr && album->getAlbumName() == criterion)
                {
                    cout << *album << '\n';

                    found = true;
                }
            }
        }

        if (!found)
        {
            cout << "No songs found!" << '\n';
        }
    }
    else
    {
        cout << "Invalid choice!" << '\n';
    }

    for (Song *song : songs)
    {
        delete song;
    }

    return 0;
}