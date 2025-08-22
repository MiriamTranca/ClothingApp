#pragma once

#include "TrenchCoat.h"
#include <vector>

class IRepository
{
public:
	virtual ~IRepository() = default;
	virtual void addTrenchCoat(const TrenchCoat& trenchCoat) = 0;
	virtual bool deleteTrenchCoat(const std::string& photograph) = 0;
	virtual void updateTrenchCoat(const TrenchCoat& trenchCoat) = 0;
	virtual int lengthRepo() const = 0;
	virtual std::vector<TrenchCoat> getTrenchCoats() const = 0;

};


