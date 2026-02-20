#ifndef ENTITIES_H
#define ENTITIES_H

#include <iostream>
#include <string>

class Book {
private:
    int id;
    std::string title, author;
    bool availability;
public:
    Book(int id, std::string t, std::string a) : id(id), title(t), author(a), availability(true) {}
    int getID() const { return id; }
    bool isAvailable() const { return availability; }
    void setAvailability(bool s) { availability = s; }
    void display() const {
        std::cout << "[ID: " << id << "] " << title << " (" << (availability ? "Available" : "Checked Out") << ")\n";
    }
};

class Borrower {
private:
    int id;
    std::string name;
    int loanHistory[5];
    int currentSize;
public:
    Borrower(int id, std::string n) : id(id), name(n), currentSize(0) {}
    int getID() const { return id; }
    std::string getName() const { return name; }
    int getLoanCount() const { return currentSize; }
    
    void addBookID(int bID) { if (currentSize < 5) loanHistory[currentSize++] = bID; }
    
    void removeBookID(int bID) {
        for (int i = 0; i < currentSize; i++) {
            if (loanHistory[i] == bID) {
                for (int j = i; j < currentSize - 1; j++) loanHistory[j] = loanHistory[j + 1];
                currentSize--;
                return;
            }
        }
    }
    void display() const {
        std::cout << "Borrower: " << name << " (ID: " << id << ") Loans: " << currentSize << "/5\n";
    }
};

#endif