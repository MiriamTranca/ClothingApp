#pragma once
#include <string>
#include <vector>
#include <iostream>

/*
	Class: TrenchCoat
	Description: Represents a trench coat with attributes such as size, color, price, quantity, and a photograph URL.
*/
class TrenchCoat
{
private:
	std::string size;
	std::string color;
	int price;
	int quantity;
	std::string photograph;
public:
	//constructors
	TrenchCoat(const std::string& size, const std::string& color, int price, int quantity, const std::string& photograph);
	TrenchCoat(); //default constructor, for dynamic vector

	bool operator==(const TrenchCoat& other) const {
		return this->photograph == other.photograph;
	}

	//getters
	std::string getSize() const { return this->size; }
	std::string getColor() const { return this->color; }
	int getPrice() const { return this->price; }
	int getQuantity() const { return this->quantity; }
	std::string getPhotograph() const { return this->photograph; }

	//setters
	void setPrice(int newPrice) { this->price = newPrice; }
	void setQuantity(int newQuantity) { this->quantity = newQuantity; }

	friend std::ostream& operator<<(std::ostream& out, const TrenchCoat& trench);
	friend std::istream& operator>>(std::istream& in, TrenchCoat& trench);

};


