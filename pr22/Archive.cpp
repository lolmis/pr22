#include "Archive.h"
#include "File.h"
#include "Directory.h"
#include "Exceptions.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <functional>
#include <iostream>

Archive::Archive() : currentUserLevel(AccessLevel::ADMIN) {
    root = std::make_unique<Directory>("root", AccessLevel::ADMIN);
    logger.log("Archive initialized", true);
}

Archive::~Archive() {
    logger.log("Archive destroyed", true);
}

void Archive::createFile(const std::string& path, const std::string& name,
    const std::string& ext, size_t size) {
    try {
        Directory* parent = navigateToPath(path, true);

        if (parent->findChild(name + "." + ext)) {
            throw FileSystemException("File already exists: " + name);
        }

        if (!checkAccess(parent)) {
            throw AccessDeniedException("Access denied to create file in: " + path);
        }

        auto file = std::make_unique<File>(name, ext, size, currentUserLevel);
        parent->addChild(std::move(file));

        logger.log("Created file: " + path + "/" + name + "." + ext, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to create file: " + std::string(e.what()), false);
        throw;
    }
}

void Archive::createDirectory(const std::string& path, const std::string& name) {
    try {
        Directory* parent = navigateToPath(path, true);

        if (parent->findChild(name)) {
            throw FileSystemException("Directory already exists: " + name);
        }

        if (!checkAccess(parent)) {
            throw AccessDeniedException("Access denied to create directory in: " + path);
        }

        auto dir = std::make_unique<Directory>(name, currentUserLevel);
        parent->addChild(std::move(dir));

        logger.log("Created directory: " + path + "/" + name, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to create directory: " + std::string(e.what()), false);
        throw;
    }
}

void Archive::removeResource(const std::string& path) {
    try {
        size_t lastSlash = path.find_last_of('/');
        std::string parentPath = (lastSlash == std::string::npos) ? "" : path.substr(0, lastSlash);
        std::string name = (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);

        Directory* parent = (parentPath.empty()) ? root.get() : navigateToPath(parentPath);

        if (!checkAccess(parent)) {
            throw AccessDeniedException("Access denied to remove resource: " + path);
        }

        auto removed = parent->removeChild(name);
        if (!removed) {
            throw FileSystemException("Resource not found: " + path);
        }

        logger.log("Removed resource: " + path, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to remove resource: " + std::string(e.what()), false);
        throw;
    }
}

void Archive::moveResource(const std::string& srcPath, const std::string& destPath) {
    try {
        size_t lastSlash = srcPath.find_last_of('/');
        std::string srcParentPath = (lastSlash == std::string::npos) ? "" : srcPath.substr(0, lastSlash);
        std::string srcName = (lastSlash == std::string::npos) ? srcPath : srcPath.substr(lastSlash + 1);

        Directory* srcParent = (srcParentPath.empty()) ? root.get() : navigateToPath(srcParentPath);

        if (!checkAccess(srcParent)) {
            throw AccessDeniedException("Access denied to move from: " + srcPath);
        }

        auto resource = srcParent->removeChild(srcName);
        if (!resource) {
            throw FileSystemException("Source not found: " + srcPath);
        }

        Directory* destParent = (destPath.empty()) ? root.get() : navigateToPath(destPath);

        if (!checkAccess(destParent)) {
            throw AccessDeniedException("Access denied to move to: " + destPath);
        }

        destParent->addChild(std::move(resource));
        logger.log("Moved resource: " + srcPath + " -> " + destPath, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to move resource: " + std::string(e.what()), false);
        throw;
    }
}

void Archive::copyResource(const std::string& srcPath, const std::string& destPath) {
    try {
        Resource* src = findResource(srcPath);
        if (!src) {
            throw FileSystemException("Source not found: " + srcPath);
        }

        Directory* destParent = (destPath.empty()) ? root.get() : navigateToPath(destPath);

        if (!checkAccess(destParent)) {
            throw AccessDeniedException("Access denied to copy to: " + destPath);
        }

        if (src->getType() == ResourceType::FILE_RESOURCE) {
            auto file = static_cast<File*>(src);
            auto newFile = std::make_unique<File>(file->getName(), file->getExtension(),
                file->getSize(), file->getAccessLevel());
            newFile->setContent(file->getContent());
            destParent->addChild(std::move(newFile));
        }
        else {
            auto dir = static_cast<Directory*>(src);
            destParent->addChild(dir->deepCopy());
        }

        logger.log("Copied resource: " + srcPath + " -> " + destPath, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to copy resource: " + std::string(e.what()), false);
        throw;
    }
}

std::vector<Resource*> Archive::search(const std::string& nameMask,
    const std::string& extMask) {
    return root->searchByMask(nameMask, extMask);
}

std::vector<Resource*> Archive::filterByDateRange(const Date& start, const Date& end) {
    return root->filterByDate(start, end);
}

void Archive::printTree() const {
    root->printTree();
}

void Archive::printStats() const {
    size_t totalFiles = 0;
    size_t totalDirs = 0;
    size_t totalSize = 0;

    std::function<void(const Directory*)> count = [&](const Directory* dir) {
        totalDirs++;
        for (const auto& child : dir->getChildren()) {
            if (child->getType() == ResourceType::FILE_RESOURCE) {
                totalFiles++;
                totalSize += child->getSize();
            }
            else {
                count(static_cast<const Directory*>(child.get()));
            }
        }
        };

    count(root.get());

    double avgSize = (totalFiles > 0) ? static_cast<double>(totalSize) / totalFiles : 0;

    std::cout << "\n=== Archive Statistics ===\n";
    std::cout << "Total directories: " << totalDirs << "\n";
    std::cout << "Total files: " << totalFiles << "\n";
    std::cout << "Total size: " << totalSize << " bytes\n";
    std::cout << "Average file size: " << std::fixed << std::setprecision(2) << avgSize << " bytes\n";
    std::cout << "==========================\n";
}

void Archive::saveToFile(const std::string& filename) {
    try {
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            throw SerializationException("Cannot open file for writing: " + filename);
        }

        file.write(reinterpret_cast<const char*>(&MAGIC_NUMBER), sizeof(MAGIC_NUMBER));

        serialize(file, root.get());

        logger.log("Archive saved to: " + filename, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to save archive: " + std::string(e.what()), false);
        throw;
    }
}

void Archive::loadFromFile(const std::string& filename) {
    try {
        std::ifstream file(filename, std::ios::binary);
        if (!file) {
            throw SerializationException("Cannot open file for reading: " + filename);
        }

        uint32_t magic;
        file.read(reinterpret_cast<char*>(&magic), sizeof(magic));

        if (magic != MAGIC_NUMBER) {
            throw SerializationException("Invalid magic number - file corrupted or not an archive");
        }

        auto newRoot = std::make_unique<Directory>("root", AccessLevel::ADMIN);
        deserialize(file, newRoot.get());

        root = std::move(newRoot);

        logger.log("Archive loaded from: " + filename, true);
    }
    catch (const std::exception& e) {
        logger.log("Failed to load archive: " + std::string(e.what()), false);
        throw;
    }
}

void Archive::exportToCSV(const std::string& filename) {
    try {
        std::ofstream file(filename);
        if (!file) {
            throw FileSystemException("Cannot open CSV file: " + filename);
        }

        file << "Path,Size,Date,AccessLevel\n";
        file << root->exportToCSV();

        logger.log("CSV exported to: " + filename, true);
        std::cout << "CSV exported to: " << filename << "\n";
    }
    catch (const std::exception& e) {
        logger.log("Failed to export CSV: " + std::string(e.what()), false);
        throw;
    }
}

bool Archive::checkAccess(Resource* resource) const {
    return static_cast<int>(currentUserLevel) >= static_cast<int>(resource->getAccessLevel());
}

Directory* Archive::navigateToPath(const std::string& path, bool createParents) {
    if (path.empty()) return root.get();

    Directory* current = root.get();
    std::stringstream ss(path);
    std::string segment;

    while (std::getline(ss, segment, '/')) {
        if (segment.empty()) continue;

        Resource* child = current->findChild(segment);
        if (!child) {
            if (createParents) {
                auto newDir = std::make_unique<Directory>(segment, currentUserLevel);
                current->addChild(std::move(newDir));
                child = current->findChild(segment);
            }
            else {
                throw FileSystemException("Path not found: " + path);
            }
        }

        if (child->getType() != ResourceType::DIRECTORY) {
            throw FileSystemException("Not a directory: " + segment);
        }

        current = static_cast<Directory*>(child);
    }

    return current;
}

Resource* Archive::findResource(const std::string& path) {
    size_t lastSlash = path.find_last_of('/');
    std::string parentPath = (lastSlash == std::string::npos) ? "" : path.substr(0, lastSlash);
    std::string name = (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);

    Directory* parent = (parentPath.empty()) ? root.get() : navigateToPath(parentPath);
    return parent->findChild(name);
}

void Archive::serialize(std::ostream& os, const Directory* dir) {
    size_t childCount = dir->getChildren().size();
    os.write(reinterpret_cast<const char*>(&childCount), sizeof(childCount));

    for (const auto& child : dir->getChildren()) {
        ResourceType type = child->getType();
        os.write(reinterpret_cast<const char*>(&type), sizeof(type));

        size_t nameLen = child->getName().size();
        os.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        os.write(child->getName().c_str(), nameLen);

        AccessLevel level = child->getAccessLevel();
        os.write(reinterpret_cast<const char*>(&level), sizeof(level));

        if (type == ResourceType::FILE_RESOURCE) {
            auto file = static_cast<const File*>(child.get());
            size_t extLen = file->getExtension().size();
            os.write(reinterpret_cast<const char*>(&extLen), sizeof(extLen));
            os.write(file->getExtension().c_str(), extLen);

            size_t size = file->getSize();
            os.write(reinterpret_cast<const char*>(&size), sizeof(size));
        }
        else {
            serialize(os, static_cast<const Directory*>(child.get()));
        }
    }
}

void Archive::deserialize(std::istream& is, Directory* dir) {
    size_t childCount;
    is.read(reinterpret_cast<char*>(&childCount), sizeof(childCount));

    for (size_t i = 0; i < childCount; i++) {
        ResourceType type;
        is.read(reinterpret_cast<char*>(&type), sizeof(type));

        size_t nameLen;
        is.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        std::string name(nameLen, '\0');
        is.read(&name[0], nameLen);

        AccessLevel level;
        is.read(reinterpret_cast<char*>(&level), sizeof(level));

        if (type == ResourceType::FILE_RESOURCE) {
            size_t extLen;
            is.read(reinterpret_cast<char*>(&extLen), sizeof(extLen));
            std::string ext(extLen, '\0');
            is.read(&ext[0], extLen);

            size_t size;
            is.read(reinterpret_cast<char*>(&size), sizeof(size));

            auto file = std::make_unique<File>(name, ext, size, level);
            dir->addChild(std::move(file));
        }
        else {
            auto subDir = std::make_unique<Directory>(name, level);
            deserialize(is, subDir.get());
            dir->addChild(std::move(subDir));
        }
    }
}