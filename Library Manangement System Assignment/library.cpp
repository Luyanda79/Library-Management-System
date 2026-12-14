#include "library.h"
#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

// Definition of the parallel array declared as extern in library.h
int borrowCount[MAX_BOOKS] = { 0 };

// =========================================================================
// FUNCTION DEFINITIONS
// =========================================================================
void newLibrary(BOOK books[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "\nEnter details for book " << (i + 1) << ":\n";
        cout << "ISBN: ";
        getline(cin, books[i].isbn);
        cout << "Title: ";
        getline(cin, books[i].title);
        cout << "Author: ";
        getline(cin, books[i].author);
        cout << "Year: ";
        cin >> books[i].year;
        cin.ignore();
        books[i].isBorrowed = false;
        borrowCount[i] = 0;
    }
}

void viewLibrary(BOOK books[], int size) {
    if (size == 0) {
        cout << "The library is empty.\n";
        return;
    }

    cout << left
        << setw(5) << "No."
        << setw(15) << "ISBN"
        << setw(30) << "Title"
        << setw(20) << "Author"
        << setw(8) << "Year"
        << setw(12) << "Status"
        << setw(10) << "Borrowed Count" << "\n";
    cout << string(100, '-') << "\n";

    for (int i = 0; i < size; i++) {
        cout << left
            << setw(5) << (i + 1)
            << setw(15) << books[i].isbn
            << setw(30) << books[i].title
            << setw(20) << books[i].author
            << setw(8) << books[i].year
            << setw(12) << (books[i].isBorrowed ? "Borrowed" : "Available")
            << setw(10) << borrowCount[i] << "\n";
    }
}

void swapBooks(BOOK& a, BOOK& b) {
    BOOK temp = a;
    a = b;
    b = temp;
}

int getIndexOfLarge(BOOK library[], int start, int end) {
    if (start >= end) return -1;

    int maxIdx = start;
    for (int i = start + 1; i < end; i++) {
        if (library[i].year > library[maxIdx].year) {
            maxIdx = i;
        }
    }
    return maxIdx;
}

int getIndexOfSmall(BOOK library[], int start, int end) {
    if (start >= end) return -1;

    int minIdx = start;
    for (int i = start + 1; i < end; i++) {
        if (library[i].year < library[minIdx].year) {
            minIdx = i;
        }
    }
    return minIdx;
}


void sortByYearDescending(BOOK library[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int maxIdx = getIndexOfLarge(library, i, size);
        if (maxIdx != -1 && maxIdx != i) {
            swapBooks(library[i], library[maxIdx]);

            // Keep parallel array synchronized
            int tempCount = borrowCount[i];
            borrowCount[i] = borrowCount[maxIdx];
            borrowCount[maxIdx] = tempCount;
        }
    }
}

//ASCII 
// A < E = true


void sortByTitleAscending(BOOK library[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < size; j++) {
            if (library[j].title < library[minIdx].title) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapBooks(library[i], library[minIdx]);

            // Keep parallel array synchronized
            int tempCount = borrowCount[i];
            borrowCount[i] = borrowCount[minIdx];
            borrowCount[minIdx] = tempCount;
        }
    }
}

bool addBook(BOOK library[], int& size, int capacity) {
    if (size >= capacity) {
        return false;
    }

    string isbn;
    cout << "Enter ISBN: ";
    getline(cin, isbn);

    // Duplicate ISBN Protection (Additional Task 2)
    if (searchByISBN(library, size, isbn) != -1) {
        cout << "Error: A book with this ISBN already exists.\n";
        return false;
    }

    library[size].isbn = isbn;
    cout << "Enter Title: ";
    getline(cin, library[size].title);
    cout << "Enter Author: ";
    getline(cin, library[size].author);
    cout << "Enter Year: ";
    cin >> library[size].year;
    cin.ignore();

    library[size].isBorrowed = false;
    borrowCount[size] = 0;
    size++;

    return true;
}

bool deleteBook(BOOK library[], int& size, string isbn) {
    int idx = searchByISBN(library, size, isbn);
    if (idx == -1) {
        return false;
    }

    for (int i = idx; i < size - 1; i++) {
        library[i] = library[i + 1];
        borrowCount[i] = borrowCount[i + 1];
    }

    size--;
    return true;
}

bool updateBook(BOOK library[], int size, string isbn) {
    int idx = searchByISBN(library, size, isbn);
    if (idx == -1) {
        return false;
    }

    cout << "Enter new Title: ";
    getline(cin, library[idx].title);
    cout << "Enter new Author: ";
    getline(cin, library[idx].author);
    cout << "Enter new Year: ";
    cin >> library[idx].year;
    cin.ignore();

    return true;
}

bool borrowBook(BOOK library[], int size, string isbn) {
    int idx = searchByISBN(library, size, isbn);
    if (idx != -1 && !library[idx].isBorrowed) {
        library[idx].isBorrowed = true;
        borrowCount[idx]++;
        return true;
    }
    return false;
}

bool returnBook(BOOK library[], int size, string isbn) {
    int idx = searchByISBN(library, size, isbn);
    if (idx != -1 && library[idx].isBorrowed) {
        library[idx].isBorrowed = false;
        return true;
    }
    return false;
}

int searchByISBN(BOOK library[], int size, string isbn) {
    for (int i = 0; i < size; i++) {
        if (library[i].isbn == isbn) {
            return i;
        }
    }
    return -1;
}
// ? => ternary operator
// condition ? {will execute if true}  : {will execute if false}

void searchByAuthor(BOOK library[], int size, string author) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (library[i].author == author) {
            cout << "Found: " << library[i].title << " (" << library[i].year << ") - "
                << (library[i].isBorrowed ? "Borrowed" : "Available") << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No books found by this author.\n";
    }
}



// to lower helper function
string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]); //this one is from the cctype
    }

    return s;
}

void searchByTitle(BOOK library[], int size, string substring) {
    bool found = false;
    string lowerSearch = toLower(substring);

    for (int i = 0; i < size; i++) {
        string lowerTitle = toLower(library[i].title);

        if (lowerTitle.find(lowerSearch) != string::npos) {
            cout << "Found: " << library[i].title << " by " << library[i].author
                << " (" << library[i].year << ")\n";
           
            found = true;
        }
    }

    if (!found) {
        cout << "No books found with this title substring.\n";
    }
}

void searchByYearRange(BOOK library[], int size, int startYear, int endYear) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (library[i].year >= startYear && library[i].year <= endYear) {
            cout << "Found: " << library[i].title << " by " << library[i].author
                << " (" << library[i].year << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No books found in this year range.\n";
    }
}

void listBorrowedBooks(BOOK library[], int size) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (library[i].isBorrowed) {
            cout << library[i].title << " by " << library[i].author << " (ISBN: " << library[i].isbn << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No books are currently borrowed.\n";
    }
}

void libraryStatistics(BOOK library[], int size) {
    if (size == 0) {
        cout << "No books to analyse.\n";
        return;
    }

    int oldestIdx = getIndexOfSmall(library, 0, size);
    int newestIdx = getIndexOfLarge(library, 0, size);
    double avgYear = averageYear(library, size);

    int currentlyBorrowed = 0;
    for (int i = 0; i < size; i++) {
        if (library[i].isBorrowed) {
            currentlyBorrowed++;
        }
    }

    cout << "===== LIBRARY STATISTICS =====\n";
    cout << "Oldest book : " << library[oldestIdx].title << " (" << library[oldestIdx].year << ")\n";
    cout << "Newest book : " << library[newestIdx].title << " (" << library[newestIdx].year << ")\n";
    cout << fixed << setprecision(2);
    cout << "Average year : " << avgYear << "\n";
    cout << "Total books : " << size << "\n";
    cout << "Currently borrowed: " << currentlyBorrowed << "\n";
}

int countBooksInDecade(BOOK library[], int size, int decadeStart) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (library[i].year >= decadeStart && library[i].year <= decadeStart + 9) {
            count++;
        }
    }
    return count;
}

void decadeReport(BOOK library[], int size) {
    cout << "===== DECADE REPORT =====\n";
    for (int decadeStart = 1800; decadeStart <= 2090; decadeStart += 10) {
        int count = countBooksInDecade(library, size, decadeStart);
        if (count > 0) {
            cout << decadeStart << " - " << (decadeStart + 9) << " : " << count << "\n";
        }
    }
}

void authorReport(BOOK library[], int size) {
    if (size == 0) {
        cout << "No books to analyse.\n";
        return;
    }

    string authors[MAX_BOOKS];
    int counts[MAX_BOOKS];
    int uniqueCount = 0;

    for (int i = 0; i < size; i++) {
        string currentAuthor = library[i].author;
        bool exists = false;

        for (int j = 0; j < uniqueCount; j++) {
            if (authors[j] == currentAuthor) {
                counts[j]++;
                exists = true;
                break;
            }
        }

        if (!exists) {
            authors[uniqueCount] = currentAuthor;
            counts[uniqueCount] = 1;
            uniqueCount++;
        }
    }

    // Sort unique authors alphabetically (Selection Sort)
    for (int i = 0; i < uniqueCount - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < uniqueCount; j++) {
            if (authors[j] < authors[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            string tempAuthor = authors[i];
            authors[i] = authors[minIdx];
            authors[minIdx] = tempAuthor;

            int tempCount = counts[i];
            counts[i] = counts[minIdx];
            counts[minIdx] = tempCount;
        }
    }

    cout << "===== AUTHOR REPORT =====\n";
    for (int i = 0; i < uniqueCount; i++) {
        cout << authors[i] << " " << counts[i] << " book(s)\n";
    }
}

double averageYear(BOOK library[], int size) {
    if (size == 0) return 0.0;

    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += library[i].year;
    }
    return sum / size;
}

// =========================================================================
// ADDITIONAL TASK FUNCTIONS
// =========================================================================

void sortByAuthorThenTitle(BOOK library[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < size; j++) {
            if (library[j].author < library[minIdx].author) {
                minIdx = j;
            }
            else if (library[j].author == library[minIdx].author && library[j].title < library[minIdx].title) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapBooks(library[i], library[minIdx]);

            // Keep parallel array synchronized
            int tempCount = borrowCount[i];
            borrowCount[i] = borrowCount[minIdx];
            borrowCount[minIdx] = tempCount;
        }
    }
}

void listTopNNewest(BOOK library[], int size, int n) {
    if (size == 0) {
        cout << "The library is empty.\n";
        return;
    }

    // Copy array to preserve original order
    BOOK tempLibrary[MAX_BOOKS];
    for (int i = 0; i < size; i++) {
        tempLibrary[i] = library[i];
    }

    // Sort copy by year descending
    sortByYearDescending(tempLibrary, size);

    int limit = (n < size) ? n : size;
    cout << "\n===== TOP " << limit << " NEWEST BOOKS =====\n";
    for (int i = 0; i < limit; i++) {
        cout << (i + 1) << ". " << tempLibrary[i].title << " (" << tempLibrary[i].year
            << ") by " << tempLibrary[i].author << "\n";
    }
}