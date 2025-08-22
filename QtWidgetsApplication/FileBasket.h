#pragma once
#include "Basket.h"

class FileBasket : public Basket
{
protected:
	std::string filename;
public:
	FileBasket(const std::string& filename);
	virtual ~FileBasket() {};

	virtual void writeToFile() = 0;
	virtual void displayBasket() = 0;
};

class CSVBasket : public FileBasket
{
public:
	CSVBasket(const std::string& filename);
	void writeToFile() override;
	void displayBasket() override;
};

class HTMLBasket : public FileBasket
{
public:
	HTMLBasket(const std::string& filename);
	void writeToFile() override;
	void displayBasket() override;
};


