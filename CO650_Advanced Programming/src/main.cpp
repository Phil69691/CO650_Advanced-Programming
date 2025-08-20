
#include <iostream>
#include <memory>
#include <vector>
#include <algorithm>
#include "include/Book.h"
#include "include/Person.h"
#include "include/Member.h"
#include "include/Librarian.h"
#include "include/Library.h"
#include "include/Logger.h"
#include "include/CustomException.h"
#include "include/NetworkClient.h"

//helper for printing
void printLine(const std::string& s) { std::cout << s << std::endl; }

int main() {
    Logger logger;
    logger.setLogger(defaultLogFn); 

    try {
        Library lib;
        lib.attachLogger(&logger);

        // (book)
        Book a("The C++ Programming Language", "Stroustrup", 2013);
        Book b("Design Patterns", "GoF", 1994);
        Book c("Design Patterns", "GoF", 1994);
        if (b == c) logger.info("b equals c (operator==).");
        lib.addBook(a);
        lib.addBook(b);

    
        logger.info("Total libraries: " + std::to_string(Library::totalLibraries));
        logger.info("Total books ever added: " + std::to_string(Library::totalBooksEver));

        // Polymorphism 
        std::unique_ptr<Person> p1 = std::make_unique<Member>("Aisha");
        std::unique_ptr<Person> p2 = std::make_unique<Librarian>("Ken");
        p1->speak();
        p2->speak();

        
        auto m = std::make_unique<Member>("Aisha");
        m->borrowRaw(a); // allocates with new inside Member
        m->setFavorite(std::make_unique<Book>("Clean Code", "Martin", 2008));
        lib.registerMember(std::move(m));

        
        Librarian lb("Ken");
        Member* mem = lib.findMember("Aisha");
        if (mem) {
         
            lb.waiveFine(*mem, 2.50, logger);
        }

        // List books
        lib.listBooks();

        //  echo server
        NetworkClient client;
        logger.warn("Connecting to 127.0.0.1:54000 ...");
        client.connectTo("127.0.0.1", 54000);
        auto echoed = client.sendAndReceive("Hello, Echo!\n");
        printLine(std::string("Server said: ") + echoed);

        logger.info("Done.");
    } catch (const LibraryException& ex) {
        std::cerr << "LibraryException: " << ex.what() << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "std::exception: " << ex.what() << std::endl;
    }

    std::cout << "exiting main...\n";
    return 0;
}
