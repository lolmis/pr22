#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "Resource.h"
#include <vector>
#include <memory>
#include <functional>  // Важно для std::function

class Directory : public Resource {
private:
    std::vector<std::unique_ptr<Resource>> children;
    Directory* parent;

public:
    explicit Directory(const std::string& name, AccessLevel level = AccessLevel::USER);

    ResourceType getType() const override { return ResourceType::DIRECTORY; }
    size_t getSize() const override;

    void addChild(std::unique_ptr<Resource> child);
    std::unique_ptr<Resource> removeChild(const std::string& name);
    Resource* findChild(const std::string& name);

    void setParent(Directory* p) { parent = p; }
    Directory* getParent() const { return parent; }

    const std::vector<std::unique_ptr<Resource>>& getChildren() const { return children; }
    std::vector<std::unique_ptr<Resource>>& getChildren() { return children; }

    std::string getDetails() const override;

    void printTree(int depth = 0) const;

    std::unique_ptr<Directory> deepCopy() const;

    std::vector<Resource*> searchByMask(const std::string& nameMask,
        const std::string& extMask = "");

    std::vector<Resource*> filterByDate(const Date& start, const Date& end);

    size_t calculateTotalSize() const;

    std::string exportToCSV(const std::string& path = "") const;

    void sortByName();
    void sortBySize();
    void sortByDate();

private:
    void sortChildren(std::function<bool(const Resource&, const Resource&)> comparator);
};

#endif