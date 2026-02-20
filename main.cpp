#include "LibraryManager.h"
#include <iostream>

int main() {
    LibraryManager manager;
    int choice;

    do {
        std::cout << "\n--- PAU Library Management System ---\n";
        std::cout << "1. Add Book\n2. Add Borrower\n3. Issue Book\n4. Return Book\n";
        std::cout << "5. Display Inventory\n6. Display Borrowers\n7. Register Overdue\n";
        std::cout << "8. Process Overdue\n9. Exit\nChoice: ";
        
        if (!(std::cin >> choice)) break;
        std::cin.ignore();

        switch(choice) {
            case 1: {
                int id; std::string t, a;
                std::cout << "ID: "; std::cin >> id; std::cin.ignore();
                std::cout << "Title: "; std::getline(std::cin, t);
                std::cout << "Author: "; std::getline(std::cin, a);
                manager.insertBook(Book(id, t, a));
                break;
            }
            case 2: {
                int id; std::string n;
                std::cout << "ID: "; std::cin >> id; std::cin.ignore();
                std::cout << "Name: "; std::getline(std::cin, n);
                manager.addBorrower(Borrower(id, n));
                break;
            }
            case 3: {
                int bid, borid;
                std::cout << "Book ID: "; std::cin >> bid;
                std::cout << "Borrower ID: "; std::cin >> borid;
                manager.issueBook(bid, borid);
                break;
            }
            case 4: {
                int bid, borid;
                std::cout << "Book ID: "; std::cin >> bid;
                std::cout << "Borrower ID: "; std::cin >> borid;
                manager.returnBook(bid, borid);
                break;
            }
            case 5: manager.displayInventory(); break;
            case 6: manager.displayBorrowers(); break;
            case 7: {
                int id, d;
                std::cout << "Book ID: "; std::cin >> id;
                std::cout << "Days: "; std::cin >> d;
                manager.registerOverdue(id, d);
                break;
            }
            case 8: manager.processOverdue(); break;
        }
    } while (choice != 9);

    return 0;
}