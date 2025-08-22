#include "Service.h"
#include "Exceptions.h"
#include <stdexcept>

void Service::addTrenchCoatService(const TrenchCoat& trenchCoat)
{
    TrenchCoatValidator::validate(trenchCoat);

    for (const auto& coat : Repo.getTrenchCoats()) {
        if (coat.getPhotograph() == trenchCoat.getPhotograph()) {
            throw RepositoryException("Trench coat with this photograph already exists!");
        }
    }
    Repo.addTrenchCoat(trenchCoat);
}

void Service::deleteTrenchCoatService(const std::string& photograph)
{
    if (!this->Repo.deleteTrenchCoat(photograph)) {
        throw std::invalid_argument("Trench coat with this photograph does not exist!");
    }
}

void Service::updateTrenchCoatService(const std::string& photograph, int newPrice, int newQuantity)
{
    bool found = false;
    for (int i = 0; i < Repo.getTrenchCoats().size(); ++i)
    {
        if (Repo.getTrenchCoats()[i].getPhotograph() == photograph)
        {
            found = true;
            break;
        }
    }

    if (!found)
    {
        throw std::invalid_argument("Trench coat with this photograph does not exist!");
    }

    TrenchCoat updatedCoat;
    for (int i = 0; i < Repo.getTrenchCoats().size(); ++i)
    {
        if (Repo.getTrenchCoats()[i].getPhotograph() == photograph)
        {
            updatedCoat = Repo.getTrenchCoats()[i];
            break;
        }
    }

    updatedCoat.setPrice(newPrice);
    updatedCoat.setQuantity(newQuantity);
    Repo.updateTrenchCoat(updatedCoat);
}

std::vector<TrenchCoat> Service::getTrenchCoatsService()
{
    return Repo.getTrenchCoats();
}

int Service::lengthService()
{
    return this->Repo.lengthRepo();
}

void Service::addCoatToBasket(const TrenchCoat& coat)
{
    this->fileBasket.addToBasket(coat);
}

void Service::writeCoatToFile()
{
    this->fileBasket.writeToFile();
}

void Service::displayBasket()
{
    this->fileBasket.displayBasket();
}
