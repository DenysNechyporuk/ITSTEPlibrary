#include "library.h"

void main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n==================================MENU========================================" << endl;
        cout << "  1.  View all" << endl;
        cout << "  2.  Add source" << endl;
        cout << "  3.  Delete source" << endl;
        cout << "  4.  Sort (by type and title)" << endl;
        cout << "  5.  Search book (author + title)" << endl;
        cout << "  6.  Search journal (title)" << endl;
        cout << "  7.  Filter books by author" << endl;
        cout << "  8.  Filter books by genre" << endl;
        cout << "  9.  Filter journals by year and title" << endl;
        cout << "  10. Count books by genre" << endl;
        cout << "  11. Delete newspapers by year" << endl;
        cout << "  12. Load test data" << endl;
        cout << "  0.  Exit" << endl;
        cout << "  Enter choice :: "; cin >> choice; cin.ignore();

        switch (choice) {
        case 1:  viewAll();                break;
        case 2:  addSource();             break;
        case 3:  deleteSource();          break;
        case 4:  sortSources();           break;
        case 5:  searchBook();            break;
        case 6:  searchJournal();         break;
        case 7:  filterByAuthor();        break;
        case 8:  filterByGenre();         break;
        case 9:  filterJournalsByYear();  break;
        case 10: countByGenre();          break;
        case 11: deleteNewspapersByYear(); break;
        case 12: fillTestData();          break;
        case 0:  break;
        default: cout << "  Invalid choice." << endl; break;
        }
    }
}