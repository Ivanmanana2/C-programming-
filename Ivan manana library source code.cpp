#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* ===================== BOOK CLASS ===================== */
class Book {
private:
    int id;
    string title;
    string author;
    bool isBorrowed;

public:
    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        this->isBorrowed = false;
    }

    int getId() { return id; }
    string getTitle() { return title; }
    string getAuthor() { return author; }
    bool getStatus() { return isBorrowed; }

    void borrowBook() { isBorrowed = true; }
    void returnBook() { isBorrowed = false; }

    void display() {
        cout << "ID: " << id
             << ", Title: " << title
             << ", Author: " << author
             << ", Status: " << (isBorrowed ? "Borrowed" : "Available")
             << endl;
    }
};

/* ===================== USER CLASS ===================== */
class User {
private:
    int userId;
    string name;
    vector<int> borrowedBooks;

public:
    User(int id, string name) {
        this->userId = id;
        this->name = name;
    }

    int getUserId() { return userId; }
    string getName() { return name; }

    void borrowBook(int bookId) {
        borrowedBooks.push_back(bookId);
    }

    void returnBook(int bookId) {
        for (int i = 0; i < borrowedBooks.size(); i++) {
            if (borrowedBooks[i] == bookId) {
                borrowedBooks.erase(borrowedBooks.begin() + i);
                break;
            }
        }
    }

    bool hasBook(int bookId) {
        for (int id : borrowedBooks)
            if (id == bookId) return true;
        return false;
    }
};

/* ===================== LIBRARY CLASS ===================== */
class Library {
private:
    vector<Book> books;
    vector<User> users;

public:
    void addBook(Book book) {
        books.push_back(book);
    }

    void addUser(User user) {
        users.push_back(user);
    }

    void displayBooks() {
        for (Book &b : books)
            b.display();
    }

    Book* findBook(int id) {
        for (auto &b : books)
            if (b.getId() == id)
                return &b;
        return nullptr;
    }

    User* findUser(int id) {
        for (auto &u : users)
            if (u.getUserId() == id)
                return &u;
        return nullptr;
    }

    void borrowBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (!book || !user) {
            cout << "User or Book not found.\n";
            return;
        }

        if (book->getStatus()) {
            cout << "Book already borrowed.\n";
            return;
        }

        book->borrowBook();
        user->borrowBook(bookId);
        cout << "Book borrowed successfully.\n";
    }

    void returnBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (!book || !user || !user->hasBook(bookId)) {
            cout << "Invalid return operation.\n";
            return;
        }

        book->returnBook();
        user->returnBook(bookId);
        cout << "Book returned successfully.\n";
    }
};

/* ===================== MAIN FUNCTION ===================== */
int main() {
    Library library;

    library.addBook(Book(1, "C++ Programming", "Bjarne Stroustrup"));
    library.addBook(Book(2, "Clean Code", "Robert C. Martin"));

    library.addUser(User(101, "Alice"));
    library.addUser(User(102, "Bob"));

    cout << "\nAvailable Books:\n";
    library.displayBooks();

    cout << "\nBorrowing Book ID 1 by User 101:\n";
    library.borrowBook(101, 1);

    cout << "\nAttempting to Borrow Same Book Again:\n";
    library.borrowBook(102, 1);

    cout << "\nReturning Book ID 1 by User 101:\n";
    library.returnBook(101, 1);

    cout << "\nFinal Book List:\n";
    library.displayBooks();

    return 0;
}
    