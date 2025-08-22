#include "Basket.h"

Basket::Basket()
{
}

void Basket::addToBasket(const TrenchCoat& coat)
{
	this->coats.push_back(coat);
}

std::vector<TrenchCoat> Basket::getAllBasket()
{
	return this->coats;
}
