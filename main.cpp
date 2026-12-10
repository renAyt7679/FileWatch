#include "Registry.h"
#include <iostream>
#include <string>
#include <limits>
#include <algorithm>
#include <cstdlib>

std::string stateText(FileState state) {
    switch (state) {
        case FileState::Intact:  return "без змін";
        case FileState::Changed: return "ЗМІНЕНО";
        case FileState::Missing: return "файл відсутній";
        case FileState::Unknown: return "не в реєстрі";
    }
    return "?";
}

std::string readLine(const std::string& text) {
    std::cout << text;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

void showMenu(const Registry& registry) {
    std::cout << "\n--- Контроль цілісності файлів ---\n";
    std::cout << "Алгоритм: " << registry.getAlgorithmName()
              << ", файлів у реєстрі: " << registry.size() << "\n";
    std::cout << "1. Додати файл\n";
    std::cout << "2. Перевірити файл\n";
    std::cout << "3. Перевірити всі файли\n";
    std::cout << "4. Показати реєстр\n";
    std::cout << "5. Видалити файл з реєстру\n";
    std::cout << "6. Змінити алгоритм\n";
    std::cout << "7. Зберегти реєстр\n";
    std::cout << "8. Завантажити реєстр\n";
    std::cout << "0. Вихід\n";
    std::cout << "> ";
}

void printResults(const std::vector<CheckResult>& results) {
    for (size_t i = 0; i < results.size(); i++) {
        std::cout << results[i].path << " - " << stateText(results[i].state) << "\n";
    }
    int bad = std::count_if(results.begin(), results.end(),
        [](const CheckResult& r) { return r.state != FileState::Intact; });
    std::cout << "Перевірено: " << results.size() << ", проблемних: " << bad << "\n";
}

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif

    Registry registry;
    int choice = -1;

    while (choice != 0) {
        showMenu(registry);

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введіть число від 0 до 8\n";
            choice = -1;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::string path = readLine("Шлях до файлу: ");
            if (registry.addFile(path)) {
                std::cout << "Додано, хеш: " << registry.getHash(path) << "\n";
            } else {
                std::cout << "Такого файлу немає\n";
            }
        } else if (choice == 2) {
            std::string path = readLine("Шлях до файлу: ");
            CheckResult r = registry.checkFile(path);
            std::cout << r.path << " - " << stateText(r.state) << "\n";
        } else if (choice == 3) {
            if (registry.size() == 0) {
                std::cout << "Реєстр порожній\n";
            } else {
                printResults(registry.checkAll());
            }
        } else if (choice == 4) {
            std::vector<std::string> paths = registry.getPaths();
            if (paths.empty()) {
                std::cout << "Реєстр порожній\n";
            }
            for (size_t i = 0; i < paths.size(); i++) {
                std::cout << i + 1 << ". " << paths[i] << "\n   " << registry.getHash(paths[i]) << "\n";
            }
        } else if (choice == 5) {
            std::string path = readLine("Шлях до файлу: ");
            if (registry.removeFile(path)) {
                std::cout << "Видалено з реєстру\n";
            } else {
                std::cout << "Цього файлу немає в реєстрі\n";
            }
        } else if (choice == 6) {
            std::string name = readLine("Алгоритм (SHA-256 або CRC32): ");
            if (registry.setAlgorithm(name)) {
                std::cout << "Алгоритм змінено, хеші перераховано\n";
            } else {
                std::cout << "Невідомий алгоритм\n";
            }
        } else if (choice == 7) {
            std::string name = readLine("Ім'я файлу реєстру: ");
            std::cout << (registry.save(name) ? "Збережено\n" : "Не вдалося зберегти\n");
        } else if (choice == 8) {
            std::string name = readLine("Ім'я файлу реєстру: ");
            std::cout << (registry.load(name) ? "Завантажено\n" : "Не вдалося завантажити\n");
        } else if (choice != 0) {
            std::cout << "Немає такого пункту\n";
        }
    }

    return 0;
}
