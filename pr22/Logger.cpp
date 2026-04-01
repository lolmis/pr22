#include "Logger.h"
#include "Date.h"
#include <iostream>

const std::string Logger::LOG_FILENAME = "history.log";

Logger::Logger() {
    logFile.open(LOG_FILENAME, std::ios::app);
    if (!logFile) {
        std::cerr << "Warning: Cannot open log file\n";
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const std::string& message, bool success) {
    std::lock_guard<std::mutex> lock(mtx);

    if (logFile.is_open()) {
        logFile << Date::now().toString() << " | "
            << (success ? "SUCCESS" : "ERROR") << " | "
            << message << "\n";
        logFile.flush();
    }

    // Also print to console
    std::cout << "[" << Date::now().toString() << "] "
        << (success ? "✓" : "✗") << " " << message << "\n";
}