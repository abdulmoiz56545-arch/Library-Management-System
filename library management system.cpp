#include <iostream>
#include <fstream>
#include <string>
using namespace std;

#define FINE_PER_DAY 50

const int MAX_BKS = 100;
const int DUE_DAYS = 14;

struct Book {
    int id;
    string title;
    string auth;
    bool issued;
    int days;
};

Book lib[MAX_BKS];
int cnt = 0;

void loadBks() {
    ifstream fin("books.txt");
    if (!fin) {
        return;
    }

    cnt = 0;
    while (cnt < MAX_BKS && fin >> lib[cnt].id) {
        fin.ignore();
        getline(fin, lib[cnt].title);
        getline(fin, lib[cnt].auth);
        fin >> lib[cnt].issued;
        fin >> lib[cnt].days;
        cnt++;
    }
    fin.close();
}

void saveBks() {
    ofstream fout("books.txt");
    for (int i = 0; i < cnt; i++) {
        fout << lib[i].id << "\n";
        fout << lib[i].title << "\n";
        fout << lib[i].auth << "\n";
        fout << lib[i].issued << "\n";
        fout << lib[i].days << "\n";
    }
    fout.close();
}

void addBk() {
    if (cnt >= MAX_BKS) {
        cout << "Library is full.\n";
        return;
    }

    int newId;
    cout << "Enter book ID: ";
    cin >> newId;

    for (int i = 0; i < cnt; i++) {
        if (lib[i].id == newId) {
            cout << "Book ID already exists.\n";
            return;
        }
    }

    lib[cnt].id = newId;
    cin.ignore();
    cout << "Enter book title: ";
    getline(cin, lib[cnt].title);
    cout << "Enter author name: ";
    getline(cin, lib[cnt].auth);
    lib[cnt].issued = false;
    lib[cnt].days = 0;

    cnt++;
    saveBks();
    cout << "Book added.\n";
}

void srchBk() {
    int tid;
    int found = 0;

    cout << "Enter book ID to search: ";
    cin >> tid;

    for (int i = 0; i < cnt; i++) {
        if (lib[i].id == tid) {
            cout << "ID: " << lib[i].id << "\n";
            cout << "Title: " << lib[i].title << "\n";
            cout << "Author: " << lib[i].auth << "\n";
            if (lib[i].issued == true) {
                cout << "Status: Issued (" << lib[i].days << " days)\n";
            }
            else {
                cout << "Status: Available\n";
            }
            found = 1;
            break;
        }
    }

    if (found == 0) {
        cout << "Book not found.\n";
    }
}

void dispBks() {
    if (cnt == 0) {
        cout << "No books in library.\n";
        return;
    }

    cout << "\n--- All Books ---\n";
    for (int i = 0; i < cnt; i++) {
        cout << i + 1 << ". ID: " << lib[i].id
            << " | Title: " << lib[i].title
            << " | Author: " << lib[i].auth << " | ";
        if (lib[i].issued == true) {
            cout << "Issued (" << lib[i].days << " days)\n";
        }
        else {
            cout << "Available\n";
        }
    }
}

void issBk() {
    int tid;
    int found = 0;

    cout << "Enter book ID to issue: ";
    cin >> tid;

    for (int i = 0; i < cnt; i++) {
        if (lib[i].id == tid) {
            found = 1;
            if (lib[i].issued == true) {
                cout << "Book is already issued.\n";
            }
            else {
                int d;
                cout << "Enter number of days for issue: ";
                cin >> d;
                if (d < 0) {
                    cout << "Days cannot be negative.\n";
                }
                else {
                    lib[i].issued = true;
                    lib[i].days = d;
                    saveBks();
                    cout << "Book issued.\n";
                }
            }
            break;
        }
    }

    if (found == 0) {
        cout << "Book not found.\n";
    }
}

void retBk() {
    int tid;
    int found = 0;

    cout << "Enter book ID to return: ";
    cin >> tid;

    for (int i = 0; i < cnt; i++) {
        if (lib[i].id == tid) {
            found = 1;
            if (lib[i].issued == false) {
                cout << "Book is not issued right now.\n";
            }
            else {
                int retDays;
                cout << "Enter actual days kept: ";
                cin >> retDays;

                int extraDays = retDays - DUE_DAYS;
                if (extraDays > 0) {
                    int fine = extraDays * FINE_PER_DAY;
                    cout << "Late by " << extraDays << " days. Fine: " << fine << "\n";
                }
                else {
                    cout << "Returned on time. No fine.\n";
                }

                lib[i].issued = false;
                lib[i].days = 0;
                saveBks();
            }
            break;
        }
    }

    if (found == 0) {
        cout << "Book not found.\n";
    }
}

int main() {
    loadBks();
    int ch;

    do {
        cout << "\n==== Library Management System ====\n";
        cout << "1. Add a Book\n";
        cout << "2. Search for a Book\n";
        cout << "3. Display All Books\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
        case 1:
            addBk();
            break;
        case 2:
            srchBk();
            break;
        case 3:
            dispBks();
            break;
        case 4:
            issBk();
            break;
        case 5:
            retBk();
            break;
        case 6:
            saveBks();
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (ch != 6);

    return 0;
}