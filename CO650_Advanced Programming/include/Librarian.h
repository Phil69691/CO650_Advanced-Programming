#pragma once
#include "Person.h"
#include "Member.h"
#include "Logger.h"
#include <iostream>

class Librarian : public Person {
public:
    explicit Librarian(std::string n) : Person(std::move(n)) {}

    // Using friendship
    void waiveFine(Member& m, double amount, Logger& logger) {
        logger.info("Librarian " + name + " attempting to waive fine...");
        if (amount < 0) amount = 0; 
        if (m.outstandingFines >= amount) {
            m.outstandingFines -= amount;
        } else {
            m.outstandingFines = 0;
        }
        logger.info("Fine waived. Remaining: " + std::to_string(m.outstandingFines));
    }
};
