#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <vector>
#include <algorithm>

namespace fs = std::filesystem;


const std::vector<std::string> EXTENSIONS = {
    ".cpp", ".c", ".h", ".hpp", ".java", ".kt", ".xml", ".txt"
};

bool isValidExtension(const fs::path& path) {
    if (!path.has_extension()) return false;
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    for (const auto& validExt : EXTENSIONS) {
        if (ext == validExt) return true;
    }
    return false;
}

void searchInFile(const fs::path& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) return;

    std::string line;
    int lineNumber = 0;
    bool foundInFile = false;

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.find("TODO") != std::string::npos) {
            if (!foundInFile) {
               
                std::cout << "\n[ФАЙЛ]: " << fs::absolute(filePath).string() << "\n";
                foundInFile = true;
            }
            
            size_t firstChar = line.find_first_not_of(" \t");
            std::string cleanLine = (firstChar != std::string::npos) ? line.substr(firstChar) : line;
            
            std::cout << "  -> Стр. " << lineNumber << ": " << cleanLine << std::endl;
        }
    }
}

int main() {
    
    setlocale(LC_ALL, ""); 

    std::string pathString = ".";
    std::cout << "Сканирование папки: " << fs::absolute(pathString) << " ...\n";

    try {
        for (const auto& entry : fs::recursive_directory_iterator(pathString)) {
            if (entry.is_regular_file() && isValidExtension(entry.path())) {
                searchInFile(entry.path());
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    std::cout << "\nГотово. Нажми Enter для выхода.";
    std::cin.get();
    return 0;
}