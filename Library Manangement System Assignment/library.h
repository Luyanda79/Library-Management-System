#ifndef LIBRARY_H
#define LIBRARY_H
#include <string>

using namespace std;

const int MAX_BOOKS = 100;
const int NUM_DECADES = 20; // supports years 1800 -2099

struct BOOK {
	string isbn;
	string title;
	string author;
	int year;
	bool isBorrowed; // tracks whether a book is currently borrowed
};

// ---------- Core library operations ----------
void newLibrary(BOOK books[], int size);
void viewLibrary(BOOK books[], int size);
void swapBooks(BOOK& a, BOOK& b);
int getIndexOfLarge(BOOK library[], int start, int end);
int getIndexOfSmall(BOOK library[], int start, int end);
void sortByYearDescending(BOOK library[], int size);
void sortByTitleAscending(BOOK library[], int size);

// ---------- Add / delete / update ----------

bool addBook(BOOK library[], int& size, int capacity);
bool deleteBook(BOOK library[], int& size, string isbn);
bool updateBook(BOOK library[], int size, string isbn);
bool borrowBook(BOOK library[], int size, string isbn);
bool returnBook(BOOK library[], int size, string isbn);

// ---------- Search ----------

int searchByISBN(BOOK library[], int size, string isbn);
void searchByAuthor(BOOK library[], int size, string author);
void searchByTitle(BOOK library[], int size, string substring);
void searchByYearRange(BOOK library[], int size, int startYear, int endYear);
void listBorrowedBooks(BOOK library[], int size);
// ---------- Statistics ----------
void libraryStatistics(BOOK library[], int size);
void decadeReport(BOOK library[], int size);
void authorReport(BOOK library[], int size);
double averageYear(BOOK library[], int size);

int countBooksInDecade(BOOK library[], int size, int decadeStart);

# endif

