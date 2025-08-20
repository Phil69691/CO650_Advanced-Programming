#pragma once
#include <exception>
#include <string>

class LibraryException : public std::exception {
    std::string msg;
public:
    explicit LibraryException(const std::string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};
