#include "Directory.h"
#include "File.h"
#include "Exceptions.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <functional>
#include <iostream>

Directory::Directory(const std::string& name, AccessLevel level)
    : Resource(name, level), parent(nullptr) {
}

size_t Directory::getSize() const {
    return calculateTotalSize();
}

void Directory::addChild(std::unique_ptr<Resource> child) {
    children.push_back(std::move(child));
    if (children.back()->getType() == ResourceType::DIRECTORY) {
        static_cast<Directory*>(children.back().get())->setParent(this);
    }
}

std::unique_ptr<Resource> Directory::removeChild(const std::string& name) {
    auto it = std::find_if(children.begin(), children.end(),
        [&name](const std::unique_ptr<Resource>& res) {
            return res->getName() == name;
        });

    if (it != children.end()) {
        std::unique_ptr<Resource> removed = std::move(*it);
        children.erase(it);
        return removed;
    }
    return nullptr;
}

Resource* Directory::findChild(const std::string& name) {
    for (auto& child : children) {
        if (child->getName() == name) {
            return child.get();
        }
        if (child->getType() == ResourceType::DIRECTORY) {
            Resource* found = static_cast<Directory*>(child.get())->findChild(name);
            if (found) return found;
        }
    }
    return nullptr;
}

std::string Directory::getDetails() const {
    return "Directory: " + name + " | Children: " + std::to_string(children.size()) +
        " | Created: " + createdAt.toString() +
        " | Access: " + std::to_string(static_cast<int>(accessLevel));
}

void Directory::printTree(int depth) const {
    std::string indent(depth * 2, ' ');
    std::cout << indent << "+-- " << name;
    if (children.empty()) {
        std::cout << " (empty)";
    }
    std::cout << std::endl;

    for (const auto& child : children) {
        if (child->getType() == ResourceType::DIRECTORY) {
            static_cast<Directory*>(child.get())->printTree(depth + 1);
        }
        else {
            std::cout << indent << "    " << child->getDetails() << std::endl;
        }
    }
}

std::unique_ptr<Directory> Directory::deepCopy() const {
    auto copy = std::make_unique<Directory>(name, accessLevel);
    copy->createdAt = Date::now();

    for (const auto& child : children) {
        if (child->getType() == ResourceType::FILE_RESOURCE) {
            auto file = static_cast<const File*>(child.get());
            auto newFile = std::make_unique<File>(file->getName(), file->getExtension(),
                file->getSize(), file->getAccessLevel());
            newFile->setContent(file->getContent());
            copy->addChild(std::move(newFile));
        }
        else {
            auto dir = static_cast<const Directory*>(child.get());
            copy->addChild(dir->deepCopy());
        }
    }

    return copy;
}

std::vector<Resource*> Directory::searchByMask(const std::string& nameMask,
    const std::string& extMask) {
    std::vector<Resource*> results;

    for (auto& child : children) {
        bool nameMatch = child->getName().find(nameMask) != std::string::npos;

        if (child->getType() == ResourceType::FILE_RESOURCE) {
            auto file = static_cast<File*>(child.get());
            bool extMatch = extMask.empty() ||
                file->getExtension().find(extMask) != std::string::npos;

            if (nameMatch && extMatch) {
                results.push_back(child.get());
            }
        }
        else if (child->getType() == ResourceType::DIRECTORY && nameMatch) {
            results.push_back(child.get());
        }

        if (child->getType() == ResourceType::DIRECTORY) {
            auto subResults = static_cast<Directory*>(child.get())
                ->searchByMask(nameMask, extMask);
            results.insert(results.end(), subResults.begin(), subResults.end());
        }
    }

    return results;
}

std::vector<Resource*> Directory::filterByDate(const Date& start, const Date& end) {
    std::vector<Resource*> results;

    for (auto& child : children) {
        if (child->getCreatedAt() >= start && child->getCreatedAt() <= end) {
            results.push_back(child.get());
        }

        if (child->getType() == ResourceType::DIRECTORY) {
            auto subResults = static_cast<Directory*>(child.get())
                ->filterByDate(start, end);
            results.insert(results.end(), subResults.begin(), subResults.end());
        }
    }

    return results;
}

size_t Directory::calculateTotalSize() const {
    size_t total = 0;
    for (const auto& child : children) {
        total += child->getSize();
        if (child->getType() == ResourceType::DIRECTORY) {
            total += static_cast<Directory*>(child.get())->calculateTotalSize();
        }
    }
    return total;
}

std::string Directory::exportToCSV(const std::string& path) const {
    std::ostringstream oss;
    std::string currentPath = path.empty() ? name : path + "/" + name;

    for (const auto& child : children) {
        if (child->getType() == ResourceType::FILE_RESOURCE) {
            auto file = static_cast<File*>(child.get());
            oss << currentPath << "/" << file->getName() << "." << file->getExtension()
                << "," << file->getSize()
                << "," << file->getCreatedAt().toString()
                << "," << static_cast<int>(file->getAccessLevel()) << "\n";
        }
        else {
            auto dir = static_cast<Directory*>(child.get());
            oss << dir->exportToCSV(currentPath);
        }
    }

    return oss.str();
}

void Directory::sortByName() {
    sortChildren([](const Resource& a, const Resource& b) {
        return a.getName() < b.getName();
        });
}

void Directory::sortBySize() {
    sortChildren([](const Resource& a, const Resource& b) {
        return a.getSize() < b.getSize();
        });
}

void Directory::sortByDate() {
    sortChildren([](const Resource& a, const Resource& b) {
        return a.getCreatedAt() < b.getCreatedAt();
        });
}

void Directory::sortChildren(std::function<bool(const Resource&, const Resource&)> comparator) {
    std::sort(children.begin(), children.end(),
        [&comparator](const std::unique_ptr<Resource>& a,
            const std::unique_ptr<Resource>& b) {
                return comparator(*a, *b);
        });

    for (auto& child : children) {
        if (child->getType() == ResourceType::DIRECTORY) {
            static_cast<Directory*>(child.get())->sortChildren(comparator);
        }
    }
}