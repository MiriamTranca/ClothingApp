#include "FileRepository.h"

#include <fstream>
#include <iostream>

FileRepository::FileRepository() {
    loadFromFile();
}

void FileRepository::saveToFile() {
    std::ofstream fout("trenchcoats.txt");
    for (const auto& t : trenchCoats) {
        fout << t << "\n";
    }
}

void FileRepository::loadFromFile() {
    std::ifstream fin("trenchcoats.txt");
    TrenchCoat t;
    if (fin.is_open()) {
        while (fin >> t) {
            trenchCoats.push_back(t);
        }
    }
    else {
        std::cout << "No file found. Starting with default trench coats.\n";
    }
}

void FileRepository::addTrenchCoat(const TrenchCoat& trenchCoat) {
    MemoryRepository::addTrenchCoat(trenchCoat);
    saveToFile();
}

bool FileRepository::deleteTrenchCoat(const std::string& photograph) {
    bool result = MemoryRepository::deleteTrenchCoat(photograph);
    if (result) saveToFile();
    return result;
}

void FileRepository::updateTrenchCoat(const TrenchCoat& trenchCoat) {
    MemoryRepository::updateTrenchCoat(trenchCoat);
    saveToFile();
}
