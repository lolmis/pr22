#include "File.h"
#include "Exceptions.h"
#include <regex>

File::File(const std::string& name, const std::string& ext, size_t sz, AccessLevel level)
    : Resource(name, level), extension(ext), size(sz) {

    std::regex extPattern(R"([a-zA-Z0-9]+)");
    if (!std::regex_match(extension, extPattern)) {
        throw ValidationException("Invalid file extension: " + extension);
    }
}

void File::setContent(const std::string& newContent) {
    content = newContent;
    size = content.size();
}

std::string File::getDetails() const {
    return "File: " + name + "." + extension + " | Size: " + std::to_string(size) +
        " bytes | Created: " + createdAt.toString() +
        " | Access: " + std::to_string(static_cast<int>(accessLevel));
}

bool File::searchInContent(const std::string& searchStr) const {
    if (searchStr.empty()) return false;
    return content.find(searchStr) != std::string::npos;
}