#pragma once
#include <iostream>
#include <string>

// Function Pointers
using LogFn = void(*)(const std::string&);

class Logger {
    LogFn logFn = nullptr; // Pointer to function
public:
    void setLogger(LogFn fn) { logFn = fn; }
    void info(const std::string& m) {
        if (logFn) logFn("[INFO] " + m);
        else std::cout << "[info?] " << m << std::endl; 
    }
    void warn(const std::string& m) {
        if (logFn) logFn("[WARN] " + m);
        else std::cout << "[WARN] " << m << std::endl;
    }
    // Overloading
    void info(const char* m) {
        info(std::string(m));
    }
};


inline void defaultLogFn(const std::string& line) {
    std::cout << line << std::endl;
}
