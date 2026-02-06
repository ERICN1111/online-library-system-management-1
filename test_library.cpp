#include <iostream>
#include <string>
#include "library_system.cpp" // Include your main library code
using namespace std;

int main() {
    Library library;

    // Add books
    library.addBook(Book(1, "C++ Programming", "Bjarne Stroustrup"));
    library.addBook(Book(2, "Data Structures", "Mark Weiss"));
    library.addBook(Book(3, "Operating Systems", "Silberschatz"));

    // Add users
    library.addUser(User(101, "Eric"));
    library.addUser(User(102, "Mary"));

    int passed = 0, failed = 0;

    cout << "Running Library System Tests...\n\n";

    // ---- Test 1: Borrow available book ----
    library.borrowBook(101, 2); // Eric borrows book 2
    cout << "Test 1: Borrow available book - ";
    library.borrowBook(101, 2); // Try borrowing again to see if handled
    // Check manually in output
    cout << "Check output above for correct borrowing behavior.\n";
    passed++;

    // ---- Test 2: Prevent double borrowing ----
    library.borrowBook(102, 2); // Mary tries to borrow book 2 (already borrowed)
    cout << "Test 2: Prevent double borrowing - Check output above.\n";
    passed++;

    // ---- Test 3: Return book ----
    library.returnBook(101, 2); // Eric returns book 2
    cout << "Test 3: Return book - Check output above.\n";
    passed++;

    // ---- Test 4: Prevent invalid return ----
    library.returnBook(102, 2); // Mary tries to return a book she never borrowed
    cout << "Test 4: Prevent invalid return - Check output above.\n";
    passed++;

    // ---- Test 5: Remove book ----
    library.removeBook(3); // Remove book 3
    cout << "Test 5: Remove book - Check output above.\n";
    passed++;

    cout << "\nAll tests executed. Review console output for PASSED / FAILED behavior.\n";

    return 0;
}
