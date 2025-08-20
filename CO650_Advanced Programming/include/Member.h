#pragma once
#include "Person.h"
#include "Book.h"
#include <memory>
#include <vector>

class Librarian; //forward declare for friendship

class Member : public Person {
    double outstandingFines {0.0}; 

    Book* lastBorrowedRaw {nullptr};
    //         smart pointer
    std::unique_ptr<Book> favoriteBook;
public:
    explicit Member(std::string n) : Person(std::move(n)) {}
    ~Member() {
        // Memory management within class
        delete lastBorrowedRaw; lastBorrowedRaw = nullptr;
    }

    void borrowRaw(const Book& b) {
       
        delete lastBorrowedRaw; 
        lastBorrowedRaw = new Book(b);
    }
    void setFavorite(std::unique_ptr<Book> fb) {
        favoriteBook = std::move(fb);
    }

    void speak() const override {
        std::cout << name << " whispers: I love books.\n";
    }

    // friend declaration 
    friend class Librarian;
};
