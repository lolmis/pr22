#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class FileSystemException : public std::exception {
private:
    std::string message;
public:
    explicit FileSystemException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class AccessDeniedException : public FileSystemException {
public:
    explicit AccessDeniedException(const std::string& msg)
        : FileSystemException(msg) {
    }
};

class ValidationException : public FileSystemException {
public:
    explicit ValidationException(const std::string& msg)
        : FileSystemException(msg) {
    }
};

class SerializationException : public FileSystemException {
public:
    explicit SerializationException(const std::string& msg)
        : FileSystemException(msg) {
    }
};

#endif