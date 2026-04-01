#include "Archive.h"
#include "File.h"
#include "Directory.h"
#include "Exceptions.h"
#include <iostream>
#include <string>
#include <limits>
#include <functional>
#include <sstream>

void printMenu() {
    std::cout << "\n=== Виртуальный архив ===\n";
    std::cout << "1. Создать файл\n";
    std::cout << "2. Создать папку\n";
    std::cout << "3. Удалить ресурс\n";
    std::cout << "4. Переместить ресурс\n";
    std::cout << "5. Скопировать ресурс\n";
    std::cout << "6. Показать дерево\n";
    std::cout << "7. Поиск по маске\n";
    std::cout << "8. Фильтр по дате\n";
    std::cout << "9. Показать статистику\n";
    std::cout << "10. Сохранить архив\n";
    std::cout << "11. Загрузить архив\n";
    std::cout << "12. Экспорт в CSV\n";
    std::cout << "13. Изменить уровень доступа\n";
    std::cout << "14. Сортировать папку\n";
    std::cout << "15. Поиск по содержимому\n";
    std::cout << "0. Выход\n";
    std::cout << "============================\n";
    std::cout << "Выбор: ";
}

void printAccessLevel() {
    std::cout << "Уровни доступа:\n";
    std::cout << "0 - ГОСТЬ (только чтение)\n";
    std::cout << "1 - ПОЛЬЗОВАТЕЛЬ (стандартный)\n";
    std::cout << "2 - АДМИНИСТРАТОР (полный доступ)\n";
}

void printSortMenu() {
    std::cout << "Сортировать по:\n";
    std::cout << "1. Имени\n";
    std::cout << "2. Размеру\n";
    std::cout << "3. Дате\n";
    std::cout << "Выбор: ";
}

// Функция для поиска директории по пути
Directory* findDirectory(Archive& archive, const std::string& path) {
    if (path.empty()) {
        return archive.getRoot();
    }

    // Если путь содержит слэши, нужно пройти по всему пути
    if (path.find('/') != std::string::npos) {
        Directory* current = archive.getRoot();
        std::stringstream ss(path);
        std::string segment;

        while (std::getline(ss, segment, '/')) {
            if (segment.empty()) continue;
            Resource* child = current->findChild(segment);
            if (!child || child->getType() != ResourceType::DIRECTORY) {
                return nullptr;
            }
            current = static_cast<Directory*>(child);
        }
        return current;
    }

    // Простой поиск в корне
    Resource* res = archive.getRoot()->findChild(path);
    if (res && res->getType() == ResourceType::DIRECTORY) {
        return static_cast<Directory*>(res);
    }

    return nullptr;
}

int main() {
    try {
        setlocale(LC_ALL, "Russian");
        Archive archive;

        std::cout << "Система виртуального архива запущена\n";
        std::cout << "Текущий пользователь: АДМИНИСТРАТОР (полный доступ)\n\n";

        int choice;
        std::string path, name, ext, srcPath, destPath, searchStr;
        size_t size;
        Date startDate, endDate;
        int year, month, day;

        while (true) {
            printMenu();
            std::cin >> choice;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            try {
                switch (choice) {
                case 1: // Create file
                    std::cout << "Путь к папке (пусто для корня): ";
                    std::getline(std::cin, path);
                    std::cout << "Имя файла: ";
                    std::getline(std::cin, name);
                    std::cout << "Расширение: ";
                    std::getline(std::cin, ext);
                    std::cout << "Размер (байт): ";
                    std::cin >> size;
                    std::cin.ignore();
                    archive.createFile(path, name, ext, size);
                    std::cout << "Файл успешно создан!\n";
                    break;

                case 2: // Create directory
                    std::cout << "Путь к папке (пусто для корня): ";
                    std::getline(std::cin, path);
                    std::cout << "Имя папки: ";
                    std::getline(std::cin, name);
                    archive.createDirectory(path, name);
                    std::cout << "Папка успешно создана!\n";
                    break;

                case 3: // Remove resource
                    std::cout << "Путь к ресурсу: ";
                    std::getline(std::cin, path);
                    archive.removeResource(path);
                    std::cout << "Ресурс успешно удален!\n";
                    break;

                case 4: // Move resource
                    std::cout << "Исходный путь: ";
                    std::getline(std::cin, srcPath);
                    std::cout << "Путь назначения: ";
                    std::getline(std::cin, destPath);
                    archive.moveResource(srcPath, destPath);
                    std::cout << "Ресурс успешно перемещен!\n";
                    break;

                case 5: // Copy resource
                    std::cout << "Исходный путь: ";
                    std::getline(std::cin, srcPath);
                    std::cout << "Путь назначения: ";
                    std::getline(std::cin, destPath);
                    archive.copyResource(srcPath, destPath);
                    std::cout << "Ресурс успешно скопирован!\n";
                    break;

                case 6: // Print tree
                    std::cout << "\n=== Структура архива ===\n";
                    archive.printTree();
                    break;

                case 7: // Search by mask
                    std::cout << "Маска имени (подстрока): ";
                    std::getline(std::cin, name);
                    std::cout << "Маска расширения (пусто для всех): ";
                    std::getline(std::cin, ext);
                    {
                        auto results = archive.search(name, ext);
                        std::cout << "\nНайдено " << results.size() << " ресурсов:\n";
                        if (results.empty()) {
                            std::cout << "Ресурсы не найдены.\n";
                        }
                        else {
                            for (auto res : results) {
                                std::cout << "  " << res->getDetails() << "\n";
                            }
                        }
                    }
                    break;

                case 8: // Filter by date
                    std::cout << "Начальная дата (ГГГГ ММ ДД): ";
                    std::cin >> year >> month >> day;
                    startDate = Date(year, month, day);
                    std::cout << "Конечная дата (ГГГГ ММ ДД): ";
                    std::cin >> year >> month >> day;
                    endDate = Date(year, month, day);
                    std::cin.ignore();
                    {
                        auto results = archive.filterByDateRange(startDate, endDate);
                        std::cout << "\nНайдено " << results.size() << " ресурсов в диапазоне дат:\n";
                        if (results.empty()) {
                            std::cout << "Ресурсы не найдены.\n";
                        }
                        else {
                            for (auto res : results) {
                                std::cout << "  " << res->getDetails() << "\n";
                            }
                        }
                    }
                    break;

                case 9: // Show statistics
                    archive.printStats();
                    break;

                case 10: // Save archive
                    std::cout << "Имя файла: ";
                    std::getline(std::cin, name);
                    archive.saveToFile(name);
                    std::cout << "Архив успешно сохранен!\n";
                    break;

                case 11: // Load archive
                    std::cout << "Имя файла: ";
                    std::getline(std::cin, name);
                    archive.loadFromFile(name);
                    std::cout << "Архив успешно загружен!\n";
                    break;

                case 12: // Export to CSV
                    std::cout << "Имя CSV файла: ";
                    std::getline(std::cin, name);
                    archive.exportToCSV(name);
                    break;

                case 13: // Change user access level
                {
                    printAccessLevel();
                    int level;
                    std::cin >> level;
                    std::cin.ignore();
                    if (level >= 0 && level <= 2) {
                        archive.setUserLevel(static_cast<AccessLevel>(level));
                        std::cout << "Уровень доступа изменен на ";
                        switch (archive.getUserLevel()) {
                        case AccessLevel::GUEST:
                            std::cout << "ГОСТЬ (только чтение)\n";
                            break;
                        case AccessLevel::USER:
                            std::cout << "ПОЛЬЗОВАТЕЛЬ (стандартный)\n";
                            break;
                        case AccessLevel::ADMIN:
                            std::cout << "АДМИНИСТРАТОР (полный доступ)\n";
                            break;
                        }
                    }
                    else {
                        std::cout << "Неверный уровень доступа. Выберите 0, 1 или 2.\n";
                    }
                }
                break;

                case 14: // Sort directory
                {
                    std::cout << "Путь к папке (пусто для корня): ";
                    std::getline(std::cin, path);

                    Directory* dir = findDirectory(archive, path);

                    if (dir) {
                        printSortMenu();
                        int sortChoice;
                        std::cin >> sortChoice;
                        std::cin.ignore();

                        switch (sortChoice) {
                        case 1:
                            dir->sortByName();
                            std::cout << "Папка отсортирована по имени.\n";
                            break;
                        case 2:
                            dir->sortBySize();
                            std::cout << "Папка отсортирована по размеру.\n";
                            break;
                        case 3:
                            dir->sortByDate();
                            std::cout << "Папка отсортирована по дате.\n";
                            break;
                        default:
                            std::cout << "Неверный выбор.\n";
                        }
                    }
                    else {
                        std::cout << "Папка не найдена: " << path << "\n";
                    }
                }
                break;

                case 15: // Search in file content
                {
                    std::cout << "Путь к папке для поиска (пусто для корня): ";
                    std::getline(std::cin, path);
                    std::cout << "Поисковая строка: ";
                    std::getline(std::cin, searchStr);

                    if (searchStr.empty()) {
                        std::cout << "Поисковая строка не может быть пустой.\n";
                        break;
                    }

                    Directory* searchDir = findDirectory(archive, path);
                    if (searchDir) {
                        std::cout << "\nПоиск '" << searchStr << "'...\n";
                        bool found = false;

                        // Рекурсивный поиск по содержимому файлов
                        std::function<void(Directory*)> searchContent =
                            [&](Directory* currentDir) {
                            for (auto& child : currentDir->getChildren()) {
                                if (child->getType() == ResourceType::FILE_RESOURCE) {
                                    auto file = static_cast<File*>(child.get());
                                    if (file->searchInContent(searchStr)) {
                                        std::cout << "  Найдено в: " << file->getDetails() << "\n";
                                        found = true;
                                    }
                                }
                                else if (child->getType() == ResourceType::DIRECTORY) {
                                    searchContent(static_cast<Directory*>(child.get()));
                                }
                            }
                            };

                        searchContent(searchDir);

                        if (!found) {
                            std::cout << "Файлы, содержащие '" << searchStr << "', не найдены.\n";
                        }
                        std::cout << "Поиск завершен.\n";
                    }
                    else {
                        std::cout << "Папка не найдена: " << path << "\n";
                    }
                }
                break;

                case 0: // Exit
                    std::cout << "До свидания!\n";
                    return 0;

                default:
                    std::cout << "Неверный выбор. Пожалуйста, выберите 0-15.\n";
                }
            }
            catch (const AccessDeniedException& e) {
                std::cerr << "\n[ДОСТУП ЗАПРЕЩЕН] " << e.what() << "\n";
            }
            catch (const ValidationException& e) {
                std::cerr << "\n[ОШИБКА ВАЛИДАЦИИ] " << e.what() << "\n";
            }
            catch (const SerializationException& e) {
                std::cerr << "\n[ОШИБКА СЕРИАЛИЗАЦИИ] " << e.what() << "\n";
            }
            catch (const FileSystemException& e) {
                std::cerr << "\n[ОШИБКА ФАЙЛОВОЙ СИСТЕМЫ] " << e.what() << "\n";
            }
            catch (const std::exception& e) {
                std::cerr << "\n[ОШИБКА] " << e.what() << "\n";
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Фатальная ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}