#include "MemoryRepository.h"

MemoryRepository::MemoryRepository() {
}

void MemoryRepository::addTrenchCoat(const TrenchCoat& trenchCoat) {
    trenchCoats.push_back(trenchCoat);
}

bool MemoryRepository::deleteTrenchCoat(const std::string& photograph) {
    for (auto it = trenchCoats.begin(); it != trenchCoats.end(); ++it) {
        if (it->getPhotograph() == photograph) {
            trenchCoats.erase(it);
            return true;
        }
    }
    return false;
}

void MemoryRepository::updateTrenchCoat(const TrenchCoat& trenchCoat) {
    for (auto& t : trenchCoats) {
        if (t.getPhotograph() == trenchCoat.getPhotograph()) {
            t = trenchCoat;
            break;
        }
    }
}

int MemoryRepository::lengthRepo() const {
    return trenchCoats.size();
}

std::vector<TrenchCoat> MemoryRepository::getTrenchCoats() const {
    return trenchCoats;
}
