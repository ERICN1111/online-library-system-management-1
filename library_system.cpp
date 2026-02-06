#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* =======================
   BOOK CLASS
   ======================= */
class Book {
private:
    int id;
    string title;
    string author;
    bool isAvailable;

public:
    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        isAvailable = true;
    }

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool available() const { return isAvailable; }

    void borrowBook() { isAvailable = false; }
    void returnBook() { isAvailable = true; }

    void display() const {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Status: " << (isAvailable ? "Available" : "Borrowed") << endl;
    }
};

/* =======================
   USER CLASS
   ======================= */
class User {
private:
    int userId;
    string name;
    vector<int> borrowedBooks;

public:
    User(int id, string name) {
        userId = id;
        this->name = name;
    }

    int getId() const { return userId; }
    string getName() const { return name; }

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

    bool hasBook(int bookId) const {
        for (int id : borrowedBooks)
            if (id == bookId) return true;
        return false;
    }

    void display() const {
        cout << "User ID: " << userId << " | Name: " << name << endl;
    }
};

/* =======================
   LIBRARY CLASS
   ======================= */
class Library {
private:
    vector<Book> books;
    vector<User> users;

    Book* findBook(int id) {
        for (auto &book : books)
            if (book.getId() == id)
                return &book;
        return nullptr;
    }

    User* findUser(int id) {
        for (auto &user : users)
            if (user.getId() == id)
                return &user;
        return nullptr;
    }

public:
    void addBook(Book book) {
        books.push_back(book);
        cout << "Book added successfully.\n";
    }

    void removeBook(int id) {
        for (int i = 0; i < books.size(); i++) {
            if (books[i].getId() == id) {
                books.erase(books.begin() + i);
                cout << "Book removed successfully.\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void addUser(User user) {
        users.push_back(user);
        cout << "User added successfully.\n";
    }

    void searchByTitle(string title) const {
        cout << "\nSearch Results:\n";
        for (const auto &book : books) {
            if (book.getTitle().find(title) != string::npos)
                book.display();
        }
    }

    void displayAllBooks() const {
        cout << "\nLibrary Books:\n";
        for (const auto &book : books)
            book.display();
    }

    void borrowBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (!book || !user) {
            cout << "User or Book not found.\n";
            return;
        }

        if (!book->available()) {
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

        if (!book || !user) {
            cout << "User or Book not found.\n";
            return;
        }

        if (!user->hasBook(bookId)) {
            cout << "This user did not borrow this book.\n";
            return;
        }

        book->returnBook();
        user->returnBook(bookId);
        cout << "Book returned successfully.\n";
    }
};

/* =======================
   TEST CASES (MAIN)
   ======================= */
int main() {
    Library library;

    // Add books
    library.addBook(Book(1, "C++ Programming", "Bjarne Stroustrup"));
    library.addBook(Book(2, "Data Structures", "Mark Weiss"));
    library.addBook(Book(3, "Operating Systems", "Silberschatz"));

    // Add users
    library.addUser(User(101, "Eric"));
    library.addUser(User(102, "Mary"));

    // Display books
    library.displayAllBooks();

    // Search test
    library.searchByTitle("Data");

    // Borrow book
    library.borrowBook(101, 2);

    // Try borrowing same book again (negative test)
    library.borrowBook(102, 2);

    // Return book
    library.returnBook(101, 2);

    // Try returning again (negative test)
    library.returnBook(101, 2);

    // Remove book
    library.removeBook(3);

    // Display again
    library.displayAllBooks();

    return 0;
}
