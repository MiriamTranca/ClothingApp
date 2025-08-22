#include "TrenchCoat.h"
#include <iostream>
#include <string>

TrenchCoat::TrenchCoat(const std::string& size, const std::string& color, int price, int quantity, const std::string& photograph)
{
	this->size = size;
	this->color = color;
	this->price = price;
	this->quantity = quantity;
	this->photograph = photograph;
}

TrenchCoat::TrenchCoat()
{
	this->size = "";
	this->color = "";
	this->price = 0;
	this->quantity = 0;
	this->photograph = "";
}

std::ostream& operator<<(std::ostream& out, const TrenchCoat& trench)
{
	out << trench.size << "," << trench.color << "," << trench.price << "," << trench.quantity << "," << trench.photograph;
	return out;
}

std::istream& operator>>(std::istream& in, TrenchCoat& trench)
{
	std::getline(in, trench.size, ',');
	std::getline(in, trench.color, ',');
	in >> trench.price;
	in.ignore(); // ignore comma
	in >> trench.quantity;
	in.ignore(); // ignore comma
	std::getline(in, trench.photograph);
	return in;
}
