#pragma once
#include "IRepository.h"
#include "FileBasket.h"


// Class: Service
// Description: Implements business logic, acting as an intermediary between the UI and the Repository.
class Service
{
private:
	IRepository& Repo;
	FileBasket& fileBasket;
public:
	//constructor
	Service(IRepository& repo, FileBasket& b) : Repo(repo), fileBasket(b) {}
	IRepository& getRepo() const { return this->Repo; }
	Basket getBasket() const { return this->fileBasket; }

	// Adds a new trench coat, checking for duplicates
	void addTrenchCoatService(const TrenchCoat& trenchCoat);
	// Deletes a trench coat, ensuring it exists
	void deleteTrenchCoatService(const std::string& photograph);
	// Updates a trench coat's price and quantity
	void updateTrenchCoatService(const std::string& photograph, int newPrice, int newQuant);
	// Retrieves all trench coats
	const std::vector<TrenchCoat>& getTrenchCoatsService() const { return this->Repo.getTrenchCoats(); }

	//all trench coats
	std::vector<TrenchCoat> getTrenchCoatsService();

	//length in service of the list
	int lengthService();

	void addCoatToBasket(const TrenchCoat& coat);

	void writeCoatToFile();
	void displayBasket();

};
