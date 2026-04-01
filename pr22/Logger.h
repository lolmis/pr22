#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>

class Logger {
private:
    std::ofstream logFile;
    std::mutex mtx;
    static const std::string LOG_FILENAME;

public:
    Logger();
    ~Logger();

    void log(const std::string& message, bool success);
};

#endif