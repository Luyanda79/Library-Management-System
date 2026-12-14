#include "library.h"
#include <iostream>
#include <string>

using namespace std;

int main() {

	BOOK library[MAX_BOOKS];

	int size = 0;

	int choice;

	string isbn, author, title;

	int startYear, endYear;

	do {

		cout << " \n ===== LIBRARY MENU =====\n ";

		cout << " 1. Add a book \n ";
		cout << " 2. Delete a book \n ";
		cout << " 3. Search by ISBN \n ";
		cout << " 4. Search by Author \n ";
		cout << " 5. Search by Title \n ";
		cout << " 6. Search by Year Range \n ";
		cout << " 7. Update a book \n ";
		cout << " 8. Borrow a book \n ";
		cout << " 9. Return a book \n ";
		cout << " 10. List borrowed books \n ";
		cout << " 11. View all books \n ";
		cout << " 12. Sort by year ( descending ) \n ";
		cout << " 13. Sort by title ( ascending ) \n ";
		cout << " 14. Show library statistics \n ";
		cout << " 15. Decade report \n ";
		cout << " 16. Author report \n ";
		cout << " 17. Exit \n ";
		cout << " Enter your choice : ";
		cin >> choice;

		cin.ignore();

		switch (choice) {
		case 1:
			if (addBook(library, size, MAX_BOOKS))
				cout << " Book added successfully .\n ";
			else
				cout << " Library is full . Cannot add book .\n ";
			break;
		case 2:
			cout << " Enter ISBN to delete : ";
			getline(cin, isbn);
			cout << (deleteBook(library, size, isbn) ? " Book deleted .\n " : " Book not found .\n ");
			break;
		case 3: {
			cout << " Enter ISBN to search : ";
			getline(cin, isbn);
			int idx = searchByISBN(library, size, isbn);
			if (idx != -1)
				cout << " Found : " << library[idx].title << " by " << library[idx].author << " ( " << library[idx].year << " ) \n ";

			else
				cout << " Book not found . \n ";
			break;
		}
		case 4:
			cout << " Enter author name : ";
			getline(cin, author);
			searchByAuthor(library, size, author);
			break;
		case 5:
			cout << " Enter title substring : ";
			getline(cin, title);
			searchByTitle(library, size, title);
			break;
		case 6:
			cout << " Enter start year : ";
			cin >> startYear;
			cout << " Enter end year : ";
			cin >> endYear;
			cin.ignore();
			searchByYearRange(library, size, startYear, endYear);
			break;
		case 7:
			cout << " Enter ISBN to update : ";
			getline(cin, isbn);
			cout << (updateBook(library, size, isbn) ? "Book updated. \n" : " Book not found .\n ");
			break;
		case 8:
			cout << " Enter ISBN to borrow : ";
			getline(cin, isbn);
			cout << (borrowBook(library, size, isbn) ? " Book borrowed .\n "
				: " Cannot borrow (not found or already borrowed ).\n ");
			break;
		case 9:
			cout << " Enter ISBN to return : ";
			getline(cin, isbn);

			cout << (returnBook(library, size, isbn) ? " Book returned.\n"
				: " Cannot return (not found or not borrowed ). \n");
			break;
		case 10:
			listBorrowedBooks(library, size);
			break;
		case 11:
			viewLibrary(library, size);
			break;
		case 12:
			sortByYearDescending(library, size);
			cout << " Library sorted by year ( descending ) . \n ";
			break;
		case 13:
			sortByTitleAscending(library, size);
			cout << " Library sorted by title ( ascending ) . \n ";
			break;
		case 14:
			libraryStatistics(library, size);
			break;
		case 15:
			decadeReport(library, size);
			break;
		case 16:
			authorReport(library, size);
			break;
		case 17:
			cout << " Exiting ...\n";
			break;
		default:
			cout << " Invalid choice . Try again . \n ";
		}
		if (choice != 17) {
			cout << " Press Enter to continue ... ";
			cin.get();
		}
	} while (choice != 17);
	return 0;
}