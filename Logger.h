#pragma once
#include <iostream>
#include <string>

class Logger {
    Logger() = default;
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }
    void warn(const std::string& msg) { std::cerr << "[WARN] " << msg << "\n"; }
    void info(const std::string& msg) { std::cout << "[INFO] " << msg << "\n"; }
};