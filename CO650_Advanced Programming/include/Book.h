#pragma once
#include <string>
#include <iostream>

class Book {
    std::string title;
    std::string author;
    int year {0};
public:
    // Constructor
    Book() = default;
    Book(std::string t, std::string a, int y) : title(std::move(t)), author(std::move(a)), year(y) {}
    explicit Book(std::string t) : title(std::move(t)), author(""), year(0) {}

    
    bool operator==(const Book& other) const {
        return title == other.title && author == other.author && year == other.year;
    }
    bool operator<(const Book& other) const {
        return title < other.title;
    }


    const std::string& getTitle() const { return title; }
    const std::string& getAuthor() const { return author; }
    int getYear() const { return year; }


    void printPretty() const {
        std::cout << "Book: \"" << title << "\" by " << (author.empty() ? "unknown" : author)
                  << " (" << year << ")\n";
    }
};
