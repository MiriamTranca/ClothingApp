#pragma once
#include "TrenchCoat.h"
#include <vector>
class Basket
{
protected:
	std::vector<TrenchCoat> coats;
public:
	Basket();

	void addToBasket(const TrenchCoat& coat);

	std::vector<TrenchCoat> getAllBasket();

	virtual ~Basket() {}
};

