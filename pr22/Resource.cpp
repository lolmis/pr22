#include "Resource.h"
#include "Exceptions.h"
#include <regex>

Resource::Resource(const std::string& name, AccessLevel level)
    : name(name), createdAt(Date::now()), accessLevel(level) {
    if (!validateName(name)) {
        throw ValidationException("Invalid resource name: " + name);
    }
}

void Resource::setName(const std::string& newName) {
    if (!validateName(newName)) {
        throw ValidationException("Invalid resource name: " + newName);
    }
    name = newName;
}

bool Resource::validateName(const std::string& name) {
    if (name.empty()) return false;
    std::regex pattern(R"([^\\/:*?"<>|]+)");
    return std::regex_match(name, pattern);
}