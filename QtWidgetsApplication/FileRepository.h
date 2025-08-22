#pragma once
#include "MemoryRepository.h"


class FileRepository : public MemoryRepository
{
private:
	void saveToFile();
	void loadFromFile();
public:
	FileRepository();
	void addTrenchCoat(const TrenchCoat& trenchCoat);
	bool deleteTrenchCoat(const std::string& photograph);
	void updateTrenchCoat(const TrenchCoat& trenchCoat);


};


