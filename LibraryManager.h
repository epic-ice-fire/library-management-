#ifndef LIBRARY_MANAGER_H
#define LIBRARY_MANAGER_H

#include "Structures.h"
#include "Entities.h"

class LibraryManager {
private:
    AVLTree<Book> bookTree;
    AVLTree<Borrower> borrowerTree;
    PriorityQueue overdueQueue;

public:
    void insertBook(const Book& b) {
        if (!bookTree.exists(b.getID())) bookTree.insert(b);
        else std::cout << "Error: Book ID already exists.\n";
    }

    void addBorrower(const Borrower& b) {
        if (!borrowerTree.exists(b.getID())) borrowerTree.insert(b);
        else std::cout << "Error: Borrower ID already exists.\n";
    }

    void issueBook(int bID, int borID) {
        Book* b = bookTree.find(bID);
        Borrower* bor = borrowerTree.find(borID);

        if (b && bor) {
            if (!b->isAvailable()) {
                std::cout << "Error: Book is already checked out.\n";
                return;
            }
            if (bor->getLoanCount() >= 5) {
                std::cout << "Error: Borrower at max capacity.\n";
                return;
            }
            b->setAvailability(false);
            bor->addBookID(bID);
            std::cout << "Success: Book issued to " << bor->getName() << "\n";
        } else {
            std::cout << "Error: Invalid IDs.\n";
        }
    }

    void returnBook(int bID, int borID) {
        Book* b = bookTree.find(bID);
        Borrower* bor = borrowerTree.find(borID);
        if (b && bor) {
            b->setAvailability(true);
            bor->removeBookID(bID);
            std::cout << "Success: Book returned.\n";
        }
    }

    void registerOverdue(int id, int days) { overdueQueue.push(id, days); }
    
    void processOverdue() {
        if (!overdueQueue.isEmpty()) {
            OverdueRecord r = overdueQueue.pop();
            std::cout << "Processed Overdue - Book: " << r.bookID << " (Days: " << r.daysOverdue << ")\n";
        }
    }

    void displayInventory() { bookTree.displayAll(); }
    void displayBorrowers() { borrowerTree.displayAll(); }
};

#endif