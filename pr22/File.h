#ifndef FILE_H
#define FILE_H

#include "Resource.h"
#include <string>

class File : public Resource {
private:
    std::string extension;
    size_t size;
    std::string content;

public:
    File(const std::string& name, const std::string& ext, size_t sz = 0,
        AccessLevel level = AccessLevel::USER);

    ResourceType getType() const override { return ResourceType::FILE_RESOURCE; }
    size_t getSize() const override { return size; }

    std::string getExtension() const { return extension; }
    void setSize(size_t newSize) { size = newSize; }

    std::string getContent() const { return content; }
    void setContent(const std::string& newContent);

    std::string getDetails() const override;

    bool searchInContent(const std::string& searchStr) const;  // Только одно объявление!
};

#endif