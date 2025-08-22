#pragma once 
#include "TrenchCoat.h"
#include "IRepository.h"

class MemoryRepository : public IRepository
{
protected:
    std::vector<TrenchCoat> trenchCoats;
public:
    MemoryRepository();

    void addTrenchCoat(const TrenchCoat& trenchCoat) override;
    bool deleteTrenchCoat(const std::string& photograph) override;
    void updateTrenchCoat(const TrenchCoat& trenchCoat) override;
    int lengthRepo() const override;

    std::vector<TrenchCoat> getTrenchCoats() const override;
};

