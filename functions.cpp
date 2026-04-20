#include "library.h"



void viewAll() {
    Source s;
    ifstream file(FILENAME, ifstream::binary);

    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    int i = 1;
    while (file.read((char*)&s, sizeof(s))) {
        cout << "\n[ " << i++ << " ]";
        cout << "\n  Type  : ";
        if (s.type == BOOK)      cout << "Book";
        else if (s.type == JOURNAL)   cout << "Journal";
        else                          cout << "Newspaper";
        cout << "\n  Title : " << s.title;
        cout << "\n  Author: " << s.author;
        cout << "\n  Genre : " << s.genre;
        cout << "\n  Year  : " << s.year << endl;
    }

    file.close();
}


void fillTestData() {
    Source all[] = {
        { BOOK,      "The Metamorphosis",  "Franz Kafka",          "fiction", 1915 },
        { BOOK,      "The Divine Comedy",  "Dante Alighieri",      "epic",    1320 },
        { BOOK,      "The Odyssey",        "Homer",                "epic",    -800 },
        { BOOK,      "The Stranger",       "Albert Camus",         "fiction", 1942 },
        { BOOK,      "Don Quixote",        "Miguel de Cervantes",  "fiction", 1605 },
        { BOOK,      "Faust",              "Johann W. Goethe",     "drama",   1808 },
        { BOOK,      "Wings",              "Yi Sang",              "fiction", 1936 },
        { BOOK,      "Wuthering Heights",  "Emily Bronte",         "romance", 1847 },
        { JOURNAL,   "Science Weekly",     "",                     "science", 2021 },
        { JOURNAL,   "Nature",             "",                     "science", 2022 },
        { NEWSPAPER, "Daily News",         "",                     "news",    2020 },
        { NEWSPAPER, "Morning Post",       "",                     "news",    2021 },
    };

    ofstream file(FILENAME, ofstream::binary);
    for (int i = 0; i < 12; i++)
        file.write((char*)&all[i], sizeof(all[i]));
    file.close();

    cout << "Test data loaded." << endl;
}

void addSource() {
    Source s;
    int type;
    cout << "\n  Type (1 - Book, 2 - Journal, 3 - Newspaper) : "; cin >> type; cin.ignore();
    s.type = (SourceType)type;
    cout << "  Title  : "; cin.getline(s.title, 100);
    cout << "  Author : "; cin.getline(s.author, 100);
    cout << "  Genre  : "; cin.getline(s.genre, 50);
    cout << "  Year   : "; cin >> s.year; cin.ignore();

    ofstream file(FILENAME, ofstream::binary | ofstream::app);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }
    file.write((char*)&s, sizeof(s));
    file.close();
    cout << "Source added." << endl;
}

void deleteSource() {
    viewAll();
    int index;
    cout << "\n  Enter number to delete : "; cin >> index; cin.ignore();
    index--;

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    int count = 0;
    Source s;
    while (file.read((char*)&s, sizeof(s)))
        count++;
    file.clear();
    file.seekg(0);

    if (index < 0 || index >= count) {
        cout << "Invalid index." << endl;
        file.close();
        return;
    }

    Source* all = new Source[count];
    for (int i = 0; i < count; i++)
        file.read((char*)&all[i], sizeof(all[i]));
    file.close();

    ofstream out(FILENAME, ofstream::binary);
    for (int i = 0; i < count; i++)
        if (i != index)
            out.write((char*)&all[i], sizeof(all[i]));
    out.close();
    delete[] all;
    cout << "Source deleted." << endl;
}

void sortSources() {
    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    int count = 0;
    Source s;
    while (file.read((char*)&s, sizeof(s)))
        count++;
    file.clear();
    file.seekg(0);

    Source* all = new Source[count];
    for (int i = 0; i < count; i++)
        file.read((char*)&all[i], sizeof(all[i]));
    file.close();

    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (all[j].type > all[j + 1].type || (all[j].type == all[j + 1].type && strcmp(all[j].title, all[j + 1].title) > 0))
                std::swap(all[j], all[j + 1]);

    ofstream out(FILENAME, ofstream::binary);
    for (int i = 0; i < count; i++)
        out.write((char*)&all[i], sizeof(all[i]));
    out.close();
    delete[] all;
    cout << "Sorted." << endl;
}

void searchBook() {
    char author[100], title[100];
    cout << "\n  Author : "; cin.getline(author, 100);
    cout << "  Title  : "; cin.getline(title, 100);

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    Source s;
    bool found = false;
    while (file.read((char*)&s, sizeof(s))) {
        if (s.type == BOOK && strcmp(s.author, author) == 0 && strcmp(s.title, title) == 0) {
            cout << "\n  Found : " << s.title << " by " << s.author << " (" << s.year << ")" << endl;
            found = true;
        }
    }
    file.close();
    if (!found)
        cout << "  Not found." << endl;
}

void searchJournal() {
    char title[100];
    cout << "\n  Journal title : "; cin.getline(title, 100);

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    Source s;
    bool found = false;
    while (file.read((char*)&s, sizeof(s))) {
        if (s.type == JOURNAL && strcmp(s.title, title) == 0) {
            cout << "\n  Found : " << s.title << " (" << s.year << ")" << endl;
            found = true;
        }
    }
    file.close();
    if (!found)
        cout << "  Not found." << endl;
}

void filterByAuthor() {
    char author[100];
    cout << "\n  Author : "; cin.getline(author, 100);

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    Source s;
    bool found = false;
    int i = 1;
    while (file.read((char*)&s, sizeof(s))) {
        if (s.type == BOOK && strcmp(s.author, author) == 0) {
            cout << "\n[ " << i++ << " ]";
            cout << "\n  Title : " << s.title;
            cout << "\n  Genre : " << s.genre;
            cout << "\n  Year  : " << s.year << endl;
            found = true;
        }
    }
    file.close();
    if (!found)
        cout << "  No books found by this author." << endl;
}

void filterByGenre() {
    char genre[50];
    cout << "\n  Genre : "; cin.getline(genre, 50);

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    Source s;
    bool found = false;
    int i = 1;
    while (file.read((char*)&s, sizeof(s))) {
        if (s.type == BOOK && strcmp(s.genre, genre) == 0) {
            cout << "\n[ " << i++ << " ]";
            cout << "\n  Title  : " << s.title;
            cout << "\n  Author : " << s.author;
            cout << "\n  Year   : " << s.year << endl;
            found = true;
        }
    }
    file.close();
    if (!found)
        cout << "  No books found in this genre." << endl;
}

void filterJournalsByYear() {
    char title[100];
    int year;
    cout << "\n  Journal title : "; cin.getline(title, 100);
    cout << "  Year          : "; cin >> year; cin.ignore();

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    Source s;
    bool found = false;
    int i = 1;
    while (file.read((char*)&s, sizeof(s))) {
        if (s.type == JOURNAL && strcmp(s.title, title) == 0 && s.year == year) {
            cout << "\n[ " << i++ << " ]";
            cout << "\n  Title : " << s.title;
            cout << "\n  Year  : " << s.year << endl;
            found = true;
        }
    }
    file.close();
    if (!found)
        cout << "  No journals found." << endl;
}

void countByGenre() {
    char genre[50];
    cout << "\n  Genre : "; cin.getline(genre, 50);

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    Source s;
    int count = 0;
    while (file.read((char*)&s, sizeof(s)))
        if (s.type == BOOK && strcmp(s.genre, genre) == 0)
            count++;
    file.close();
    cout << "  Books in genre '" << genre << "' : " << count << endl;
}

void deleteNewspapersByYear() {
    int year;
    cout << "\n  Year : "; cin >> year; cin.ignore();

    ifstream file(FILENAME, ifstream::binary);
    if (!file.is_open()) {
        cout << "File not found." << endl;
        return;
    }

    int count = 0;
    Source s;
    while (file.read((char*)&s, sizeof(s)))
        count++;
    file.clear();
    file.seekg(0);

    Source* all = new Source[count];
    for (int i = 0; i < count; i++)
        file.read((char*)&all[i], sizeof(all[i]));
    file.close();

    ofstream out(FILENAME, ofstream::binary);
    int deleted = 0;
    for (int i = 0; i < count; i++) {
        if (all[i].type == NEWSPAPER && all[i].year == year)
            deleted++;
        else
            out.write((char*)&all[i], sizeof(all[i]));
    }
    out.close();
    delete[] all;
    cout << "  Deleted " << deleted << " newspaper(s) from " << year << "." << endl;
}