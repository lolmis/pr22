#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>
#include <memory>
#include <vector>
#include "Date.h"

enum class AccessLevel {
    GUEST = 0,
    USER = 1,
    ADMIN = 2
};

enum class ResourceType {
    FILE_RESOURCE,
    DIRECTORY
};

class Resource {
protected:
    std::string name;
    Date createdAt;
    AccessLevel accessLevel;

public:
    Resource(const std::string& name, AccessLevel level = AccessLevel::USER);
    virtual ~Resource() = default;

    virtual ResourceType getType() const = 0;
    virtual size_t getSize() const = 0;

    std::string getName() const { return name; }
    Date getCreatedAt() const { return createdAt; }
    AccessLevel getAccessLevel() const { return accessLevel; }

    void setName(const std::string& newName);

    virtual std::string getDetails() const = 0;

    static bool validateName(const std::string& name);
};

#endif