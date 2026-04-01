#ifndef ARCHIVE_H
#define ARCHIVE_H

#include "Directory.h"
#include "Logger.h"
#include <memory>
#include <string>

class Archive {
private:
    std::unique_ptr<Directory> root;
    AccessLevel currentUserLevel;
    Logger logger;

    static const uint32_t MAGIC_NUMBER = 0x41524348;

public:
    Archive();
    ~Archive();

    void setUserLevel(AccessLevel level) { currentUserLevel = level; }
    AccessLevel getUserLevel() const { return currentUserLevel; }

    Directory* getRoot() { return root.get(); }

    void createFile(const std::string& path, const std::string& name,
        const std::string& ext, size_t size = 0);
    void createDirectory(const std::string& path, const std::string& name);
    void removeResource(const std::string& path);
    void moveResource(const std::string& srcPath, const std::string& destPath);
    void copyResource(const std::string& srcPath, const std::string& destPath);

    std::vector<Resource*> search(const std::string& nameMask,
        const std::string& extMask = "");
    std::vector<Resource*> filterByDateRange(const Date& start, const Date& end);

    void printTree() const;
    void printStats() const;

    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);

    void exportToCSV(const std::string& filename);

    bool checkAccess(Resource* resource) const;

private:
    Directory* navigateToPath(const std::string& path, bool createParents = false);
    Resource* findResource(const std::string& path);
    void serialize(std::ostream& os, const Directory* dir);
    void deserialize(std::istream& is, Directory* dir);
};

#endif