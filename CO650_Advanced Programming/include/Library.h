#pragma once
#include "Book.h"
#include "Member.h"
#include "Librarian.h"
#include "Logger.h"
#include "CustomException.h"
#include <vector>
#include <memory>

class Library {
    std::vector<Book> books;
    std::vector<std::unique_ptr<Member>> members;
    Logger* logger {nullptr}; 
public:

    static int totalLibraries;
    static int totalBooksEver;

    Library() { ++totalLibraries; }
    ~Library() { --totalLibraries; }

    void attachLogger(Logger* lg) { logger = lg; }

    void addBook(const Book& b) {
        books.push_back(b);
        ++totalBooksEver;
        if (logger) logger->info("Book added: " + b.getTitle());
    }

    void registerMember(std::unique_ptr<Member> m) {
        if (!m) throw LibraryException("Null member registration");
        if (logger) logger->info(("Registering member: " + m->getName()).c_str()); 
        members.push_back(std::move(m));
    }

    Member* findMember(const std::string& name) {
        for (auto& m : members) {
            if (m->getName() == name) return m.get();
        }
        return nullptr;
    }

    void listBooks() const {
        if (books.empty()) std::cout << "(no books?)\n";
        for (const auto& b : books) b.printPretty();
    }
};
// Define static members
inline int Library::totalLibraries = 0;
inline int Library::totalBooksEver = 0;
